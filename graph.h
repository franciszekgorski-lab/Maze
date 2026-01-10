#include "cell.h"

// Połączenie między wierzchołkami grafu (krawędź)
typedef struct _connection{
        int dest;           // indeks wierzchołka docelowego
        int weight;         // waga krawędzi (odległość)
        Stack stack;        // sekwencja ruchów potrzebna do przejścia
} Connection;

// Tworzy nowe połączenie do wierzchołka dest o wadze weight
Connection* Connection_Construct(int dest, int weight);

// Dodaje opis sekwencji ruchów do połączenia
void Connection_AddDescription(Connection* c, Stack s);

// Czyszczenie
void Connection_Free(Connection* c);

// Wierzchołek grafu (skrzyżowanie w labiryncie)
typedef struct _vertex{
        int count;              // liczba połączeń wychodzących
        int index;              // indeks wierzchołka w labiryncie (-1 jeśli nieużywany)
        int seen;               // flaga czy wierzchołek był odwiedzony (używane w DFS)
        int distance;           // najkrótsza odległość od startu (algorytm Dijkstry)
        Connection** connection;// tablica wskaźników na połączenia
} Vertex;

// Tworzy nowy wierzchołek z domyślnymi wartościami
Vertex* Vertex_Construct();

// Dodaje połączenie z tego wierzchołka do dest o wadze weight
void Vertex_AddConnection(Vertex* v, int dest, int weight);

// Czyszczenie
void Vertex_Free(Vertex* v);

// Graf reprezentujący strukturę labiryntu (tylko skrzyżowania i końce)
typedef struct _graph{
        int edges;          // liczba krawędzi (nieużywane)
        int vertices;       // liczba wierzchołków
        int start;          // indeks wierzchołka startowego
        int index;          // aktualny indeks (używane podczas operacji)
        int end;            // indeks wierzchołka końcowego
        Vertex** vertex;    // tablica wskaźników na wierzchołki
} Graph;

// Tworzy pusty graf
Graph* Graph_Construct();

// Dodaje nowy wierzchołek do grafu
void Graph_AddVertex(Graph* g);

// Inicjalizuje graf ustawiając start i koniec, zeruje odległość startu
void Graph_Init(Graph* g, int start, int end);

// Czyści graf - dodaje połączenia zwrotne i usuwa duplikaty (tworzy graf nieskierowany)
void Graph_Clear(Graph* g);

// Znajduje najkrótsze ścieżki używając algorytmu Dijkstry
// Po wywołaniu vertex[i]->distance zawiera najkrótszą odległość od startu
void Graph_Solve(Graph* g);

// Wyświetla treść grafu
void Graph_Print(Graph* g);

// Czyszczenie
void Graph_Free(Graph* g);
