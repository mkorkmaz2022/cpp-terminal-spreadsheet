
// include all files
#include "AnsiTerminal.h"
#include "grid.h"
#include "cell.h"
#include "formulacell.h"
#include "valuecell.h"
#include "intvaluecell.h"
#include "stringvaluecell.h"
#include "doublevaluecell.h"

#include <iostream>
#include <string>

void printGrid(AnsiTerminal &terminal, Grid &grid, int rows, int cols)
{

    terminal.printAt(rows + 3, 0, "→ Press 'e' to enter value:");
    terminal.printAt(rows + 4, 0, "→ Press '=' to enter formula:");
    terminal.printAt(rows + 5, 0, "→ Press 'f' for supported functions:");
    terminal.printAt(rows + 6, 0, "→ Press '@' to save:");
    terminal.printAt(rows + 7, 0, "→ Press 'W' to load from file:");
    std::string value = "";
    FormulaCell f(value);

    for (int i = 0; i < cols; ++i)
    {
        terminal.printInvertedAt(2, i * 15 + 4, "|       " + grid.getColumnName(i) + "       |");
    }

    for (int j = 0; j < rows; ++j)
    {
        terminal.printInvertedAt(j + 3, 0, "|" + std::to_string(j + 1) + "|");
    }
    for (int i = 0; i < rows; ++i)
    {

        for (int j = 0; j < cols; ++j)
        {
            if (grid.getCell(i, j))
            {
                value = grid.getVal(i, j);

                if (value[0] == '=') // AUTOMATIC RECALCULATION
                {
                    f.setValue(value);
                    value = std::to_string(f.runFormula(grid));
                    terminal.printAt(i + 3, j * 15 + 5, value);
                }
                else if (value[0] == '@') // supported functions
                {
                    f.setValue(value.substr(1));
                    value = std::to_string(f.applyFunction(grid));
                    terminal.printAt(i + 3, j * 15 + 5, " " + value + " ");
                }
                else
                    terminal.printAt(i + 3, j * 15 + 5, " " + value + " ");
            }

            else
            {
                terminal.printInvertedAt(i + 3, j * 15 + 5, "");
            }
        }
    }
}

int main()
{
    int rows = 10;
    int cols = 10;
    AnsiTerminal terminal;
    Grid grid(rows, cols);

    terminal.clearScreen();
    printGrid(terminal, grid, rows, cols);

    std::string value;
    char key;
    int currentRow = 3, currentCol = 0;

    while (true)
    {
        terminal.printInvertedAt(currentRow, currentCol * 15 + 4, "|              |");
        key = terminal.getSpecialKey();

        switch (key)
        {
        case 'U':
            if (currentRow > 3)
            {
                --currentRow;
            }
            break;
        case 'D':
            if (currentRow >= rows - 1)
            {
                grid.resizeGrid(rows + 1, cols);
                ++rows;
            }
            currentRow++;
            break;
        case 'L':
            if (currentCol > 0)
            {
                --currentCol;
            }
            break;
        case 'R':
            if (currentCol >= cols - 1)
            {
                grid.resizeGrid(rows, cols + 1);
                ++cols;
            }
            ++currentCol;
            break;
        case 'e':
            terminal.printAt(rows + 3, 30, "Enter value: ");
            std::cin >> value;
            grid.setCell(currentRow - 3, currentCol, value);
            break;
        case '=':
            terminal.printInvertedAt(rows + 2, 0, "ENTER THE FORMULA:\n");
            std::cin >> value;
            grid.setCell(currentRow - 3, currentCol, "=" + value);
            break;
        case 'f':
            terminal.printAt(rows + 4, 0, "supported functions:SUM(A1..A10), AVER(A1..A10),STDDEV(A1..A10),MAX(A1..A10),MIN(A1..A10)");
            std::cin >> value;
            grid.setCell(currentRow - 3, currentCol, "@" + value);

            break;
        case '@':
            grid.saveGrid("new_viscalc.csv");
            break;
        case 'W':
            grid.loadGrid("new_viscalc.csv");
            break;
        case 'q':
            terminal.clearScreen();
            return 0;
        }

        terminal.clearScreen();
        printGrid(terminal, grid, rows, cols);

        if (currentRow > 2)
        {
            terminal.printInvertedAt(1, 0, grid.getColumnName(currentCol) + std::to_string(currentRow - 2)); // Current cell

            terminal.printInvertedAt(1, 10, "[" + std::to_string(currentRow - 2) + "][" + std::to_string(currentCol) + "]");

            if (grid.getCell(currentRow - 3, currentCol))
            {
                terminal.printInvertedAt(1, 25, "Value: " + grid.getVal(currentRow - 3, currentCol));
            }
            else
            {
                terminal.printInvertedAt(1, 25, "Value:");
            }
        }
    }

    return 0;
}
