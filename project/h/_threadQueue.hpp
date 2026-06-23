//
// Created by os on 8/6/23.
//

#ifndef _THREAD_QUEUE_HPP
#define _THREAD_QUEUE_HPP

class TCB;

// a node wrapper that links threads together into a list
struct _schedulerNode
{
    TCB* thread;
    _schedulerNode* next;
    _schedulerNode(TCB* t = nullptr) : thread(t), next(nullptr) {}
};

// standard FIFO queue controller for managing scheduler nodes
class _threadQueue
{
public:
    // add a node to the end of the queue
    void push_back(_schedulerNode* newNode);

    // remove and return the thread from the front of the queue
    TCB* pop_front();

    // check if the queue is empty
    bool empty() const;

private:
    _schedulerNode* _head = nullptr;
    _schedulerNode* _tail = nullptr;
};

#endif //_THREAD_QUEUE_HPP