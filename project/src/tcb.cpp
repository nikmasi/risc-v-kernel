#include "../h/tcb.hpp"
#include "../h/riscv.hpp"
#include "../h/syscall_c.h"

TCB *TCB::running = nullptr;

time_t TCB::timeSliceCounter = 0;

int TCB::id = 0;

TCB* TCB::firstInSleepQueue = nullptr;

bool TCB::shouldBeStarted = true;

int TCB::createTCB(TCB** handle, void (*start_routine)(void*), void* arg, void* stack_space, time_t timeSlice) {
    size_t numOfBlocks =
        (sizeof(TCB) + _memAllocator::sizeOfHeader + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE;
    TCB* tcb = (TCB*)_memAllocator::getInstance()._mem_alloc(numOfBlocks);
    if(!tcb) return -1;

    tcb->myId = id++;
    tcb->body = start_routine;
    tcb->argument = arg;

    tcb->schedulerNode.thread = tcb;
    tcb->schedulerNode.next = nullptr;

    tcb->context.sp = (uint64)stack_space;
    tcb->stack = (uint64*)stack_space;
    tcb->context.ra = (uint64)&threadWrapper;


    tcb->timeSlice = timeSlice;
    *(handle) = tcb;
    tcb->phase = CREATED;
    tcb->phase = CREATED;
    if(shouldBeStarted) _scheduler::getInstance().put(tcb);

    return 0;
}

void TCB::dispatch()
{
    TCB *old = running;
    if (old->phase == Phase::RUNNING) _scheduler::getInstance().put(old);
    running = _scheduler::getInstance().get();//Scheduler::SchedulerObj().get();
    running->setPhase(TCB::RUNNING);

    TCB::contextSwitch(&old->context, &running->context);
}

int TCB::exit() {
    running->setPhase(TCB::FINISHED);
    dispatch();
    return 0;
}

void TCB::join(TCB *thread) {
}

void TCB::sleep(time_t time) {
    TCB::running->setPhase(TCB::BLOCKED);

    TCB *curr = firstInSleepQueue, *prev = nullptr;
    time_t currTime = 0, prevTime = 0;
    for (; curr; prev = curr, curr = curr->nextInSleepQueue) {
        currTime += curr->differenceSleepTime;
        if (time < currTime) {
            if (curr == firstInSleepQueue) {
                firstInSleepQueue = TCB::running;
                TCB::running->differenceSleepTime = time; //prvi je u listi, razlika je celo vreme
            } else {
                prev->setNextInSleepQueue(TCB::running);
                TCB::running->differenceSleepTime = time - prevTime; //razlika u odnosu na prethodni
            }
            TCB::running->setNextInSleepQueue(curr);
            curr->differenceSleepTime -= TCB::running->differenceSleepTime;
            break;
        }
        prevTime = currTime;
    }
    if(!curr) {
        if(!prev) {
            firstInSleepQueue = TCB::running;
            TCB::running->differenceSleepTime = time; //prvi je u listi, razlika je celo vreme
        }
        else {
            prev->setNextInSleepQueue(TCB::running);
            TCB::running->differenceSleepTime = time - prev->differenceSleepTime; //razlika u odnosu na prethodni
        }
        TCB::running->setNextInSleepQueue(nullptr);
    }
}

void TCB::wakeUp() {

    while(firstInSleepQueue && firstInSleepQueue->differenceSleepTime == 0) {
        _scheduler::getInstance().put(firstInSleepQueue);
        //Scheduler::SchedulerObj().put(firstInSleepQueue);
        TCB* prev = firstInSleepQueue;
        firstInSleepQueue = firstInSleepQueue->nextInSleepQueue;
        prev->nextInSleepQueue = nullptr;
    }
}

void TCB::deleteStack() {
    _memAllocator::getInstance()._mem_free((void*)stack);
}

void TCB::threadWrapper() {
    Riscv::popSppSpie();
    running->body(running->argument);
    thread_exit();
}
