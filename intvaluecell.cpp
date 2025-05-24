#include "intvaluecell.h"
#include <stdexcept>

IntValueCell::IntValueCell(int value) : ValueCell(std::to_string(value)) {}

int IntValueCell::getIntValue() const
{
    try
    {
        return std::stoi(value);
    }
    catch (...)
    {
        throw std::invalid_argument("Conversion string to integer failed !!!");
    }
}
