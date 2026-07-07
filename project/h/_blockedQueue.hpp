//
// Created by os on 8/10/23.
//

#ifndef _BLOCKED_QUEUE_HPP
#define _BLOCKED_QUEUE_HPP

#include "../h/_scheduler.hpp"

class _blockedQueue {
private:
    _schedulerNode* _head = nullptr;
    _schedulerNode* _tail = nullptr;

public:
    void put(TCB* t);
    TCB* get();
    bool empty();
};

#endif //_BLOCKED_QUEUE_HPP