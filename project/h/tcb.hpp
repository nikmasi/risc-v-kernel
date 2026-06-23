//
// Created by os on 8/4/23.
//

#ifndef _TCB_HPP
#define _TCB_HPP

#include "../lib/hw.h"
#include "../h/_scheduler.hpp"
#include "../h/_memAllocator.hpp"

class TCB
{
public:
    _schedulerNode schedulerNode;

    enum Phase{CREATED, READY, RUNNING, BLOCKED, FINISHED};
    bool isFinished() {return phase == FINISHED;};
    void setPhase(Phase p) {phase = p;}

    static bool shouldBeStarted;
    void deleteStack();

    static time_t timeSliceCounter;
    static TCB* firstInSleepQueue;
    uint64 getTimeSlice() const { return timeSlice; }

    TCB* getNextInSleepQueue() {return nextInSleepQueue;}
    void setNextInSleepQueue(TCB* next) {nextInSleepQueue = next;}

    int getId() {return myId;}

    static int createTCB(TCB** handle, void (*start_routine)(void*), void* arg, void* stack_space, time_t timeSlice = DEFAULT_TIME_SLICE);
    static TCB *running;

    static void dispatch();
    static int exit();
    static void join(TCB* thread);
    static void sleep(time_t time);
    static void wakeUp();

private:
    struct Context {
        uint64 ra;
        uint64 sp;
    };

    void(*body)(void*);
    void* argument;
    uint64 *stack;
    Context context;
    time_t timeSlice;
    time_t differenceSleepTime;
    Phase phase;
    static int id;
    int myId;
    TCB* nextInSleepQueue;

    static void threadWrapper();
    static void contextSwitch(Context *oldContext, Context *runningContext);

    friend class Riscv;
};

#endif //_TCB_HPP
