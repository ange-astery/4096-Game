#include <iostream>
#include "Enum.hpp"
#include "Tile.hpp"
#include "Grid.hpp"

int main()
{
    Grid grid(4);




    for (int i = 0; i < 14; ++i)
    {
        grid.spawnTile();
    }
    grid.display();
    if (grid.canMove())
    {
        std::cout << "Yes can move" ;
    }
    else
    {
        std::cout << "No";
    }
    return 0;
}
