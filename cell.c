#include "cell.h"

Cell* Cell_Construct (int x, int y, int cell_dimens) {
        Cell* temp = malloc(sizeof(Cell));
        temp->rect = malloc(sizeof(SDL_Rect));
        *(temp->rect) = (SDL_Rect){x * cell_dimens, y * cell_dimens, cell_dimens, cell_dimens};
        temp->type = 0x0;                                 
        temp->walls = WALL_UP | WALL_RIGHT | WALL_DOWN | WALL_LEFT;  
        temp->cell_dis = cell_dimens;

        return temp;
}

void Cell_DelWall(Cell* cell, int wall) {
        cell->walls &= ~wall;
}

void Cell_Free(Cell* cell) {
        if (cell == NULL) return;
        if (cell->rect != NULL) free(cell->rect);
        free(cell);
}
