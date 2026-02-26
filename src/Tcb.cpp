//
// Created by marko on 20.4.22..
//

#include "../h/Tcb.hpp"
#include "../h/riscv.hpp"

TCB *TCB::running = nullptr;

uint64 TCB::timeSliceCounter = 0;

void TCB::yield()
{
    __asm__ volatile ("ecall");
}

void TCB::dispatch()
{
    TCB *old = running;
    if (!old->isFinished()) { Scheduler::put(old); }
    running = Scheduler::get();

    TCB::contextSwitch(&old->context, &running->context);
}

void TCB::threadWrapper()
{
    Riscv::popSppSpie();
    running->body(running->arg);
    thread_exit();
}

int TCB::createThread(TCB **handlePtr, Body body, void *arg, uint64* stack) {
    MemoryAllocator* myAlloc = MemoryAllocator::getInstance();
    TCB* newTCB = (TCB*) myAlloc->memAlloc((sizeof(TCB)+MEM_BLOCK_SIZE-1)/MEM_BLOCK_SIZE);
    newTCB->context ={(uint64) (stack + STACK_SIZE), (uint64) threadWrapper};
    newTCB->body = body;
    newTCB->stack = stack;
    newTCB->finished = false;
    newTCB->arg = arg;
    *handlePtr = newTCB;
    Scheduler::put(*handlePtr);
    return 0;
}

TCB::TCB(Body body, void *arg, uint64* st) :
        context({(uint64) (st + STACK_SIZE),(uint64) threadWrapper}),
        body(body),
        arg(arg),
        stack(st),
        finished(false)
{
    Scheduler::put(this);
}

int TCB::threadExit() {
    running->setFinished(true);
    dispatch();
    return 0;
}

TCB::~TCB() {
    MemoryAllocator::getInstance()->memFree(stack);
}

TCB* TCB::createMain(){
    TCB* t = (TCB*)MemoryAllocator::getInstance()->memAlloc((sizeof(TCB)+MEM_BLOCK_SIZE-1)/MEM_BLOCK_SIZE);
    if (!t) return nullptr;

    t->body   = nullptr;
    t->arg    = nullptr;
    t->stack  = nullptr;
    t->finished = false;
    t->context.ra = (uint64)(&threadWrapper);
    t->context.sp = 0;
    t->timeSlice=DEFAULT_TIME_SLICE;
    return t;
}