#ifndef OS1_VEZBE07_RISCV_CONTEXT_SWITCH_2_INTERRUPT_TCB_HPP
#define OS1_VEZBE07_RISCV_CONTEXT_SWITCH_2_INTERRUPT_TCB_HPP

#include "../lib/hw.h"
#include "scheduler.hpp"
#include "syscall_c.hpp"

// Thread Control Block
class TCB
{
private:
    struct Context
    {
        uint64 sp;
        uint64 ra;
    };
public:
    using Body = void (*)(void*);

    ~TCB();

    bool isFinished() const { return finished; }

    void setFinished(bool value) { finished = value; }

    uint64 getTimeSlice() const { return timeSlice; }

    static int createThread(TCB** handle, Body body, void* arg, uint64* stack);

    static void yield();

    static TCB *running;

    static void contextSwitch(Context *oldContext, Context *runningContext);

    Context context;

    static void dispatch();

    static TCB* createMain();


private:

    TCB(Body body, void *arg, uint64* stack);

    Body body;
    void *arg;
    uint64 *stack;
    uint64 timeSlice;
    bool finished;

    friend class Riscv;

    static void threadWrapper();

    static int threadExit();

    static uint64 timeSliceCounter;

    static uint64 constexpr STACK_SIZE = 1024;
    static uint64 constexpr TIME_SLICE = 2;
};

#endif //OS1_VEZBE07_RISCV_CONTEXT_SWITCH_2_INTERRUPT_TCB_HPP
