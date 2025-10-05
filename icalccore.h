#pragma once

#include "calcbuttons.h"

#include <string>

class ICalcCore
{
public:
    virtual ~ICalcCore() = default;

    virtual std::string display() const = 0;
    virtual void pushButton(CalcButtons button) = 0;
};
