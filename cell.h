#ifndef CELL_H
#define CELL_H
#include <string>
class Cell
{
public:
    Cell() = default;
    virtual std::string getValue() const = 0;
    virtual void setValue(const std::string &v) = 0;
    virtual ~Cell() = default;
};

#endif // CELL_H
