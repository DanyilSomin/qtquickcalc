// AI gen

#pragma once
#include "icalccore.h"
#include <string>

class CalcCore : public ICalcCore{
public:
    CalcCore() = default;

    std::string display() const override;
    void pushButton(CalcButtons button) override;

private:
    // ----- helpers -----
    static bool  isDigit(CalcButtons b);
    static bool  isBinaryOp(CalcButtons b);
    static int   digitValue(CalcButtons b);

    bool   hasEntry() const;                     // true if m_entry contains a number to parse
    double currentValue(bool* ok = nullptr) const;
    void   applyPending(double rhs);             // apply m_pending to m_acc using rhs
    void   setDisplayFrom(double v);             // set m_entry from value; handles INF/NAN -> error
    void   setError();

    // After backspace, ensure entry is a valid number; map empty/"-"/"."/"-." -> "0"
    void   normalizeEntryAfterBackspace();

    // ----- state -----
    std::string m_entry;                         // current entry text, e.g. "123.45" or "-0.3"
    double      m_acc      = 0.0;                // accumulator (left operand / running total)
    CalcButtons m_pending  = CalcButtons::Equal; // pending binary op; Equal = “no pending op”
    bool        m_resetOnNextDigit = false;      // first next digit replaces entry after an op or =
    bool        m_error    = false;              // error flag (e.g., divide-by-zero)

    // For repeat '=' behavior (e.g., "12 + 3 = =" → 18 then 21)
    double      m_lastOperand = 0.0;
    bool        m_haveLastOperand = false;
};
