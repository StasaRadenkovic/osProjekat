#include "../h/Semaphore.hpp"
#include "../h/riscv.hpp"

int Sem::test = 0;
TCB *Sem::blockedptr = nullptr;

int Sem::semWait() {
    if (--val < 0) block();
    if (this->closed) return -1;
    return 0;
}

int Sem::semSignal() {
    if (++val <= 0) unblock();
    return 0;
}

void Sem::block() {
    TCB* old = TCB::running;
    blocked[blockedNum] = old;
    blockedNum++;
    if(blockedNum == 20) Cons::_putc('!');
    TCB::running = Scheduler::get();
    TCB::contextSwitch(&old->context, &TCB::running->context);
}

void Sem::unblock() {
    TCB* t = blocked[--blockedNum];
    if (t) Scheduler::put(t);
}

int Sem::semTryWait() {
    if (this->value() - 1 >= 0) {
        this->val--;
        return 0;
    }
    return 1;
}

int Sem::semTimedWait(time_t timeout) {
    if (--val < 0) {
        this->timeout = timeout;
        block();
    }
    if (this->closed) return -1;
    if (this->timedOut) return -2;
    return 0;
}

int Sem::createSemaphore(Sem** handle, unsigned init) {
    Sem* sem = (Sem*) MemoryAllocator::getInstance()->memAlloc((sizeof(Sem)+MEM_BLOCK_SIZE-1)/MEM_BLOCK_SIZE);
    sem->val = init;
    sem->closed=false;
    sem->blockedNum = 0;
    //), timedOut(false), timeout(-1)
    //Sem* sem = new Sem(init);
    if (!sem) return -1;
    *handle = sem;
    //Sem::allSemaphores.addFirst(sem);
    return 0;
}

int Sem::closeSemaphore(Sem *id) {
    if (id->closed) return -1;
    id->closed = true;

    for(int i=0; i<id->blockedNum; i++) {
        Scheduler::put(id->blocked[i]);
    }
    id->blockedNum = 0;

    return 0;
}