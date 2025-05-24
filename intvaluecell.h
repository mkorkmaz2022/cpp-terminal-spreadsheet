#ifndef INT_VALUE_CELL_H
#define INT_VALUE_CELL_H

#include "valuecell.h"
#include <string>

class IntValueCell : public ValueCell
{
public:
    IntValueCell(int value);
    ~IntValueCell() = default;
    int getIntValue() const;
};

#endif // INT_VALUE_CELL_H
