#include "doublevaluecell.h"
#include <stdexcept>

DoubleValueCell::DoubleValueCell(double value) : ValueCell(std::to_string(value)) {}

double DoubleValueCell::getDoubleValue() const
{
    try
    {
        return std::stod(value);
    }
    catch (...)
    {
        throw std::invalid_argument("Conversion string to double failed !!!");
    }
}
