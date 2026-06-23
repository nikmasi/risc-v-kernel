#ifndef CSR_BITS_HPP
#define CSR_BITS_HPP

namespace _CSR
{
    //BitMaskSip: Supervisor Interrupt Pending Register (sip)
    enum BitMaskSip : unsigned long long
    {
        SIP_SSIP = (1ULL << 1),  // Supervisor Software Interrupt Pending
        SIP_STIP = (1ULL << 5),  // Supervisor Timer Interrupt Pending
        SIP_SEIP = (1ULL << 9),  // Supervisor External Interrupt Pending
    };

     //BitMaskSstatus: Supervisor Status Register (sstatus)
    enum BitMaskSstatus : unsigned long long
    {
        SSTATUS_SIE  = (1ULL << 1),  // Supervisor Interrupt Enable
        SSTATUS_SPIE = (1ULL << 5),  // Supervisor Previous Interrupt Enable (Saves SIE state on trap)
        SSTATUS_SPP  = (1ULL << 8),  // Supervisor Previous Privilege (Saves mode on trap: 0=User, 1=Supervisor)
    };
}

#endif // CSR_BITS_HPP