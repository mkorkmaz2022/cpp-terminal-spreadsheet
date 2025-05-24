#include "formulacell.h"
#include "AnsiTerminal.h"

#include "grid.h"
#include <iostream>
#include <cmath> //for stddev operations sqrt function needed
using namespace std;

FormulaCell::FormulaCell(const string &formula) : formula(formula) {}

void FormulaCell::setValue(const string &newFormula)
{
    formula = newFormula;
}

std::string FormulaCell::getValue() const
{
    return formula;
}

int FormulaCell::getRowIndex(const string &cell) const
{
    string rowStr = cell.substr(1);
    return stoi(rowStr) - 1;
}

int FormulaCell::getColIndex(const string &cell) const
{
    char col = toupper(cell[0]);
    return col - 'A';
}

double FormulaCell::sum(Grid &grid, int row, int row2, int col)
{
    double result = 0;
    string cellData;
    double cellValue;

    while (row <= row2)
    {
        cellData = grid.getVal(row, col);
        if (!cellData.empty())
        {
            setValue(cellData);
            cellValue = runFormula(grid); // Double'a dönüştür
        }
        else
        {
            cellValue = 0.0; // Hücre boşsa varsayılan 0.0
        }
        result += cellValue;
        ++row;
    }
    return result;
}

double FormulaCell::aver(Grid &grid, int row, int row2, int col)
{
    double result = 0;
    string cellData;
    double cellValue;

    int count = (row2 - row + 1);

    while (row <= row2)
    {
        cellData = grid.getVal(row, col);
        if (!cellData.empty())
        {
            setValue(cellData);
            cellValue = runFormula(grid);
        }
        else
        {
            cellValue = 0.0;
        }
        result += cellValue;
        ++row;
    }
    return result / count;
}

double FormulaCell::min(Grid &grid, int row, int row2, int col)
{
    double result;
    string cellData;
    double cellValue;

    cellData = grid.getVal(row, col);
    setValue(cellData);
    cellValue = runFormula(grid);

    if (!cellData.empty())
    {
        result = stod(cellData);
    }
    else
    {
        return 0.0;
    }
    ++row;

    while (row <= row2)
    {
        cellData = grid.getVal(row, col);
        if (!cellData.empty())
        {
            setValue(cellData);
            cellValue = runFormula(grid);
            if (cellValue < result)
                result = cellValue;
        }
        ++row;
    }
    return result;
}

double FormulaCell::max(Grid &grid, int row, int row2, int col)
{
    double result = 0;
    string cellData;
    double cellValue;
    double max = 0.0;

    cellData = grid.getVal(row, col);
    if (!cellData.empty())
    {
        setValue(cellData);
        result = runFormula(grid); // Double'a dönüştür
    }
    else
    {
        return 0.0;
    }
    ++row;

    while (row <= row2)
    {
        cellData = grid.getVal(row, col);
        if (!cellData.empty())
        {
            setValue(cellData);
            cellValue = runFormula(grid); // Double'a dönüştür
            if (cellValue >= max)
            {
                max = cellValue;
            }
        }
        ++row;
    }
    return max;
}

double FormulaCell::stddev(Grid &grid, int row, int row2, int col)
{
    int count = 0;
    double sum = 0.0;
    double sumOfSqrt = 0.0;
    std::string cell;
    double cellValue = 0.0;

    for (int r = row; r <= row2; ++r)
    {
        cell = grid.getVal(r, col);
        if (!cell.empty())
        {
            setValue(cell);
            cellValue = runFormula(grid); // Double'a dönüştür
            sum += cellValue;
            sumOfSqrt += cellValue * cellValue;
        }
        else
        {
            cellValue = 0.0; // Hücre boşsa varsayılan 0.0
        }
        ++count;
    }

    if (count == 0)
    {
        return 0.0;
    }

    double mean = sum / count;
    double vary = (sumOfSqrt / count) - (mean * mean);
    return std::sqrt(vary);
}

double FormulaCell::applyFunction(Grid &grid)
{
    string fname;    // String to catch function name
    string initCell; // String to catch first cell label
    string lastCell; // String to catch last cell label
    int i = 0;
    // gets the function name like sum,aver,min,max or stddev
    while (i < formula.size() && formula[i] != '(')
    {
        fname += formula[i++];
    }
    // if input format does not match with standart format like sum(A1..A4)
    if (i >= formula.size() || formula[i] != '(')
    {
        return 0.0;
    }
    ++i; // Pass '(' character

    while (i < formula.size() && formula[i] != ')')
    {
        if (formula[i] == '.') // ".." controls
        {
            i += 2; // Pass ".."
            lastCell += formula[i++];
            lastCell += formula[i++];
        }
        else
        {
            initCell += formula[i++];
            initCell += formula[i++];
        }
    }
    // if input format does not match with standart format like sum(A1..A4)
    if (i >= formula.size() || formula[i] != ')')
    {
        return 0.0;
    }

    int row = getRowIndex(initCell);
    int row2 = getRowIndex(lastCell);
    int col = getColIndex(initCell); // they have same column

    // determine the function and make the operation according to the input function
    if (fname == "SUM" || fname == "sum")
    {
        return sum(grid, row, row2, col);
    }
    else if (fname == "MIN" || fname == "min")
    {
        return min(grid, row, row2, col);
    }
    else if (fname == "MAX" || fname == "max")
    {
        return max(grid, row, row2, col);
    }
    else if (fname == "AVER" || fname == "aver")
    {
        return aver(grid, row, row2, col);
    }
    else if (fname == "STDDEV" || fname == "stddev")
    {
        return stddev(grid, row, row2, col);
    }
    else
    {
        return 0.0;
    }
}

double FormulaCell::runFormula(Grid &grid)
{
    double result = 0.0;
    std::string cell = "";
    char operand = '+'; // firstly initialize it with + operator
    double cellValue = 0.0;

    for (int i = 0; i < formula.size(); i++)
    {
        if (std::isalnum(formula[i])) // pass the +,=,@,-,/ characters only gets the labels
        {
            cell += formula[i];
        }
        else if (formula[i] == '+' || formula[i] == '-' || formula[i] == '*' || formula[i] == '/')
        {
            if (!cell.empty())
            {
                cellValue = parseFormula(cell, grid); // gets the value in the cell
                switch (operand)
                {
                case '+':
                    result += cellValue;
                    break;
                case '-':
                    result -= cellValue;
                    break;
                case '*':
                    result *= cellValue;
                    break;
                case '/':
                    if (cellValue != 0)
                        result /= cellValue;
                    else
                        std::cout << "Error: Division by zero!" << std::endl;
                    break;
                default:
                    return 0.0;
                }
                cell = "";
            }
            operand = formula[i]; // Yeni operand belirleniyor
        }
    }

    // Son hücre/değer işlemi
    if (!cell.empty())
    {

        cellValue = parseFormula(cell, grid);
        switch (operand)
        {
        case '+':
            result += cellValue;
            break;
        case '-':
            result -= cellValue;
            break;
        case '*':
            result *= cellValue;
            break;
        case '/':
            if (cellValue != 0)
                result /= cellValue;
            else
                std::cout << "Error: Division by zero!" << std::endl;
            break;
        }
    }

    return result;
}

double FormulaCell::parseFormula(const std::string &cell, Grid &grid)
{
    FormulaCell f("");
    AnsiTerminal t;
    std::string cellval;
    try
    {
        // if it is a value double or integer;
        if (std::isdigit(cell[0]) || (cell[0] == '-' && cell.size() > 1))
        {
            return std::stod(cell);
        }
        else // if it is a reference to a cell
        {
            int row = getRowIndex(cell);
            int col = getColIndex(cell);

            if (grid.getCell(row, col))
            {
                cellval = grid.getVal(row, col);
                f.setValue(cellval);
                return f.runFormula(grid);
            }
            else
            {
                return 0.0;
            }
        }
    }
    catch (std::invalid_argument &ia)
    {
        t.printInvertedAt(grid.getRows() + 8, 0, "Error: Formula does not match with standart formula!");
    }
    catch (std::out_of_range &oor)
    {
        t.printInvertedAt(grid.getRows() + 8, 0, "Error: Formula does not match with standart formula!");
    }
    return 0.0;
}
