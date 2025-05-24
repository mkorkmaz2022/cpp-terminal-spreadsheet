#ifndef DOUBLE_VALUE_CELL_H
#define DOUBLE_VALUE_CELL_H

#include "valuecell.h"
#include <string>

class DoubleValueCell : public ValueCell
{
public:
    DoubleValueCell(double value);
    ~DoubleValueCell() = default;
    double getDoubleValue() const;
};

#endif // DOUBLE_VALUE_CELL_H
