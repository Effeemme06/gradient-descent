//Autori : Karima
#ifndef FUNCTION_H
#define FUNCTION_H

#include "exprtk.hpp"
#include <string>

class Function
{
  private:

    double m_x, m_y; // variabili x e y di f 

    exprtk::symbol_table<double> m_symbols;
    exprtk::parser<double> m_parser;
    exprtk::expression<double> m_expression;

    std::string m_expressionStr;
    bool m_valid;
    static constexpr double COSTANTE_H = 1e-5;

  public:
    Function();
    Function(const Function& other) = delete;
    Function& operator=(const Function& other) = delete;

    //compila espressione ricevuta in input // da true se valida
    bool compile(const std::string& exprStr, std::string& errorMsg);

    bool isValid() const;
    const std::string& getExpressionString() const;

    //valutazione della funzione f(x,y)
    double evaluate(double x, double y) const;

    //approssimano le derivate parziali tramite rapporto incrementale centrato (COSTANTE_H)
    double derivativeX (double x, double y) const;
    double derivativeY(double x, double y) const;
};
#endif
