//
// Created by os on 8/7/23.
//

#ifndef SCHEDULER_HPP
#define SCHEDULER_HPP
#include "_threadQueue.hpp"

class TCB;

// singleton scheduler class to push and pop ready threads.
class _scheduler
{
public:
    static _scheduler& getInstance()
    {
        static _scheduler instance;
        return instance;
    }

    // put a ready thread into the queue
    void put(TCB* thread);

    // get the next thread from the front of the queue
    TCB* get();

    // disable copying
    _scheduler(const _scheduler&) = delete;
    _scheduler& operator=(const _scheduler&) = delete;

private:
    _scheduler() = default;

    // the actual FIFO queue holding the threads
    _threadQueue _readyQueue;
};

#endif //SCHEDULER_HPP