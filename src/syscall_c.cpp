#include "../h/syscall_c.hpp"

void* mem_alloc(size_t size) {//u blokovima
    if(size == 0) return nullptr;
    size = ((size + MEM_BLOCK_SIZE - 1) / MEM_BLOCK_SIZE);
    __asm__ volatile("mv a1, %0" : : "r" (size));
    __asm__ volatile("mv a0, %0" : : "r" (0x01));
    __asm__ volatile("ecall");
    /*__asm__ volatile("mv a1, %[size]" : : [size] "r"(size));
    __asm__ volatile("mv a0, %0" : : "r"(0x01));

    __asm__ volatile("ecall");*/

    uint64 ret;
    __asm__ volatile("mv %0, a0" : "=r"(ret));
    return (void*) ret;
}

int mem_free(void* ptr) {
    if(ptr == nullptr) return -1;

    __asm__ volatile("mv a1, %[ptr]" : : [ptr] "r"(ptr));
    __asm__ volatile("mv a0, %0" : : "r"(0x02));

    __asm__ volatile("ecall");

    size_t volatile ret;
    __asm__ volatile("mv %0, a0" : "=r"(ret));

    return ret;
}

size_t mem_get_free_space() {
    __asm__ volatile("mv a0, %0" : : "r"(0x03));

    __asm__ volatile("ecall");

    size_t volatile ret;
    __asm__ volatile("mv %0, a0" : "=r"(ret));

    return ret;
}

size_t mem_get_largest_free_block() {
    __asm__ volatile("mv a0, %0" : : "r"(0x04));

    __asm__ volatile("ecall");

    size_t volatile ret;
    __asm__ volatile("mv %0, a0" : "=r"(ret));

    return ret;
}

int thread_create (thread_t* handle, body_t start_routine, void* arg) {

    ;if(start_routine == nullptr) return -1;

    void* stack_space = mem_alloc(DEFAULT_STACK_SIZE);

    __asm__ volatile("mv a4, %[stack_space]" : : [stack_space] "r"(stack_space));
    __asm__ volatile("mv a3, %[arg]" : : [arg] "r"(arg));
    __asm__ volatile("mv a2, %[start_routine]" : : [start_routine] "r"(start_routine));
    __asm__ volatile("mv a1, %[handle]" : : [handle] "r"(handle));
    __asm__ volatile("mv a0, %0" : : "r"(0x11));

    __asm__ volatile("ecall");

    int volatile ret;
    __asm__ volatile("mv %0, a0" : "=r"(ret));

    return ret;
}

int thread_exit (){
    //Gasi tekuću nit. U slučaju neuspeha vraća negativnu vrednost
    __asm__ volatile("mv a0, %0" : : "r"(0x12));

    __asm__ volatile("ecall");

    int volatile ret;
    __asm__ volatile("mv %0, a0" : "=r"(ret));

    return ret;
}

void thread_dispatch (){
    __asm__ volatile("mv a0, %0" : : "r"(0x13));

    __asm__ volatile("ecall");
}

int sem_open (
        sem_t* handle,
        unsigned init
){
    __asm__ volatile("mv a2, %[init]" : : [init] "r"(init));
    __asm__ volatile("mv a1, %[handle]" : : [handle] "r"(handle));
    __asm__ volatile("mv a0, %0" : : "r"(0x21));

    __asm__ volatile("ecall");

    int volatile ret;
    __asm__ volatile("mv %0, a0" : "=r"(ret));

    return ret;
}

int sem_close (sem_t handle){
    __asm__ volatile("mv a1, %[handle]" : : [handle] "r"(handle));
    __asm__ volatile("mv a0, %0" : : "r"(0x22));

    __asm__ volatile("ecall");

    int volatile ret;
    __asm__ volatile("mv %0, a0" : "=r"(ret));

    return ret;
}
int sem_wait (sem_t id){
    __asm__ volatile("mv a1, %[id]" : : [id] "r"(id));
    __asm__ volatile("mv a0, %0" : : "r"(0x23));


    __asm__ volatile("ecall");

    int volatile ret;
    __asm__ volatile("mv %0, a0" : "=r"(ret));

    return ret;
}
int sem_signal (sem_t id){
    __asm__ volatile("mv a1, %[id]" : : [id] "r"(id));
    __asm__ volatile("mv a0, %0" : : "r"(0x24));

    __asm__ volatile("ecall");

    int volatile ret;
    __asm__ volatile("mv %0, a0" : "=r"(ret));

    return ret;
}

char getcc (){
    __asm__ volatile("mv a0, %0" : : "r"(0x41));

    __asm__ volatile("ecall");

    int volatile ret;
    __asm__ volatile("mv %0, a0" : "=r"(ret));

    return ret;
}

void putcc (char c){

    __asm__ volatile("mv a1, %[c]" : : [c] "r"(c));
    __asm__ volatile("mv a0, %0" : : "r"(0x42));

    __asm__ volatile("ecall");
}