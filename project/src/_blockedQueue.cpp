#include "../h/_blockedQueue.hpp"

#include "../h/tcb.hpp"

void _blockedQueue::put(TCB *t) {
    _schedulerNode* node = &t->schedulerNode;
    node->next = nullptr;
    if (!_tail)
        _head = node;
    else
        _tail->next = node;
    _tail = node;
}

TCB* _blockedQueue::get()
{
    if (!_head) return nullptr;

    _schedulerNode* old = _head;
    TCB* t = old->thread;
    _head = old->next;

    if (!_head)
        _tail = nullptr;
    old->next = nullptr;

    return t;
}

bool _blockedQueue::empty() {
    return _head == nullptr;
}
