// Autore : Karima
#include "IOminimum.h"
#include <cmath>
#include <iostream>
#include <limits>
#include <string>
#include <stdexcept>

// Pulisce std::cin quando viene scritto qualcosa che non va bene
static void clearInputStream() 
{
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Ripete finchè ExprTk accetta l'espressione
void IOminimum::readFunction(Function& expression) 
{
    std::string exprStr;
    std::string errorMsg;

    while (true) 
    {
        std::cout << "Inserisci f(x, y) (es. x^2 + y^2): ";
        if (!std::getline(std::cin, exprStr)) 
        {
            throw std::runtime_error("Fine input");
        }

        if (exprStr.empty()) 
        {
            std::cout << "Errore: l'espressione non puo' essere vuota." << '\n';
            continue;
        }

        if (expression.compile(exprStr, errorMsg)) 
        {
            return;
        }

        std::cout << "Espressione non valida; " << errorMsg << '\n';
        std::cout << "Riprova usando le variabili 'x' e 'y' \n";
    }
}

double IOminimum::readDouble(const std::string& prompt) 
{
    double value = 0.0;
    while (true) 
    {
        std::cout << prompt;
        if (std::cin >> value && std::isfinite(value))   // Legge il primo numero sulla riga e ignora il resto
        {
            clearInputStream();
            return value;
        }
        
        if (std::cin.eof()) 
        {
            throw std::runtime_error("Fine input.");
        }
        std::cout << "Errore: inserisci un numero valido.\n";
        clearInputStream();
    }
}

double IOminimum::readPositiveDouble(const std::string& prompt) 
{
    while (true) 
    {
        double value = readDouble(prompt);
        if (value > 0.0) 
        {
          return value;
        }
        std::cout << "Errore: il valore deve essere maggiore di 0.\n";
    }
}

int IOminimum::readPositiveInt(const std::string& prompt) 
{
    int value = 0;
    while (true) 
    {
        std::cout << prompt;
        if (std::cin >> value) // legge il primo numero e scarta il resto
        {
            clearInputStream();
            if (value > 0) 
            {
              return value;
            }
            std::cout << "Errore: il valore deve essere maggiore di 0.\n";
            continue;
        }
            
        if (std::cin.eof()) 
        {
            throw std::runtime_error("Fine input");
        }
            
        std::cout << "Errore: inserisci un numero intero valido.\n" ;
        
        clearInputStream();
    }
}

void IOminimum::readInterval(const std::string& axisName, double& minVal, double& maxVal) 
{
    while (true) 
    {
        minVal = readDouble("Inserisci minimo per " + axisName + ": ");
        maxVal = readDouble("Inserisci massimo per " + axisName + ": ");
      
        if (minVal < maxVal) 
        {
            return;
        }
       
        std::cout << "Errore: il minimo deve essere minore del massimo \n";
    }
}
