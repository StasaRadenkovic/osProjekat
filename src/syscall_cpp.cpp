#include "../h/syscall_cpp.hpp"
#include "../lib/console.h"

void *operator new(size_t size) {
    return mem_alloc((size+MEM_BLOCK_SIZE-1)/MEM_BLOCK_SIZE);
}

void *operator new[](size_t size) {
    return mem_alloc(size);
}

void operator delete(void *mem) noexcept {
    mem_free(mem);
}

void operator delete[](void *mem) noexcept {
    mem_free(mem);
}

Thread::Thread (void (*body)(void*), void* arg){
    this->body = body;
    this->arg = arg;
    this->myHandle = nullptr;
}

Thread::Thread() {
    this->body = runWrapper;
    this->arg = this;
    this->myHandle = nullptr;
}

Thread::~Thread () {}

void Thread::dispatch (){
    thread_dispatch();
}

/*int Thread::sleep (time_t){
    return 0;
}*/

void Thread::runWrapper(void* thisObj) {
    ((Thread*)thisObj)->run();
}

int Thread::start() {
    thread_create(&myHandle, body, arg);
    if (this->myHandle) return 0;
    else return -1;
}

Semaphore::Semaphore(unsigned int init) {
    sem_open(&this->myHandle, init);
}

Semaphore::~Semaphore (){
    sem_close(myHandle);
}

int Semaphore::wait (){
    return sem_wait(myHandle);
}
int Semaphore::signal (){
    return sem_signal(myHandle);
}

char Console::getc() {
    return getcc();
}

void Console::putc(char c) {
    putcc(c);
}
