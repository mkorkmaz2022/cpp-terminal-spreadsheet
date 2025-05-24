#ifndef FORMULACELL_H
#define FORMULACELL_H

#include "grid.h"
#include <memory>
#include <string>

class FormulaCell : public Cell
{

public:
    FormulaCell(const std::string &formula);
    ~FormulaCell() = default;
    std::string getValue() const override;
    void setValue(const std::string &v) override;

    // functions that makes operations min,max,stddev,aver,sum
    double min(Grid &grid, int row, int row2, int col);
    double max(Grid &grid, int row, int row2, int col);
    double stddev(Grid &grid, int row, int row2, int col);
    double aver(Grid &grid, int row, int row2, int col);
    double sum(Grid &grid, int row, int row2, int col);

    // function that runs the formula and helper function called parseFormula
    double runFormula(Grid &grid);
    double parseFormula(const std::string &token, Grid &grid);
    // function that applies sum aver min max stddev formulas
    double applyFunction(Grid &grid);
    // functions that returns row and columns index according to the cell labels
    int getRowIndex(const std::string &cell) const;
    int getColIndex(const std::string &cell) const;

public:
    std::string formula;
};

#endif // FORMULACELL_H
