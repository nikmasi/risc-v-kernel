#ifndef CSR_ACCESS_HPP
#define CSR_ACCESS_HPP

#include "../lib/hw.h"

namespace _CSR
{
    inline uint64 r_scause()
    {
        uint64 volatile scause;
        __asm__ volatile ("csrr %0, scause" : "=r"(scause));
        return scause;
    }

    inline void w_scause(uint64 scause)
    {
        __asm__ volatile ("csrw scause, %0" : : "r"(scause));
    }

    inline uint64 r_sepc()
    {
        uint64 volatile sepc;
        __asm__ volatile ("csrr %0, sepc" : "=r"(sepc));
        return sepc;
    }

    inline void w_sepc(uint64 sepc)
    {
        __asm__ volatile ("csrw sepc, %0" : : "r"(sepc));
    }

    inline uint64 r_stvec()
    {
        uint64 volatile stvec;
        __asm__ volatile ("csrr %0, stvec" : "=r"(stvec));
        return stvec;
    }

    inline void w_stvec(uint64 stvec)
    {
        __asm__ volatile ("csrw stvec, %0" : : "r"(stvec));
    }

    inline uint64 r_stval()
    {
        uint64 volatile stval;
        __asm__ volatile ("csrr %0, stval" :  "=r"(stval));
        return stval;
    }

    inline void w_stval(uint64 stval)
    {
        __asm__ volatile ("csrw stval, %0" : : "r"(stval));
    }

    inline uint64 r_sip()
    {
        uint64 volatile sip;
        __asm__ volatile ("csrr %0, sip" : "=r"(sip));
        return sip;
    }

    inline void w_sip(uint64 sip)
    {
        __asm__ volatile ("csrw sip, %0" : :  "r"(sip));
    }

    inline void ms_sip(uint64 mask)
    {
        __asm__ volatile ("csrs sip, %0" : :  "r"(mask));
    }

    inline void mc_sip(uint64 mask)
    {
        __asm__ volatile ("csrc sip, %0" : : "r"(mask));
    }

    inline void ms_sstatus(uint64 mask)
    {
        __asm__ volatile ("csrs sstatus, %0" : : "r"(mask));
    }

    inline void mc_sstatus(uint64 mask)
    {
        __asm__ volatile ("csrc sstatus, %0" : : "r"(mask));
    }

    inline uint64 r_sstatus()
    {
        uint64 volatile sstatus;
        __asm__ volatile ("csrr %0, sstatus" : "=r"(sstatus));
        return sstatus;
    }

    inline void w_sstatus(uint64 sstatus)
    {
        __asm__ volatile ("csrw sstatus, %0" : : "r"(sstatus));
    }

    inline uint64 r_sie()
    {
        uint64 volatile sie;
        __asm__ volatile ("csrr %0, sie" : "=r"(sie));
        return sie;
    }

    inline void w_sie(uint64 sie)
    {
        __asm__ volatile ("csrw sie, %0" : : "r"(sie));
    }

    inline void ms_sie(uint64 mask)
    {
        __asm__ volatile ("csrs sie, %0" : : "r"(mask));
    }

    inline void mc_sie(uint64 mask)
    {
        __asm__ volatile ("csrc sie, %0" : : "r"(mask));
    }
}

#endif // CSR_ACCESS_HPP