#include "../h/_threadQueue.hpp"

void _threadQueue::push_back(_schedulerNode *newNode) {
    newNode->next = nullptr;
    if (!_tail) _head = newNode;
    else _tail->next = newNode;
    _tail = newNode;
}

TCB* _threadQueue::pop_front() {
    if (!_head) return nullptr;
    _schedulerNode* oldFirst = _head;
    TCB* thread = oldFirst->thread;
    _head = _head->next;
    if (!_head) _tail = nullptr;
    return thread;
}

bool _threadQueue::empty() const {
    return _head == nullptr;
}
