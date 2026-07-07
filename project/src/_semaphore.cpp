#include "../h/_semaphore.hpp"

void _semaphore::wait()
{
    val--;

    if (val < 0){
        TCB::running->setPhase(TCB::BLOCKED);
        blocked.put(TCB::running);
        TCB::dispatch();
    }
}

void _semaphore::signal()
{
    if (++val <= 0){
        TCB* t = blocked.get();
        if (t){
            t->setPhase(TCB::READY);
            _scheduler::getInstance().put(t);
        }
    }
}

_semaphore* _semaphore::open(int init)
{
    return new _semaphore(init);
}

void *_semaphore::operator new(size_t size)
{
    return _memAllocator::getInstance()._mem_alloc(size);
}

void _semaphore::operator delete(void *p)
{
    _memAllocator::getInstance()._mem_free(p);
    return;
}
