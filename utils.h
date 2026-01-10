#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <SDL2/SDL.h>

#define BASE_WIDTH 160
#define BASE_HEIGTH 120

//WALL MASK
#define WALL_UP         0x1 // 0b00000001 
#define WALL_RIGHT      0x2 // 0b00000010
#define WALL_DOWN       0x4 // 0b00000100
#define WALL_LEFT       0x8 // 0b00001000
                         
//CELL TYPES MASK
#define START           0x1 // 0b00000001 
#define END             0x2 // 0b00000010
#define EXPLORED        0x4 // 0b00000100
#define WAY             0x8 // 0b00001000 
#define BEST_WAY        0x10// 0b00010000 

// Enum kierunków ruchu w labiryncie
// DIR_FAIL używany gdy coś pójdzie nie tak
typedef enum _dirs {
        DIR_UP = 0, DIR_RIGHT, DIR_DOWN, DIR_LEFT, DIR_FAIL,
} DIRS;

// Prosta dynamiczna tablica intów
typedef struct ivector{
        int length;     // długość tablicy
        int* ptr;       // wskaźnik na dane
} iVector;

// Tworzy pusty wektor
iVector* iVector_Construct();

// Dodaje wartość na końcu wektora
void iVector_Append(iVector* iv, int v);

// Zmienia rozmiar wektora (może skracać lub wydłużać)
void iVector_Resize(iVector* iv, int l);

// Wypisuje zawartość wektora do konsoli
void iVector_Print(iVector* iv);

// Zwraca wskaźnik na element o danym indeksie
int* iVector_Access(iVector* iv, int index);

// Czyszczenie
void iVector_Free(iVector* iv);
