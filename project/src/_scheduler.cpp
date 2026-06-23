#include "../h/_scheduler.hpp"
#include "../h/tcb.hpp"

// push the thread's embedded node to the end of the ready queue
void _scheduler::put(TCB* thread) {
    _readyQueue.push_back(&(thread->schedulerNode));
    thread->setPhase(TCB::READY);
}

// pop and return the next thread from the front of the ready queue
TCB* _scheduler::get() {
    return _readyQueue.pop_front();
}
