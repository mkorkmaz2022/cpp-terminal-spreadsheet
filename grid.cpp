#include "grid.h"
using namespace std;

// constructor
Grid::Grid(int r, int c)
    : rows(r), cols(c),
      grid(make_unique<unique_ptr<shared_ptr<Cell>[]>[]>(r))
{
    for (int i = 0; i < r; ++i)
    {
        grid[i] = make_unique<shared_ptr<Cell>[]>(c);
    }
}

// getters of row and column
int Grid::getRows() const { return rows; }
int Grid::getCols() const { return cols; }

// function that resizes the table and handles the allocation
void Grid::resizeGrid(int newRows, int newCols)
{
    auto newTable = std::make_unique<std::unique_ptr<std::shared_ptr<Cell>[]>[]>(newRows);
    for (int i = 0; i < newRows; ++i)
    {
        newTable[i] = std::make_unique<std::shared_ptr<Cell>[]>(newCols);
        for (int j = 0; j < newCols; ++j)
        {
            if (i < rows && j < cols)
            {
                // via std::move function moves the pointers
                newTable[i][j] = move(grid[i][j]);
            }
        }
    }
    // reaaranges the stuff
    rows = newRows;
    cols = newCols;
    grid = move(newTable);
}

// function that saves the table into a new_visicalc.csv file
void Grid::saveGrid(const std::string &filename) const
{
    std::ofstream outFile(filename);
    if (!outFile.is_open())
    {
        throw std::ios::failure("Failed to open file for saving.");
    }

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < cols; ++j)
        {
            if (grid[i][j])
            {
                outFile << grid[i][j]->getValue();
            }
            if (j < cols - 1)
            {
                outFile << ",";
            }
        }
        outFile << "\n";
    }
    outFile.close();
}

// helper function that loads the table from  new_visicalc.csv file
void Grid::loadGrid(const std::string &filename)
{
    std::ifstream inFile(filename);
    if (!inFile.is_open())
    {
        throw std::ios::failure("Failed to open file for loading.");
    }

    std::string line;
    int row = 0;
    while (std::getline(inFile, line) && row < rows)
    {
        std::istringstream ss(line);
        std::string cellValue = "";
        int col = 0;
        while (std::getline(ss, cellValue, ',') && col < cols)
        {
            setCell(row, col, cellValue);
            ++col;
        }
        ++row;
    }
    inFile.close();
}

// function that saves the input into the table
void Grid::setCell(int row, int col, const std::string &value)
{
    switch (determineType(value))
    {
    case 1:
        grid[row][col] = make_shared<IntValueCell>(stoi(value));
        break;
    case 2:
        grid[row][col] = make_shared<DoubleValueCell>(stod(value));
        break;
    case 3:
        grid[row][col] = make_shared<StringValueCell>(value);
        break;
    }
}

// function that gets the pointer of certain cell
shared_ptr<Cell> Grid::getCell(int row, int col) const
{
    if (row >= rows || col >= cols || row < 0 || col < 0)
    {
        throw out_of_range("Cell position out of range");
    }
    return grid[row][col];
}
// function that gets the value from  the table
string Grid::getVal(int row, int col) const
{
    if (row >= rows || col >= cols || row < 0 || col < 0)
    {
        throw out_of_range("Cell position out of range");
    }
    return grid[row][col]->getValue();
}

// function that returns column label
std::string Grid::getColumnName(int col) const
{
    string name;
    while (col >= 0)
    {
        name = char('A' + (col % 26)) + name;
        col = col / 26 - 1;
    }
    return name;
}

// function that determines type of the input according to the user's input
int Grid::determineType(const std::string &value) const
{
    if (value.empty())
        return 3; // if it is an empty value the make it string

    int floatFlag = 0;
    for (int i = 0; i < value.length(); ++i)
    {
        char c = value[i];

        if (!std::isdigit(c))
        {
            if (c == '.' && floatFlag == 0)
            {
                floatFlag = 1; // Mark that a decimal point was found
            }
            else if (c == '-' && i == 0)
            {
                // if there is negative sign, at the start it can be float or integer
            }
            else
            {
                return 3; // Non-numeric characters, it is a string
            }
        }
    }

    if (floatFlag == 1)
        return 2; // Double
    else
        return 1; // Integer
}
