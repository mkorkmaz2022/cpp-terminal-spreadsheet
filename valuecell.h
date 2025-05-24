#ifndef VALUE_CELL_H
#define VALUE_CELL_H

#include "cell.h"
#include <string>

class ValueCell : public Cell
{

public:
    ValueCell(const std::string &v);
    ~ValueCell() = default;
    std::string getValue() const override;
    void setValue(const std::string &v) override;

public:
    std::string value;
};

#endif // VALUE_CELL_H
