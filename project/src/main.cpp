//
// Created by os on 8/3/23.
//

#include "../h/tcb.hpp"
#include "../h/syscall_c.h"
#include "../h/_kernel.hpp"

extern void outputHandler();
extern void userMain();

int main()
{
    // kernel init
    _kernel::init();

    // user thread
    TCB::shouldBeStarted = true;
    TCB* userThread;
    thread_create(&userThread, (void(*)(void*))&userMain, nullptr);

    while(!userThread->isFinished()) {
        thread_dispatch();
    }

    userThread->deleteStack();
    mem_free((void*)userThread);

    _kernel::shutdown();

    return 0;
}