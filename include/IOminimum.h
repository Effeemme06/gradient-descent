// Autore : Karima
#ifndef IOMINIMUM_H
#define IOMINIMUM_H

#include "Function.h"
#include <string>

class IOminimum {
public:
    IOminimum() = delete;

    // Legge da standard input un'espressione matematica valida per ExprTk
    static void readFunction(Function& expression);

    // Legge un numero reale finito da standard input
    static double readDouble(const std::string& prompt);

    // Legge un numero reale strettamente positivo (> 0)
    static double readPositiveDouble(const std::string& prompt);

    // Legge un intero strettamente positivo (> 0)
    static int readPositiveInt(const std::string& prompt);

    // Legge un intervallo [minVal, maxVal] garantendo minVal < maxVal
    static void readInterval(const std::string& axisName, double& minVal, double& maxVal);
};

#endif
