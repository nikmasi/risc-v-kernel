//
// Created by os on 8/4/23.
//
#include "../h/syscall_c.h"

void* mem_alloc(size_t size) {
    size = (size + _memAllocator::sizeOfHeader + MEM_BLOCK_SIZE - 1)/MEM_BLOCK_SIZE;

    if(size <= 0) return nullptr;
    uint64 res;

    __asm__ volatile("mv a1, %0" : : "r" (size)); // in a1 is size
    __asm__ volatile("li a0, 0x01"); // in a0 is code
    __asm__ volatile("ecall");

    __asm__ volatile("mv %0, a0" : "=r" (res));
    return (void*)res;
}

int mem_free(void* address) {
    if(!address) return -1;
    uint64 res;

    __asm__ volatile("mv a1, %0" : : "r"((uint64) address)); // in a1 is address
    __asm__ volatile("li a0, 0x02"); // in a0 is code
    __asm__ volatile("ecall");
    __asm__ volatile("mv %0, a0" : "=r" (res)); //read return val
    return res;
}

int thread_create (thread_t* handle, void(*start_routine)(void*), void* arg) {
    if(!start_routine) return -1;

    void* stack_sp = mem_alloc(DEFAULT_STACK_SIZE); // stack allocation
    void* stack_space = (char *)stack_sp + DEFAULT_STACK_SIZE; //down
    if(!stack_space) return -1;

    uint64 res;
    uint64 argument_ss = (uint64)stack_space;
    uint64 argument_arg = (uint64)arg;
    uint64 argument_sr = uint64(start_routine);
    uint64 argument_h = (uint64)handle;

    __asm__ volatile("mv a4, %0" :: "r"(argument_ss)); // a4

    __asm__ volatile("mv a3, %0" :: "r"(argument_arg)); // a3
    __asm__ volatile("mv a2, %0" :: "r"(argument_sr)); // a2
    __asm__ volatile("mv a1, %0" :: "r"(argument_h)); //a1
    __asm__ volatile("li a0, 0x11"); //in a0 is code
    __asm__ volatile("ecall");
    __asm__ volatile("mv %0, a0" : "=r"(res)); //read return value
    return res;
}

int thread_exit () {
    uint64 res;
    __asm__ volatile("li a0, 0x12"); // in a0 is code
    __asm__ volatile("ecall");
    __asm__ volatile("mv %0, a0" : "=r" (res)); //read return value
    return res;
}

void thread_dispatch () {
    __asm__ volatile("li a0, 0x13"); // in a0 is code
    __asm__ volatile("ecall");
}

void thread_join (thread_t handle) {
    uint64 argument_h = uint64(handle);
    __asm__ volatile("mv a1, %0" :: "r"(argument_h)); //a1
    __asm__ volatile("li a0, 0x14"); // in a0 is code
    __asm__ volatile("ecall");
}


int sem_open (sem_t* handle, unsigned init) {
    uint64 argument = uint64(init);
    uint64 argument_h = uint64(handle);
    uint64 res;
    __asm__ volatile("mv a2, %0" : : "r"(argument)); // a2
    __asm__ volatile("mv a1, %0" : : "r"(argument_h)); // a1
    __asm__ volatile("li a0, 0x21"); // in a0 is code
    __asm__ volatile("ecall");
    __asm__ volatile("mv %[v], a0" : [v] "=r" (res)); //read return value
    return res;
}

int sem_close (sem_t handle) {
    uint64 argument = (uint64)handle;
    uint64 res;
    __asm__ volatile("mv a1, %0" : : "r"(argument)); // a1
    __asm__ volatile("li a0, 0x22"); //u a0 upisuje kod poziva
    __asm__ volatile("ecall");
    __asm__ volatile("mv %0, a0" : "=r" (res)); //read return value
    return res;
}

int sem_wait (sem_t id) {
    uint64 argument = (uint64)id;
    uint64 res;
    __asm__ volatile("mv a1, %0" : : "r"(argument)); // a1
    __asm__ volatile("li a0, 0x23"); // in a0 is code
    __asm__ volatile("ecall");
    __asm__ volatile("mv %0, a0" : "=r" (res)); //read return value
    return res;
}

int sem_signal (sem_t id) {
    uint64 argument = (uint64)id;
    uint64 res;
    __asm__ volatile("mv a1, %0" : : "r"(argument)); // a1
    __asm__ volatile("li a0, 0x24"); // in a0 is code
    __asm__ volatile("ecall");
    __asm__ volatile("mv %0, a0" : "=r" (res)); //read return value
    return res;
}

int time_sleep(time_t time) {
    if(time <= 0) return -1;
    uint64 argument = (uint64)time;
    __asm__ volatile("mv a1, %0" : : "r"(argument)); // a1
    __asm__ volatile("li a0, 0x31"); //in a0 is code
    __asm__ volatile("ecall");
    return 0;
}

char getc() {
    char res;
    __asm__ volatile("li a0, 0x41"); // in a0 is code
    __asm__ volatile("ecall");
    __asm__ volatile("mv %0, a0" : "=r" (res)); // read return type
    return res;
}

void putc(char c) {
    __asm__ volatile("mv a1, %0" : : "r"(c)); // c go to a1
    __asm__ volatile("li a0, 0x42"); //in a0 is code
    __asm__ volatile("ecall");
}