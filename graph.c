#include "graph.h"

//connection
Connection* Connection_Construct(int dest, int weight) {
        Connection* temp = malloc(sizeof(Connection));
        temp->dest = dest;
        temp->weight = weight;

        return temp;
}

void Connection_AddDescription(Connection* c, Stack s) {
        c->stack = s;
}

void Connection_Print(Connection* c) {
        printf(" - - - CONNECTION - - -\n");
        printf("DESTINATION=%d\n", c->dest);
        printf("WEIGHT=%d\n", c->weight);
}

void Connection_Free(Connection* c) {
        if (c == NULL) return;
        if (c->stack.movement != NULL) free(c->stack.movement);
        free(c);
}

//vertex
Vertex* Vertex_Construct() {
        Vertex* temp = malloc(sizeof(Vertex));
        temp->count = 0;
        temp->seen = 0;
        temp->index = -1;
        temp->distance = INT32_MAX;
        temp->connection = NULL;
        return temp;
}

void Vertex_AddConnection(Vertex* v, int dest, int weight) {
        if ( v == NULL ) return;
        v->count++;
        v->connection = (Connection**)realloc(v->connection, v->count * sizeof(Connection*));
        Connection* new_c = Connection_Construct(dest, weight);
        new_c->stack.length = 0;
        new_c->stack.movement = NULL;
        (*(v->connection + (v->count - 1))) = new_c;
}

void Vertex_DelConnection(Vertex* v, int index) {
        if (!v || index < 0 || index >= v->count) return;

        free(v->connection[index]);

        v->connection[index] = v->connection[v->count - 1];

        v->count--;

        if (v->count == 0) {
                free(v->connection);
                v->connection = NULL;
        } else {
                v->connection = realloc(v->connection, v->count * sizeof(Connection*));
        }
}

void Vertex_Print(Vertex* v) {
        printf(" - - - - - VERTEX - - - - -\n");
        printf("COUNT=%d\n", v->count);
        printf("INDEX=%d\n", v->index);
        printf("DISTANCE=%d\n", v->distance);

        for (int i = 0; i < v->count; i++) {
                printf("%d. ", i);
                Connection_Print(v->connection[i]);
        }
}

void Vertex_Free(Vertex* v) {
        if (v == NULL) return;
        for (int i = 0; i < v->count; i++) {
                if (v->connection[i] != NULL) Connection_Free(v->connection[i]);
        }

        if (v->connection != NULL) free(v->connection);
        free(v);
}

//graph
Graph* Graph_Construct() {
        Graph* temp = malloc(sizeof(Graph));
        temp->vertices = temp->edges = 0;
        temp->vertex = NULL;
        return temp;
}

void Graph_AddVertex(Graph* g) {
        if (g == NULL) return;
        g->vertices++;
        g->vertex = (Vertex**)realloc(g->vertex, g->vertices * sizeof(Vertex*));
        *(g->vertex + (g->vertices - 1)) = Vertex_Construct();
        (*(g->vertex + (g->vertices - 1)))->index = (g->vertices - 1);
}

void Graph_Init(Graph* g, int start, int end) {
        if (g == NULL) return;
        g->index = g->start = start;
        g->end = end;

        g->vertex[g->index]->distance = 0;
}

void Graph_DelDupliEdges(Graph* g) {
        for (int i = 0; i < g->vertices; i++) {
                Vertex* v = g->vertex[i];

                for (int j = 0; j < v->count; j++) {
                        Connection* c1 = v->connection[j];

                        for (int k = j + 1; k < v->count; ) {
                                Connection* c2 = v->connection[k];

                                if (c1->dest == c2->dest &&
                                        c1->weight == c2->weight) {

                                        Vertex_DelConnection(v, k);
                                } else {
                                        k++;
                                }
                        }
                }
        }
}

void Graph_Clear(Graph* g) {
        for (int i = 0; i < g->vertices; i++) {
                Vertex* v = g->vertex[i];

                for (int j = v->count - 1; j >= 0; j--) {
                        Connection* c = v->connection[j];

                        if (c->dest == v->index) {
                                Vertex_DelConnection(v, j);
                        } else {
                                Vertex_AddConnection(g->vertex[c->dest], v->index, c->weight);

                                Connection* new_conn = g->vertex[c->dest]->connection[g->vertex[c->dest]->count - 1];

                                if (c->stack.length > 0) {
                                        new_conn->stack.length = c->stack.length;
                                        new_conn->stack.movement = malloc(c->stack.length * sizeof(DIRS));
                                        for (int k = 0; k < c->stack.length; k++) {
                                                DIRS dir = c->stack.movement[c->stack.length - 1 - k];
                                                Stack_InvertDir(&dir);
                                                new_conn->stack.movement[k] = dir;
                                        }

                                }

                        }
                }
        }

        Graph_DelDupliEdges(g);
}

void Graph_Solve(Graph* g) {
        for (int i = 0; i < g->vertices; i++) {
                g->vertex[i]->distance = INT32_MAX;
        }
        g->vertex[g->start]->distance = 0;

        int* discovered = malloc(g->vertices * sizeof(int));
        
        for (int i = 0; i < g->vertices; i++)
                discovered[i] = 0;
        
        for (int i = 0; i < g->vertices; i++) {
                if (g->vertex[i]->index == -1) discovered[i] = 1;
        }

        while ( 1 ) {
                int min_dist = -1; // bylo 0
                        
                for (int i = 0; i < g->vertices; i++) {
                        if (discovered[i] == 1) continue;
                        else {
                                min_dist = i;
                                break;
                        }
                }

                if (min_dist == -1) break;

                for (int i = 0; i < g->vertices; i++) {
                        if (discovered[i] == 1) continue;
                        if (g->vertex[min_dist]->distance > g->vertex[i]->distance) {
                                min_dist = i;
                        }
                }

                if (g->vertex[min_dist]->distance == INT32_MAX) {
                        break;
                }

                for (int i = 0; i < g->vertex[min_dist]->count; i++) {
                        Connection* c = g->vertex[min_dist]->connection[i];

                        int newDist = g->vertex[min_dist]->distance + c->weight;

                        if (newDist < g->vertex[c->dest]->distance) {
                                g->vertex[c->dest]->distance = newDist;
                        }
                }

                discovered[min_dist] = 1;
        }

        free(discovered);
}

void Graph_Print(Graph* g) {
        printf("START=%d\n", g->start);
        printf("END=%d\n", g->end);
        printf("EDGES=%d\n", g->edges);
        printf("VERTICES=%d\n", g->vertices);
        
        for (int i = 0; i < g->vertices; i++) {
                if (g->vertex[i]->index == -1) continue;
                printf("%d. ", i);
                Vertex_Print(g->vertex[i]);
        }       
}

void Graph_Free(Graph* g) {
        if ( g == NULL ) return;
        for (int i = 0; i < g->vertices; i++) {
                if (g->vertex[i] != NULL) Vertex_Free(g->vertex[i]);
        }

        if (g->vertex != NULL) free(g->vertex);
        free(g);
}
