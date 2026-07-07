#include "../h/riscv.hpp"
#include "../h/tcb.hpp"
#include "../lib/console.h"
#include "../h/numCode.hpp"
#include "../h/_memAllocator.hpp"
#include "../h/_semaphore.hpp"

void Riscv::popSppSpie()
{
    if(TCB::running->myId == 0 || TCB::running->myId == 1) _CSR::ms_sstatus(_CSR::SSTATUS_SPP);
    else _CSR::mc_sstatus(_CSR::SSTATUS_SPP);

    __asm__ volatile("csrw sepc, ra");
    __asm__ volatile("sret");
}

void Riscv::handleSupervisorTrapEcall() {
    uint64 scause = _CSR::r_scause();
    uint64 code;
    __asm__ volatile("ld %0, 80(s0)" : "=r"(code)); //read code from a0

    if (scause == 8 || scause == 9) {
        uint64 volatile sepc = _CSR::r_sepc() + 4;
        uint64 volatile sstatus = _CSR::r_sstatus();

        uint64 returnValue = 0;

        if (code == (uint64)numCode::MEM_ALLOC) {
            uint64 numOfBlocks;
            __asm__ volatile("ld %0, 88(s0)" : "=r"(numOfBlocks)); // read from a1
            void *allocated = _memAllocator::getInstance()._mem_alloc(numOfBlocks);
            returnValue = (uint64) allocated;
            __asm__ volatile("sd %0, 80(s0)" : : "r"(returnValue));
        }
        else if (code == (uint64)numCode::MEM_FREE) {
            uint64 address;
            __asm__ volatile("ld %0, 88(s0)" : "=r"(address));
            returnValue = (uint64) _memAllocator::getInstance()._mem_free((void*)address);
            __asm__ volatile("sd %0, 80(s0)" : : "r"(returnValue));
        }
        else if (code == (uint64)numCode::THREAD_CREATE) {
            uint64 argument;
            __asm__ volatile("ld %0, 88(s0)" : "=r"(argument));
            TCB **handle = (TCB **) argument;
            __asm__ volatile("ld %0, 96(s0)" : "=r"(argument));
            void (*start_routine)(void *) = (void (*)(void *)) argument;
            __asm__ volatile("ld %0, 104(s0)" : "=r"(argument));
            void *arg = (void *) argument;
            __asm__ volatile("ld %0, 112(s0)" : "=r"(argument));
            void *stack_space = (void *) argument;
            returnValue = (uint64) TCB::createTCB(handle, start_routine, arg, stack_space);
            __asm__ volatile("sd %0, 80(s0)" : : "r"(returnValue));
        }
        else if (code == (uint64)numCode::THREAD_EXIT) {
            returnValue = (uint64) TCB::exit();
            if (!returnValue) {
                __asm__ volatile("sd %0, 80(s0)" : : "r"(returnValue));
            }
        }
        else if (code == (uint64)numCode::THREAD_DISPATCH) {
            TCB::dispatch();
        }
        else if (code == (uint64)numCode::THREAD_JOIN) {
            uint64 argument;
            __asm__ volatile("ld %[variable], 88(s0)" : [variable] "=r"(argument));
            TCB *thread = (TCB *) argument;
            TCB::join(thread);
        }
        else if (code == (uint64)numCode::SEM_OPEN) {
            uint64 handleAddr;
            uint64 init;
            __asm__ volatile("ld %0, 88(s0)" : "=r"(handleAddr));
            __asm__ volatile("ld %0, 96(s0)" : "=r"(init));

            _semaphore* sem = _semaphore::open((int)init);
            *((_semaphore**)handleAddr) = sem;
            returnValue = 0;

            __asm__ volatile("sd %0, 80(s0)" :: "r"(returnValue));
        }
        else if (code == (uint64)numCode::SEM_CLOSE) {
            uint64 arg;
            __asm__ volatile("ld %0, 88(s0)" : "=r"(arg));
            _semaphore* handle = (_semaphore*)arg;

            while (!handle->blocked.empty())
            {
                TCB* t = handle->blocked.get();
                t->setPhase(TCB::READY);
                _scheduler::getInstance().put(t);
            }

            delete handle;
            returnValue = 0;
            __asm__ volatile("sd %0, 80(s0)" :: "r"(returnValue));
        }
        else if (code == (uint64)numCode::SEM_WAIT) {
            uint64 arg;
            __asm__ volatile("ld %0, 88(s0)" : "=r"(arg));

            _semaphore* sem = (_semaphore*)arg;
            sem->wait();
            returnValue = 0;
            __asm__ volatile("sd %0, 80(s0)" :: "r"(returnValue));
        }
        else if (code == (uint64)numCode::SEM_SIGNAL) {
            uint64 arg;
            __asm__ volatile("ld %0, 88(s0)" : "=r"(arg));
            _semaphore* sem = (_semaphore*)arg;
            sem->signal();
            returnValue = 0;
            __asm__ volatile("sd %0, 80(s0)" :: "r"(returnValue));
        }
        else if (code == (uint64)numCode::TIME_SLEEP) {
            uint64 argument;
            __asm__ volatile("ld %0, 88(s0)" : "=r"(argument));
            time_t time = (time_t) argument;
            TCB::sleep(time);
            TCB::dispatch();
        }
        else if(code == (uint64)numCode::GETC) {
            char ret = __getc();
            __asm__ volatile("sd %0, 80(s0)" : : "r" ((uint64)ret));
        }
        else if(code == (uint64)numCode::PUTC) {
            char data;
            __asm__ volatile("ld %0, 88(s0)" : "=r" (data));
            __putc(data);
        }
        _CSR::w_sstatus(sstatus);
        _CSR::w_sepc(sepc);
        //_CSR::mc_sip(_CSR::SIP_SSIP);
    }
}

void Riscv::handleSupervisorTrapTimer() {
    if(TCB::firstInSleepQueue) TCB::firstInSleepQueue->differenceSleepTime -= 1;
    TCB::wakeUp();

    TCB::timeSliceCounter++;
    if (TCB::timeSliceCounter >= TCB::running->getTimeSlice())
    {
        uint64 volatile sepc = _CSR::r_sepc();
        uint64 volatile sstatus = _CSR::r_sstatus();
        TCB::timeSliceCounter = 0;
        TCB::dispatch();
        _CSR::w_sstatus(sstatus);
        _CSR::w_sepc(sepc);
    }
    _CSR::mc_sip(_CSR::SIP_SSIP);
}

void Riscv::handleSupervisorTrapConsole() {
    console_handler();
    //_CSR::mc_sip(_CSR::SIP_SSIP);
}