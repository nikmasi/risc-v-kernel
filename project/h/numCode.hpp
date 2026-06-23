//
// Created by os on 7/31/23.
//

#ifndef PROJECT_BASE_NUM_CODE_HPP
#define PROJECT_BASE_NUM_CODE_HPP

// uint64 required because RISC-V interrupt codes use the 64th bit,
// which overflows the default 32-bit signed 'int' type.

// Chosen over a traditional 'enum' to provide strong type safety
// (prevents accidental implicit integer conversions) and to avoid global naming conflicts.
enum class numCode : uint64
{
    MEM_ALLOC = 0x01,
    MEM_FREE = 0x02,
    THREAD_CREATE = 0x11,
    THREAD_EXIT = 0x12,
    THREAD_DISPATCH = 0x13,
    THREAD_JOIN=0x14,
    SEM_OPEN= 0x21,
    SEM_CLOSE = 0x22,
    SEM_WAIT = 0x23,
    SEM_SIGNAL = 0x24,
    TIME_SLEEP=0x31,
    GETC = 0x41,
    PUTC = 0x42,

    TIMER = 0x8000000000000001,
    HARDWARE = 0x8000000000000009,
};

#endif //PROJECT_BASE_NUM_CODE_HPP