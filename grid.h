#ifndef GRID_H
#define GRID_H

#include "cell.h"
#include "valuecell.h"
#include "intvaluecell.h"
#include "stringvaluecell.h"
#include "doublevaluecell.h"

#include <memory>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

class Grid
{
public:
    Grid(int r, int c);
    // getters
    int getRows() const;
    int getCols() const;

    // functions that resizes,loads,saves the table if needed
    void resizeGrid(int newRows, int newCols);
    void saveGrid(const std::string &filename) const;
    void loadGrid(const std::string &filename);

    // function that set value to the certain cell
    void setCell(int row, int col, const std::string &value);
    // function that returns the value in the cell
    std::shared_ptr<Cell> getCell(int row, int col) const;
    // helper function that gets the value in the cell
    std::string getVal(int row, int col) const;
    // function that returns cell labels
    std::string getColumnName(int col) const;
    // function that determine the type of inputted cell
    int determineType(const std::string &value) const;

private:
    int rows;
    int cols;
    // the table using 2d smart pointers
    std::unique_ptr<std::unique_ptr<std::shared_ptr<Cell>[]>[]> grid;
};

#endif // GRID_H
