#include "../h/Tcb.hpp"
#include "../test/printing.hpp"
#include "../h/riscv.hpp"
#include "../h/syscall_cpp.hpp"
#include "../h/MemoryAllocator.hpp"
#include "../lib/console.h"

extern void userMain();

void userMainWrapper(void* arg) {
    Semaphore* sem = (Semaphore*) arg;
    userMain();
    sem->signal();
}

void idle(void* arg) {
    //Semaphore* sem = (Semaphore*) arg;
    while(1) {
        TCB::dispatch();
    }
}

int main()
{
    MemoryAllocator::getInstance();
    //Scheduler::getInstance();
    Riscv::w_stvec((uint64) Riscv::supervisorTrap);

    TCB* main = TCB::createMain();
    TCB::running = main;


    Thread* idleThread = new Thread(idle, nullptr);
    idleThread->start();

    Semaphore* userSem = new Semaphore(0);
    Thread* userThread = new Thread(userMainWrapper, userSem);
    userThread->start();


    userSem->wait();
    delete userSem;

    printString("Kraj main-a\n");

    return 0;
}