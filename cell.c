#include "cell.h"

//construct
//returns a pointer to a Cell
//      rect is a pointer to SDL_Rect*, using pointer to be sure we are not using copies
//      then further init considering the parameters
Cell* Cell_Construct (int x, int y, int cell_dimens) {
        Cell* temp = malloc(sizeof(Cell));
        temp->rect = malloc(sizeof(SDL_Rect));
        *(temp->rect) = (SDL_Rect){x * cell_dimens, y * cell_dimens, cell_dimens, cell_dimens}; // cell_dimens, width and heigth of the cell in pixels
        temp->type = 0x0;                                               // none type, which means its nor START nor END and not EXPLORED which means its UNEXPLORED
        temp->walls = WALL_UP | WALL_RIGHT | WALL_DOWN | WALL_LEFT;     // All walls up at the beginning
        temp->cell_dis = cell_dimens;

        return temp;
}

// using bit operators to erase walls
void Cell_DelWall(Cell* cell, int wall) {
        cell->walls &= ~wall;
}


