#ifndef _SEMAPHORE_HPP
#define _SEMAPHORE_HPP

#include "../h/tcb.hpp"
#include "../h/_blockedQueue.hpp"

class _semaphore
{
private:
    int val;
public:
    _blockedQueue blocked;
    _semaphore(int _val=1): val(_val){};

    static _semaphore* open(int init);

    void wait();
    void signal();

    int get_value(){return val;}

    static void* operator new (size_t size);
    static void operator delete (void* p);

};

#endif //_SEMAPHORE_HPP