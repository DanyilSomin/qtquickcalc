// AI gen

#include "calccore.h"
#include "calcbuttons.h"

#include <cmath>
#include <iomanip>
#include <sstream>

// ---------- small helpers ----------
bool CalcCore::isBinaryOp(CalcButtons b) {
    return b == CalcButtons::Plus
           || b == CalcButtons::Minus
           || b == CalcButtons::Multiply
           || b == CalcButtons::Divide;
}

bool CalcCore::isDigit(CalcButtons b) {
    return b >= CalcButtons::Digit0 && b <= CalcButtons::Digit9;
}

int CalcCore::digitValue(CalcButtons b) {
    return static_cast<int>(b) - static_cast<int>(CalcButtons::Digit0);
}

bool CalcCore::hasEntry() const {
    // “has entry” means there’s a parseable number entered
    if (m_entry.empty()) return false;
    if (m_entry == "-" || m_entry == "." || m_entry == "-.") return false;
    return true;
}

double CalcCore::currentValue(bool* ok) const {
    if (m_error) { if (ok) *ok = false; return 0.0; }
    if (!hasEntry()) { if (ok) *ok = true; return 0.0; }
    try {
        double v = std::stod(m_entry);
        if (ok) *ok = true;
        return v;
    } catch (...) {
        if (ok) *ok = false;
        return 0.0;
    }
}

void CalcCore::setDisplayFrom(double v) {
    if (std::isnan(v) || std::isinf(v)) { setError(); return; }
    std::ostringstream os;
    os << std::setprecision(15) << std::defaultfloat << v;
    m_entry = os.str();
    if (m_entry == "-0") m_entry = "0";
}

void CalcCore::setError() {
    m_error = true;
    m_entry = "ERR";
    m_acc   = 0.0;
    m_pending = CalcButtons::Equal;
    m_resetOnNextDigit = true;
    m_haveLastOperand = false;
}

void CalcCore::normalizeEntryAfterBackspace() {
    // If entry became empty or an unparseable fragment, show "0"
    if (m_entry.empty() || m_entry == "-" || m_entry == "." || m_entry == "-.")
        m_entry = "0";
}

void CalcCore::applyPending(double rhs) {
    switch (m_pending) {
    case CalcButtons::Plus:      m_acc += rhs; break;
    case CalcButtons::Minus:     m_acc -= rhs; break;
    case CalcButtons::Multiply:  m_acc *= rhs; break;
    case CalcButtons::Divide:
        if (rhs == 0.0) { setError(); return; }
        m_acc /= rhs;
        break;
    default: // Equal => no pending op: start with rhs
        m_acc = rhs; break;
    }
}

// ---------- ICalcCore ----------
std::string CalcCore::display() const {
    if (m_error) return "ERR";
    if (!m_entry.empty()) return m_entry;

    // show accumulator when entry is empty
    std::ostringstream os;
    os << std::setprecision(15) << std::defaultfloat << m_acc;
    std::string s = os.str();
    if (s == "-0") s = "0";
    return s;
}

void CalcCore::pushButton(CalcButtons b) {
    if (m_error) {
        if (b == CalcButtons::AC) {
            m_error = false;
            m_entry.clear();
            m_acc = 0.0;
            m_pending = CalcButtons::Equal;
            m_resetOnNextDigit = false;
            m_haveLastOperand = false;
        }
        return;
    }

    // ----- digits -----
    if (isDigit(b)) {
        if (m_resetOnNextDigit) { m_entry.clear(); m_resetOnNextDigit = false; }
        // avoid "0001" (allow "0." case)
        if (m_entry == "0") m_entry.clear();
        m_entry.push_back(static_cast<char>('0' + digitValue(b)));
        return;
    }

    // ----- dot -----
    if (b == CalcButtons::Dot) {
        if (m_resetOnNextDigit) { m_entry.clear(); m_resetOnNextDigit = false; }
        if (m_entry.empty()) m_entry = "0";
        if (m_entry.find('.') == std::string::npos) m_entry.push_back('.');
        return;
    }

    // ----- AC -----
    if (b == CalcButtons::AC) {
        m_entry.clear();
        m_acc = 0.0;
        m_pending = CalcButtons::Equal;
        m_resetOnNextDigit = false;
        m_error = false;
        m_haveLastOperand = false;
        return;
    }

    // ----- backspace -----
    if (b == CalcButtons::Delete) {
        if (!m_entry.empty()) {
            m_entry.pop_back();
            normalizeEntryAfterBackspace();  // <- key change: show "0" when last digit removed
        } else {
            // If there was no entry (we were showing accumulator), make it "0"
            m_entry = "0";
        }
        return;
    }

    // ----- negate -----
    if (b == CalcButtons::Negate) {
        if (hasEntry()) {
            if (!m_entry.empty() && m_entry.front() == '-') m_entry.erase(m_entry.begin());
            else m_entry.insert(m_entry.begin(), '-');
        } else {
            // negate accumulator as a fresh entry
            setDisplayFrom(-m_acc);
        }
        return;
    }

    // ----- percent -----
    if (b == CalcButtons::Percent) {
        // If we have a pending op and accumulator, treat entry as percent of acc
        if (isBinaryOp(m_pending) && (m_acc != 0.0 || hasEntry())) {
            bool ok = false;
            double rhs = currentValue(&ok);
            if (!ok) { setError(); return; }
            double pct = (rhs / 100.0) * m_acc;
            setDisplayFrom(pct);
        } else {
            // otherwise entry / 100
            bool ok = false;
            double v = currentValue(&ok);
            if (ok) setDisplayFrom(v / 100.0);
        }
        return;
    }

    // ----- binary operators or equal -----
    if (isBinaryOp(b) || b == CalcButtons::Equal) {
        if (hasEntry()) {
            bool ok = false;
            double rhs = currentValue(&ok);
            if (!ok) { setError(); return; }

            applyPending(rhs);
            if (m_error) return;

            // update last operand for repeat '='
            m_lastOperand = rhs;
            m_haveLastOperand = true;

            // show result and prep next entry
            setDisplayFrom(m_acc);
            m_resetOnNextDigit = true;

            // set/clear pending
            if (isBinaryOp(b)) {
                m_pending = b;
            } else {
                m_pending = CalcButtons::Equal;
            }
            return;
        } else {
            // No new entry: change pending op or repeat '='
            if (isBinaryOp(b)) {
                m_pending = b; // do not apply yet
            } else { // '='
                if (m_haveLastOperand) {
                    applyPending(m_lastOperand);
                    if (m_error) return;
                    setDisplayFrom(m_acc);
                    m_resetOnNextDigit = true;
                    m_pending = CalcButtons::Equal;
                }
            }
            return;
        }
    }

    // unknown button -> ignore
}
