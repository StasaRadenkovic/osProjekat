#ifndef PROJECT_BASE_V1_1_SYSCALL_C_H
#define PROJECT_BASE_V1_1_SYSCALL_C_H

#include "../lib/hw.h"

void* mem_alloc (size_t size);

int mem_free (void*);

size_t mem_get_free_space();

size_t mem_get_largest_free_block();

class TCB;

typedef TCB* thread_t;
typedef void (*body_t)(void*);

int thread_create (
        thread_t* handle,
        body_t start_routine,
        void* arg
);

int thread_exit ();

void thread_dispatch ();

class Sem;
typedef Sem* sem_t;

int sem_open (
        sem_t* handle,
        unsigned init
);

int sem_close (sem_t handle);

int sem_wait (sem_t id);

int sem_signal (sem_t id);
/*
0x31 typedef unsigned long time_t;

int time_sleep (time_t);
Uspavljuje pozivajuću nit na zadati period u internim
jedinicama vremena (periodama tajmera). U slučaju uspeha
        vraća 0, a u slučaju neuspeha vraća negativnu vrednost (kôd
greške).*/

const int EOF = -1;

char getcc ();

void putcc (char);

#endif //PROJECT_BASE_V1_1_SYSCALL_C_H
