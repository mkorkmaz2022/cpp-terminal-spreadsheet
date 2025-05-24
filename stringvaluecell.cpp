#include "stringvaluecell.h"

StringValueCell::StringValueCell(const std::string &value) : ValueCell(value) {}

std::string StringValueCell::getStringValue() const
{
    return ValueCell::getValue();
}
