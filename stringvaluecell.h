#ifndef STRING_VALUECELL_H
#define STRING_VALUECELL_H

#include "valuecell.h"
#include <string>

class StringValueCell : public ValueCell
{
public:
    StringValueCell(const std::string &value);
    ~StringValueCell() = default;
    std::string getStringValue() const;
};

#endif // STRING_VALUECELL_H
