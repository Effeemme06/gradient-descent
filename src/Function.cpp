//Autore : Karima
#include "Function.h"
#include <stdexcept>

//Costruttore: inizializza e registra x,y e costanti nella symbol_table di ExprTk
Function::Function() : m_x(0.0), m_y(0.0), m_expressionStr(""), m_valid(false)
{
  m_symbols.add_variable("x", m_x);
  m_symbols.add_variable("y", m_y);
  m_symbols.add_constants();
}

//compila l'espressione di testo in m_expression e in caso di errore salva messaggio del parser in errorMsg e lascia la funzione marcata come non valida
bool Function::compile(const std::string& exprStr, std::string& errorMsg)
{
  m_valid = false;
  errorMsg.clear();

  //dopo un errore si perde la symbol_table quindi va registrata a ogni compilazione
  m_expression.register_symbol_table(m_symbols); 

  if (!m_parser.compile(exprStr,m_expression))
  {
    errorMsg = m_parser.error();
    return false;
  }

  m_expressionStr = exprStr;
  m_valid = true;
  return true;
}

//true se l'ultima compilazione è andata bene
bool Function::isValid() const
{
  return m_valid;
}

//restituisce la stringa dell'ultima espressione compilata bene
const std::string& Function::getExpressionString() const
{
  return m_expressionStr;
}

//valuta f(x,y) aggiornando le variabili legate all'espressione, lancia logic_error se la funzione non è stata compilata in maniera valida
double Function::evaluate(double x, double y)
{
  if (!m_valid)
  {
    throw std::logic_error("Tentativo di valutare una funzione non valida.");
  }

  m_x = x;
  m_y = y;  
  return m_expression.value();
}

//calcolano la derivata parziale approssimata con il rapporto incrementale centrato e COSTANTE_H
double Function::derivativeX(double x, double y)
{
  const double fPlus = evaluate(x + COSTANTE_H, y);
  const double fMinus = evaluate(x - COSTANTE_H, y);

  return (fPlus - fMinus) / (2.0 * COSTANTE_H);
}

double Function::derivativeY(double x, double y)
{
  const double fPlus = evaluate(x, y + COSTANTE_H);
  const double fMinus = evaluate(x, y - COSTANTE_H);

  return (fPlus - fMinus) / (2.0 * COSTANTE_H);
}
