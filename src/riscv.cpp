#include  "../h/riscv.hpp"
#include "../h/Semaphore.hpp"
#include "../h/Console.hpp"

void Riscv::popSppSpie()
{
    __asm__ volatile ("csrw sepc, ra");
    __asm__ volatile ("sret");
}

void Riscv::handleSupervisorTrap()
{
    uint64 volatile scause = r_scause();
    size_t volatile sepc = r_sepc();
    size_t volatile sstatus = r_sstatus();
    if (scause == 0x8000000000000001UL)
    {
        // interrupt: yes; cause code: supervisor software interrupt (CLINT; machine timer interrupt)
        mc_sip(SIP_SSIP);
    }
    else if(scause == 0x8000000000000009UL){
        // interrupt: yes; cause code: supervisor external interrupt (PLIC; could be keyboard)
        console_handler();
    }
    else if (scause == 9 || scause == 8)
    {
        // ecall from system/user mode
        sepc += 4;

        uint64 volatile code = r_reg(10); //cita a0
        switch (code) {
            case 0:{
                w_reg(10, 0xf);
                break;
            }
            // mem_alloc
            case 1: {

                size_t volatile size = r_reg(11);
                void* retVal = MemoryAllocator::getInstance()->memAlloc(size);
                w_reg(10, (uint64) retVal);
                break;
            }
                // mem_free
            case 0x02: {
                void *volatile startAddr = (void *) r_reg(11);
                int retVal = MemoryAllocator::getInstance()->memFree(startAddr);

                w_reg(10, retVal);
                break;
            }
            // thread_create
            case 0x11: {
                TCB **threadHandlePtr = (TCB**) r_reg(11);
                TCB::Body startRoutine= (TCB::Body) r_reg(12);
                void *arg = (void *)r_reg(13);
                uint64* stackSpace = (uint64*) r_reg(14);

                if (threadHandlePtr == nullptr || startRoutine == nullptr || (void*) stackSpace == nullptr) {
                    w_reg(10, -1);
                }
                else {
                    *threadHandlePtr = new TCB(startRoutine, arg, stackSpace);
                    //int retVal = TCB::createThread(threadHandlePtr, startRoutine, arg, stackSpace);
                    int retVal = 0;
                    w_reg(10, retVal);
                }
                break;
            }
                // thread_exit
            case 0x12: {
                int retVal = TCB::threadExit();
                w_reg(10 ,retVal);
                break;
            }
                // thread_dispatch
            case 0x13: {
                TCB::dispatch();
                break;
            }
            // sem_open
            case 0x21: {
                Sem** handle = (Sem**) r_reg(11);
                unsigned init = (unsigned) r_reg(12);
                int retVal = Sem::createSemaphore(handle, init);

                w_reg(10, retVal);
                break;
            }
            // sem_close
            case 0x22: {
                Sem* id = (Sem*) r_reg(11);
                int retVal = Sem::closeSemaphore(id);
                delete id;

                w_reg(10, retVal);
                break;
            }
                // sem_wait
            case 0x23: {
                Sem* id = (Sem*) r_reg(11);
                int retVal = id->semWait();

                w_reg(10, retVal);
                break;
            }
                // sem_signal
            case 0x24: {
                Sem* id = (Sem*) r_reg(11);
                int retVal = id->semSignal();

                w_reg(10, retVal);
                break;
            }
                // getc
            case 0x41: {
                //char retVal = Cons::_getc();
                char retVal = __getc();

                w_reg(10, retVal);
                break;
            }
                // putc
            case 0x42: {
                char c = (char) r_reg(11);
                Cons::_putc(c);
                break;
            }
                // unsupported system call code
            default: {
                //printString("Unsupported system call code.");
                Cons::_putc('!');
                break;
            }
        }
    }
    /*else if (scause == 2){
// try to read instruction at sepc
        uint32 instr = *(uint32*) sepc;
        char buf[16];
        int i;

        i = 0;
        do{
            buf[i++] = instr % 16;
        }while((instr /= 16) != 0);

        while(--i >= 0)
            Cons::_putc(buf[i]);

    }*/
    else
    {
        // unexpected trap cause
        //printInteger(scause);
        Cons::_putc('!');
        uint32 val = 0x5555;
        uint64 addr = 0x100000;
        __asm__ volatile("sw %[val], 0(%[addr])" : : [val] "r" (val), [addr] "r" (addr));
    }

    w_sstatus(sstatus);
    w_sepc(sepc);
}