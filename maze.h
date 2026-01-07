#include "graph.h"

// Kolekcja wszystkich znalezionych ścieżek
typedef struct {
        Stack** paths;      // tablica wskaźników na stosy (każdy stos = jedna ścieżka)
        int count;          // liczba znalezionych ścieżek
} PathCollection;

// Tworzy pustą kolekcję ścieżek
PathCollection* PathCollection_Construct();

// Dodaje kopię ścieżki do kolekcji
void PathCollection_Add(PathCollection* pc, Stack* path);

// Zwalnia pamięć całej kolekcji i wszystkich ścieżek w niej
void PathCollection_Free(PathCollection* pc);

// Rekurencyjna funkcja DFS znajdująca WSZYSTKIE ścieżki od current do target
// Używa backtrackingu - oznacza wierzchołki jako seen, a potem cofa oznaczenie
void Graph_DFS_AllPaths(Graph* g, int current, int target, Stack* current_path, PathCollection* all_paths);

// Główna funkcja do szukania wszystkich ścieżek między start i end
// Zwraca kolekcję ze wszystkimi możliwymi ścieżkami
PathCollection* Graph_FindAllPaths(Graph* g, int start, int end);

// Struktura reprezentująca cały labirynt
typedef struct _maze {
        int w;              // szerokość w komórkach
        int h;              // wysokość w komórkach
        int size;           // całkowita liczba komórek (w * h)
        int index;          // aktualny indeks (gdzie jesteśmy podczas operacji)
        int start;          // indeks komórki startowej
        int end;            // indeks komórki końcowej
        Cell** cells;       // tablica wskaźników na wszystkie komórki
        Stack* stack;       // stos używany podczas generowania
} Maze;

// Tworzy nowy labirynt o wymiarach w×h, każda komórka ma cell_dimens pikseli
Maze* Maze_Construct (int w, int h, int cell_dimens);

// Ustawia typ komórki na pozycji (x, y) - np. START lub END
void Maze_CellSet(Maze* maze, int x, int y, int type);

// Znajduje i zwraca indeks komórki startowej
int Maze_FindStart(Maze* maze);

// Rysuje labirynt używając SDL2, dborder=1 tworzy grubsze ściany (2px)
void Maze_Render(Maze* maze, SDL_Renderer* renderer, int dborder);

// Tworzy przejście między komórkami - usuwa ściany i zapisuje ruch na stosie
void Maze_CreateEdge(Maze* maze, DIRS direction, Stack* stack);

// Przesuwa aktualny indeks w kierunku direction i oznacza komórki typem type
// Zwraca 1 jeśli ruch był możliwy, 0 jeśli uderzono w granicę
int Maze_Move(Maze* maze, DIRS direction, int convert);

// Sprawdza czy ruch w kierunku direction jest możliwy, modyfikuje index
// Nie wykonuje ruchu, tylko testuje. Zwraca 1=możliwy, 0=niemożliwy
int Maze_TryMove(Maze* maze, DIRS direction, int* index);

// Znajduje dostępne kierunki ruchu z aktualnej pozycji (nieodwiedzone)
// Zwraca stos z możliwymi kierunkami
Stack* Maze_FindWay(Maze* maze);

// Generuje labirynt algorytmem DFS z 4 punktów startowych równocześnie
// complexity określa ile punktów używać (2-4), do_render=1 rysuje na żywo
void Maze_GenMulti(Maze* maze, SDL_Renderer* renderer, int complexity, int do_render);

// Wykonuje sekwencję ruchów ze stosu s zaczynając od indeksu index
// Oznacza komórki przez które przechodzi jako type (WAY, BEST_WAY etc.)
void Maze_LoadSequence(Maze* m, Stack* s, int index, int type);

// Konwertuje labirynt na graf
// Usuwa komórki korytarzy (stopień 2), zostają tylko skrzyżowania i końce
// Tworzy krawędzie z wagami równymi liczbie kroków między skrzyżowaniami
Graph* Maze_ConvertToGraph(Maze* m);

// Rysuje najkrótszą ścieżkę (BEST_WAY) od końca do początku
// Używa wyników z Graph_Solve (odległości Dijkstry) do wyboru kierunku
void Maze_DrawBestWay(Maze* m, Graph* g);

// Rysuje wszystkie znalezione ścieżki po kolei na labiryncie
// Każda ścieżka jest rysowana i renderowana osobno
void Maze_DrawAllPaths(Maze* m, Graph* g, PathCollection* paths, SDL_Renderer* renderer);

