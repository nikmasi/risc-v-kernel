#ifndef RISCV_HPP
#define RISCV_HPP

#include "../lib/hw.h"
#include "../h/_csr_bits.hpp"
#include "../h/_csr_access.hpp"

class Riscv
{
public:
    static void popSppSpie();
    static void ivt();

    static void supervisorTrapEcall();
    static void supervisorTrapTimer();
    static void supervisorTrapConsole();
private:
    static void handleSupervisorTrapEcall();
    static void handleSupervisorTrapTimer();
    static void handleSupervisorTrapConsole();
};

#endif // RISCV_HPP