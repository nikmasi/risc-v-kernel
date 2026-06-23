#include "../h/_kernel.hpp"
#include "../h/tcb.hpp"
#include "../h/riscv.hpp"
#include "../h/syscall_c.h"
#include "../h/_csr_access.hpp"

// declaration extern symbols
extern int main();
extern void outputHandler();

void _kernel::init() {
    // tcb for main
    TCB::shouldBeStarted = false;
    TCB::createTCB(&TCB::running, (void(*)(void*))&main, nullptr, nullptr);
    TCB::running->setPhase(TCB::RUNNING);

    _CSR::ms_sie(_CSR::SIP_SEIP);
    _CSR::w_stvec((uint64) &Riscv::ivt+1);

    _CSR::ms_sstatus(_CSR::SSTATUS_SIE);
}

void _kernel::shutdown() {
    mem_free((void*)TCB::running);
}