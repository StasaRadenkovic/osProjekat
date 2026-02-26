#ifndef PROJECT_BASE_V1_1_SEMAPHORE_HPP
#define PROJECT_BASE_V1_1_SEMAPHORE_HPP

#include "list.hpp"
#include "Tcb.hpp"
#include "MemoryAllocator.hpp"
#include "Console.hpp"

class Sem {
public:
    Sem (unsigned init): val(init), closed(false), timedOut(false), timeout(-1), blockedNum(0) {}

    int semWait();
    int semSignal();

    int value() const { return val; }

    int semTryWait();

    int semTimedWait(time_t timeout);

    static int createSemaphore(Sem** handle, unsigned init);

    static int closeSemaphore(Sem* id);
    //static void initAllSemaphores();
private:
    int val;
    bool closed;
    bool timedOut;
    time_t timeout;
    TCB *blocked[20];
    int blockedNum;

    //static List<Sem> allSemaphores;

    static int test;

    static TCB* blockedptr;

    void block();
    void unblock();

    friend class RISCV;
};

#endif //PROJECT_BASE_V1_1_SEMAPHORE_HPP
