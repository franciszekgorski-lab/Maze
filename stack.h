#include "utils.h"

// Stos używany do zapisywania kroków i cofania się podczas generowania labiryntu
typedef struct _stack {
        int length;         // liczba elementów na stosie
        DIRS* movement;     // tablica kierunków ruchu
} Stack;

// Tworzy pusty stos
Stack* Stack_Construct();

// Odwraca kierunek (góra->dół, lewo->prawo itd.)
void Stack_InvertDir(DIRS* direction);

// Konwertuje kierunek na odpowiednią ścianę (DIR_UP -> WALL_UP)
int Stack_ConvertDir(DIRS direction);

// Dodaje kierunek na szczyt stosu
void Stack_Push(Stack* stack, DIRS direction);

// Zdejmuje i zwraca ostatni element ze stosu
DIRS Stack_Pop(Stack* stack);

// Wypisuje zawartość stosu do konsoli
void Stack_Print(Stack* stack);

// Czyszczenie
void Stack_Free(Stack* stack);
