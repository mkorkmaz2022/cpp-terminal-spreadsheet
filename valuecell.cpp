#include "valuecell.h"

ValueCell::ValueCell(const std::string &value)
    : value(value) {}

void ValueCell::setValue(const std::string &v)
{
    value = v;
}

std::string ValueCell::getValue() const { return value; }
