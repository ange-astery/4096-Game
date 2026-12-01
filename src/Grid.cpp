#include "Grid.hpp"
#include <vector>
#include "Enum.hpp"
#include "Tile.hpp"
#include <iostream>
#include <utility>
#include <random>

#include "../include/Tile.hpp"

Grid::Grid(int size) : size_(size), tiles_(size, std::vector<Tile> (size, Tile{}))
{
    this->spawnTile();
    this->spawnTile();
//    std::vector<std::vector<Tile>> tiles_(size, std::vector<Tile> (size, Tile{}));
//    for (int i = 0; i < size; i++)
//    {
//        std::vector<Tile> tempTiles;
//        for (int j = 0; j < size; j++)
//        {
//            Tile tile;
//            tempTiles.push_back(tile);
//        }
//        tiles_.push_back(tempTiles);
//    }
}

void Grid::display() const
{
    for (const auto& row : tiles_)
    {
        for (const auto& tile : row)
        {
            std::cout << tile.getValue() << ' ';
        }
        std::cout << '\n';
    }
}

bool Grid::isSpaceAvailable() const
{
    for (auto row : tiles_)
    {
        for (auto tile : row)
        {
            if (tile.isEmpty())
            {
                return true;
            }
        }
    }
    return false;
}

bool Grid::spawnTile()
{
    // getting all the empty tiles
    std::vector<std::pair<int, int>> emptyTiles;
    for (int i = 0; i < size_; i++)
    {
        for (int j = 0; j < size_; j++)
        {
            if (tiles_[i][j].isEmpty())
            {
                emptyTiles.push_back(std::pair{i, j});
            }
        }
    }

    if (emptyTiles.empty())
    {
        std::cout << "unable to generate a tile" << std::endl;
        return false;
    }

    // init the number gen
    std::random_device rd; //random number engine source
    std::mt19937 gen(rd()); // mersenne_twister_engine seeder

    // choose one of the empty tiles
    std::uniform_int_distribution<size_t> cellDistrib(0, emptyTiles.size()-1);
    size_t randomIndex = cellDistrib(gen);
    int row = emptyTiles[randomIndex].first;
    int col = emptyTiles[randomIndex].second;

    // choose a valeur 90 percent for 2 and 10 percent for 4
    std::uniform_int_distribution<int> valueDistrib(1, 10);
    int newValue = 2;
    if (valueDistrib(gen) == 10)
    {
        newValue = 4;
    }

    tiles_[row][col].setValue(newValue);
    return true;
}

bool Grid::canMove() const
{
    if (isSpaceAvailable())
    {
        return true;
    }
    else
    {
        for (int i = 0; i < size_; i++)
        {
            for (int j = 0; j < size_; j++)
            {
                if (i + 1 < size_ || j + 1 < size_)
                {
                    if (i + 1 < size_ && tiles_[i][j].getValue() == tiles_[i + 1][j].getValue())
                    {
                        return true;
                    }

                    if (j + 1 < size_ && tiles_[i][j].getValue() == tiles_[i][j + 1].getValue())
                    {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}