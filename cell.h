#include "stack.h"

// Struktura reprezentująca pojedynczą komórkę labiryntu
typedef struct _cell {
        SDL_Rect* rect;     // prostokąt do rysowania SDL
        int type;           // typ komórki (START, END, EXPLORED, WAY, BEST_WAY)
        int walls;          // maska bitowa ścian (które są aktywne)
        int cell_dis;       // wymiar komórki w pikselach
} Cell;

// Tworzy nową komórkę na pozycji (x, y) o wymiarze cell_dimens pikseli
Cell* Cell_Construct (int x, int y, int cell_dimens);

// Usuwa ścianę z komórki używając operacji bitowych
void Cell_DelWall(Cell* cell, int wall);

// Czyszczenie
void Cell_Free(Cell* cell);
