#include "../h/scheduler.hpp"

List<TCB> Scheduler::readyThreadQueue;
int Scheduler::num=0;

TCB *Scheduler::get()
{
    num--;
    return readyThreadQueue.removeFirst();
}

void Scheduler::put(TCB *ccb)
{
    readyThreadQueue.addLast(ccb);
    num++;
}

TCB* Scheduler::peek() {
    return readyThreadQueue.peekFirst();
}