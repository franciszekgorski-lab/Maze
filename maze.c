#include "maze.h"

Maze* Maze_Construct (int w, int h, int cell_dimens) {
        Maze* temp = malloc(sizeof(Maze));
        temp->size = w * h;
        temp->w = w;
        temp->h = h;
        temp->index = 0;
        temp->cells = (Cell**)malloc(temp->size * sizeof(Cell*));
        temp->stack = Stack_Construct();

        for (int i = 0; i < temp->size; i++) {
                *(temp->cells + i) = Cell_Construct( i % w, i / w, cell_dimens);
        }

        return temp;
}

void Maze_CellSet(Maze* maze, int x, int y, int type) {
        for (int i = 0; i < maze->size; i++) {
                if ( i == ( x + (y * maze->w) ) ) {
                        maze->cells[i]->type |= type;
                        if ( type == START ) {
                                maze->start = i;
                        } else if ( type == END ) {
                                maze->end = i;
                        }
                        break;
                }
        }
}

int Maze_FindStart(Maze* maze) {
        for (int i = 0; i < maze->size; i++) {
                if ( (maze->cells[i]->type & START) == START) return i;                
        }

        return 1;
}

void Maze_Print(Maze* maze) {
        for (int i = 0; i < maze->size; i++) {
                Cell* c = maze->cells[i];
                printf("%d. %d\n", i, c->type);
        }
}

void Maze_Render(Maze* maze, SDL_Renderer* renderer, int dborder) { 
        int x = 0;
        int y = 0;
        int dim = 0;
        for (int i = 0; i < maze->size; i++) {
                Cell* c = maze->cells[i];
                x = c->rect->x;
                y = c->rect->y;
                dim = c->rect->w;

                if ( (c->type & START) == START )               SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
                else if ( (c->type & END) == END )              SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
                else if ( (c->type & BEST_WAY) == BEST_WAY )    SDL_SetRenderDrawColor(renderer, 70, 255, 50, 255);
                else if ( (c->type & WAY) == WAY )              SDL_SetRenderDrawColor(renderer, 90, 255, 160, 255);
                else if ( (c->type & EXPLORED) == EXPLORED )    SDL_SetRenderDrawColor(renderer, 40, 130, 255, 255);
                else    SDL_SetRenderDrawColor(renderer, 0, 255, 255, 255);

                SDL_RenderFillRect(renderer, c->rect);

                SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

                if (c->walls & WALL_DOWN) {
                        SDL_RenderDrawLine(renderer, x, y + dim, x + dim, y + dim); //Bottom line
                        if (dborder == 1) SDL_RenderDrawLine(renderer, x, y + dim - 1, x + dim, y + dim - 1); //Bottom line
                }
                if (c->walls & WALL_RIGHT) {
                        SDL_RenderDrawLine(renderer, x + dim, y, x + dim, y + dim); //Right line
                        if (dborder == 1) SDL_RenderDrawLine(renderer, x + dim - 1, y, x + dim - 1, y + dim); //Right line
                }
                if (c->walls & WALL_LEFT) {
                        SDL_RenderDrawLine(renderer, x, y, x, y + dim); //Left line
                        if (dborder == 1) SDL_RenderDrawLine(renderer, x + 1, y, x + 1, y + dim); //Left line
                }
                if (c->walls & WALL_UP) {
                        SDL_RenderDrawLine(renderer, x, y, x + dim, y); //Up line
                        if (dborder == 1) SDL_RenderDrawLine(renderer, x, y + 1, x + dim, y + 1); //Up line
                }
        }
}

void Maze_CreateEdge(Maze* maze, DIRS direction, Stack* stack) {
        int src = maze->index;
        int dst = src;

        switch (direction) {
        case DIR_UP:    dst = src - maze->w;    break;
        case DIR_RIGHT: dst = src + 1;          break;
        case DIR_DOWN:  dst = src + maze->w;    break;
        case DIR_LEFT:  dst = src - 1;          break;
        default: return;
        }

        Cell* c1 = maze->cells[src];
        Cell* c2 = maze->cells[dst];

        c1->type |= EXPLORED;
        c2->type |= EXPLORED;

        int wall = Stack_ConvertDir(direction);

        Cell_DelWall(c1, wall);
        Stack_InvertDir(&direction);

        wall = Stack_ConvertDir(direction);
        Cell_DelWall(c2, wall);

        Stack_Push(stack, direction);

        maze->index = dst;
}

int Maze_Move(Maze* maze, DIRS direction, int type) {

                maze->cells[maze->index]->type |= type;

        switch (direction) {
        case DIR_UP:
                if (maze->index < maze->w) return 0;
                maze->index -= maze->w;
                maze->cells[maze->index]->type |= type;
                return 1;
                break;

        case DIR_RIGHT:
                if ( (maze->index % maze->w) == maze->w - 1) return 0;
                maze->index++;
                maze->cells[maze->index]->type |= type;
                return 1;
                break;
                        
        case DIR_DOWN:
                if ( maze->index >= maze->size - maze->w ) return 0;
                maze->index += maze->w;
                maze->cells[maze->index]->type |= type;
                return 1;
                break;

        case DIR_LEFT:
                if ( (maze->index % maze->w) == 0 ) return 0;
                maze->index--;
                maze->cells[maze->index]->type |= type;
                return 1;
                break;

        default:
                break;
        }

        return 0;        
}

int Maze_TryMove(Maze* maze, DIRS direction, int* index) {
        int original_index = *index;

        switch (direction) {
        case DIR_UP:
                if(original_index < maze->w) return 0;
                *index -= maze->w;
                break;

        case DIR_RIGHT:
                if ( (original_index % maze->w) == (maze->w - 1) ) return 0;
                (*index)++;
                break;
                        
        case DIR_DOWN:
                if ( (original_index + maze->w) >= maze->size ) return 0;
                *index += maze->w;
                break;

        case DIR_LEFT:
                if ( (original_index % maze->w) == 0 ) return 0;
                (*index)--;
                break;

        default:
                return 0;
                break;
        }

        return 1;        
}

Stack* Maze_FindWay(Maze* maze) {
        int dest;
        int hit_border;
        Stack* available = Stack_Construct();

        for (DIRS direction = 0; direction < 4; direction++) {
                dest = maze->index;
                hit_border = Maze_TryMove(maze, direction, &dest);
                if (hit_border == 0) continue;

                if ( ((*(maze->cells + dest))->type & EXPLORED) == EXPLORED) continue;
                 
                Stack_Push(available, direction);        
        }

        return available;
}

void Maze_HelloNeighbour (Maze* maze, iVector* v1, iVector* v2) {
        int index_v1 = 0;
        int index_v2 = 0;
        DIRS direction = 0;

        for (index_v1 = 0; index_v1 < v1->length; index_v1++) {
                for (index_v2 = 0; index_v2 < v2->length; index_v2++) {
                        for (direction = 0; direction < 4; direction ++) {
                                int temp = *iVector_Access(v1, index_v1);
                                Maze_TryMove(maze, direction, &temp);
                                if (temp == *iVector_Access(v2, index_v2)) {
                                        maze->index = *iVector_Access(v1, index_v1);
                                        Maze_CreateEdge(maze, direction, maze->stack);
                                        return;
                                }
                        }
                }
        }
}

void Maze_Generate(Maze* maze, SDL_Renderer* renderer, int draw) {
        Stack* available = NULL;
        DIRS direction;

        maze->index = Maze_FindStart(maze);

        srand((unsigned)time(NULL));

        while ( 1 ) {
                available = Maze_FindWay(maze);

                while (available->length == 0) {
                        if (maze->stack->length == 0) {
                                if (available->movement) free(available->movement);
                                free(available);
                                return;
                        }

                        DIRS back = Stack_Pop(maze->stack);
                        Maze_Move(maze, back, 0);

                        if (available->movement) free(available->movement);
                        free(available);

                        available = Maze_FindWay(maze);
                }
                
                int way = rand() % available->length;
                direction = available->movement[way];

                if (available->movement) free(available->movement);
                free(available);

                Maze_CreateEdge(maze, direction, maze->stack);

                if (draw == 1) {
                        Maze_Render(maze, renderer, 1);
                        SDL_RenderPresent(renderer);
                }
        }
        
        maze->index = Maze_FindStart(maze);
        int t_index = maze->index;
        int start = t_index;

        for ( direction = DIR_UP; direction < 4; direction++) {
                if ( Maze_TryMove(maze, direction, &t_index) == 1 ) Maze_CreateEdge(maze, direction, maze->stack);
                t_index = start;
                maze->index = start;
        }

}

void Maze_GenMulti(Maze* maze, SDL_Renderer* renderer, int complexity, int do_render) {
        Stack* available = NULL;
        DIRS direction;

        iVector* index_map[4];
        for (int i = 0; i < 4; i++) index_map[i] = iVector_Construct();
        
        int index_list[4];
        index_list[0] = Maze_FindStart(maze);
        index_list[1] = maze->w - 1;
        index_list[2] = maze->size - maze->w;
        index_list[3] = maze->size - 1;

        Stack* stack_list[4];
        int empty = 0x0;
        int empty_list[4] = {0x1, 0x2, 0x4, 0x8};

        int end_condition = 0x1;

        for (int i = 0; i < complexity - 1; i++) {
                end_condition <<= 1;
                end_condition |= 0x1;
        }

        for (int i = 0; i < 4; i++) stack_list[i] = Stack_Construct();

        maze->index = Maze_FindStart(maze);

        srand((unsigned)time(NULL));

        for (int i = 0 ; empty != 0xF; i++) {
                maze->index = index_list[i % complexity];

                available = Maze_FindWay(maze);

                while (available->length == 0) {
                         if (stack_list[i % complexity]->length == 0) {
                                if (available->movement) free(available->movement);
                                free(available);
                                empty |= empty_list[i % complexity];
                                if (empty == end_condition) {
                                        switch (complexity) {
                                        case 4:
                                                Maze_HelloNeighbour(maze, index_map[0], index_map[3]);
                                                Maze_HelloNeighbour(maze, index_map[1], index_map[3]);
                                                Maze_HelloNeighbour(maze, index_map[2], index_map[3]);
                                        case 3:
                                                Maze_HelloNeighbour(maze, index_map[0], index_map[2]);
                                                Maze_HelloNeighbour(maze, index_map[1], index_map[2]);
                                        case 2:
                                                Maze_HelloNeighbour(maze, index_map[0], index_map[1]);

                                                for (int i = 0; i < (maze->size - maze->w); i++) {
                                                       Cell* c1 = maze->cells[i];
                                                       Cell* c2 = maze->cells[i + 1];
                                                       Cell* c3 = maze->cells[i + maze->w];
                                                       Cell* c4 = maze->cells[i + maze->w + 1];
                                                
                                                       if ( (c1->walls & WALL_DOWN) != WALL_DOWN && (c1->walls & WALL_RIGHT) != WALL_RIGHT 
                                                          &&(c2->walls & WALL_DOWN) != WALL_DOWN && (c2->walls & WALL_LEFT) != WALL_LEFT
                                                          &&(c3->walls & WALL_UP) != WALL_UP && (c3->walls & WALL_RIGHT) != WALL_RIGHT 
                                                          &&(c4->walls & WALL_UP) != WALL_UP && (c4->walls & WALL_LEFT) != WALL_LEFT) {
                                                                SDL_Delay(1000);
                                                                c1->walls |= WALL_DOWN;
                                                                c3->walls |= WALL_UP;
                                                       }
                                                }

                                                break;
                                        }
                                        
                                        if (do_render == 1) {
                                                Maze_Render(maze, renderer, 1);
                                                SDL_RenderPresent(renderer);
                                        }

                                        for (int x = 0; x < 4; x++) {
                                                iVector_Free(index_map[x]);
                                                Stack_Free(stack_list[x]);
                                        }

                                        return;
                                }
                                  
                         } 
                        
                        if ( (empty & empty_list[i % complexity]) != empty_list[i % complexity]) {
                                DIRS back = Stack_Pop(stack_list[i % complexity]);
                                Maze_Move(maze, back, EXPLORED);

                                if (available->movement) free(available->movement);
                                free(available);

                                available = Maze_FindWay(maze);
                        } else break;


                }
                
                if ( (empty & empty_list[i % complexity]) != empty_list[i % complexity])  {               
                int way = rand() % available->length;
                direction = available->movement[way];

                if (available->movement) free(available->movement);
                free(available);

                Maze_CreateEdge(maze, direction, stack_list[i % complexity]);

                if (do_render == 1) {
                        Maze_Render(maze, renderer, 1);
                        SDL_RenderPresent(renderer);
                }
                
                iVector_Append(index_map[i % complexity], maze->index);

                index_list[i % complexity] = maze->index;
                }
        }
       
}

int Maze_GetCellDeg(Maze* m, int index) {
        Cell* c = m->cells[index];
        int degree = 0;

        if ( !(c->walls & WALL_UP) )    degree++;
        if ( !(c->walls & WALL_RIGHT) ) degree++;
        if ( !(c->walls & WALL_DOWN) )  degree++;
        if ( !(c->walls & WALL_LEFT) )  degree++;

        return degree;
}

int Maze_GetNextCell(Maze* m, DIRS dir, int* index) {
        switch ( dir ) {
        case DIR_UP:
                if ( (m->cells[*index]->walls & WALL_UP) == WALL_UP) return 0;
                *index -= m->w; return 1;
        case DIR_RIGHT: 
                if ( (m->cells[*index]->walls & WALL_RIGHT) == WALL_RIGHT) return 0;
                *index += 1; return 1;
        case DIR_DOWN:  
                if ( (m->cells[*index]->walls & WALL_DOWN) == WALL_DOWN) return 0;
                *index += m->w; return 1;
        case DIR_LEFT:  
                if ( (m->cells[*index]->walls & WALL_LEFT) == WALL_LEFT) return 0;
                *index -= 1; return 1;
        default: break;
        }
        return 0;
}

Stack Graph_FindWayCell(Maze* m, Graph* g, int index) {
        DIRS dir = 0;
        Stack* stack = Stack_Construct();
        for ( ; dir < 4; dir++) {
                int temp_index = index;
                if (Maze_GetNextCell(m, dir, &temp_index) == 1) Stack_Push(stack, dir);
        }

        Stack result = *stack;
        free(stack);
        return result;
}

void Maze_LoadSequence(Maze* m, Stack* s, int index, int type) {
        m->index = index;

        for (int i = 0; i < s->length; i++) {
                Maze_Move(m, s->movement[i], type);
        }
}

Graph* Maze_ConvertToGraph(Maze* m) {
        Graph* g = Graph_Construct();

        for (int i = 0; i < m->size; i++) {
                Graph_AddVertex(g);
                
                switch ( Maze_GetCellDeg(m, i) ) {
                case 2:
                        g->vertex[i]->index = -1;
                        break;
                default:
                        g->vertex[i]->index = i;
                        break;
                }
        }

        g->start = m->start;
        g->end = m->end;

        g->vertex[g->start]->index = g->start;
        g->vertex[g->end]->index = g->end;
        
        int index = 0;

        for (int i = 0; i < m->size; i++) {
                if (g->vertex[i]->index == -1) continue;

                Stack stack = Graph_FindWayCell(m, g, i);
               
                for (int j = 0; j < stack.length; j++) {
                        int steps = 0;
                        DIRS dir = 0;
                        DIRS LastDir = stack.movement[j];
                        Stack_InvertDir(&LastDir);
                        index = i;
                
                        Stack* desc = Stack_Construct();

                        Maze_GetNextCell(m, stack.movement[j], &index);
                        Stack_Push(desc, stack.movement[j]);

                        steps++;

                        while ( Maze_GetCellDeg(m, index) == 2) {
                                int start = index;
                                for (dir = 0; dir < 4; dir++) {
                                        if (dir == LastDir) continue;

                                        index = start;
                                        int moved = Maze_GetNextCell(m, dir, &index);

                                        if (moved == 0) continue;
                                        else {
                                                LastDir = dir;
                                                Stack_InvertDir(&LastDir);
                                                Stack_Push(desc, dir);
                                                break;
                                        }
                                }

                                steps++;
                        }
                
                        Vertex_AddConnection(g->vertex[i], index, steps);
                        Connection_AddDescription(g->vertex[i]->connection[g->vertex[i]->count - 1], *desc);
                        free(desc);
                }

        }
        
        Graph_Clear(g);

        return g;
}

void Maze_DrawBestWayX(Maze* m, Graph* g) {
        m->index = m->end;
        int previous = -1;

        while ( m->index != m->start ) {
                printf("%d\n", m->index);
                if (g->vertex[m->index]->count == 0) return;

                int min_d = 0;
                for (int i = 0; i < g->vertex[m->index]->count; i++) {
                        Connection* c = g->vertex[m->index]->connection[i];

                        if (c->dest == previous) continue;
                        if ( (g->vertex[g->vertex[m->index]->connection[min_d]->dest]->distance > g->vertex[c->dest]->distance)
                         && (c->weight < g->vertex[m->index]->connection[min_d]->weight) ) min_d = i; 
                }

                previous = m->index;
                Maze_LoadSequence(m, &(g->vertex[m->index]->connection[min_d]->stack), m->index, BEST_WAY);
        }
}

void Maze_DrawBestWay(Maze* m, Graph* g) {
        if (g->vertex[m->end]->distance == INT32_MAX) {
                printf("Brak ścieżki!\n");
                return;
        }
        
        int current_vertex = m->end;
        m->index = m->end;
        
        while (current_vertex != m->start) {
                if (g->vertex[current_vertex]->count == 0) return;
                
                int best_idx = -1;
                
                for (int i = 0; i < g->vertex[current_vertex]->count; i++) {
                        Connection* c = g->vertex[current_vertex]->connection[i];
                        
                        // Sprawdź czy ta krawędź jest na najkrótszej ścieżce:
                        // distance[current] == distance[neighbor] + weight
                        if (g->vertex[current_vertex]->distance == 
                            g->vertex[c->dest]->distance + c->weight) {
                                best_idx = i;
                                break;
                        }
                }
                
                if (best_idx == -1) return;
                
                Connection* best = g->vertex[current_vertex]->connection[best_idx];
                
                // Narysuj ścieżkę
                Maze_LoadSequence(m, &(best->stack), m->index, BEST_WAY);
                
                current_vertex = best->dest;
        }
}

PathCollection* PathCollection_Construct() {
        PathCollection* pc = malloc(sizeof(PathCollection));
        pc->paths = NULL;
        pc->count = 0;
        return pc;
}

void PathCollection_Add(PathCollection* pc, Stack* path) {
        pc->count++;
        pc->paths = realloc(pc->paths, pc->count * sizeof(Stack*));
        
        Stack* path_copy = Stack_Construct();
        for (int i = 0; i < path->length; i++) {
                Stack_Push(path_copy, path->movement[i]);
        }
        
        pc->paths[pc->count - 1] = path_copy;
}

void PathCollection_Free(PathCollection* pc) {
        if (pc == NULL) return;
        
        for (int i = 0; i < pc->count; i++) {
                if (pc->paths[i]->movement) free(pc->paths[i]->movement);
                free(pc->paths[i]);
        }
        
        if (pc->paths) free(pc->paths);
        free(pc);
}

void Graph_DFS_AllPaths(Graph* g, int current, int target, Stack* current_path, PathCollection* all_paths) {
        if (g == NULL || current < 0 || current >= g->vertices) return;
        
        Vertex* v = g->vertex[current];
        
        if (v->seen == 1) return;
        
        v->seen = 1;
        
        if (current == target) {
                PathCollection_Add(all_paths, current_path);
                v->seen = 0; 
                return;
        }
        
        for (int i = 0; i < v->count; i++) {
                Connection* c = v->connection[i];
                
                if (g->vertex[c->dest]->seen == 0) {
                        for (int j = 0; j < c->stack.length; j++) {
                                Stack_Push(current_path, c->stack.movement[j]);
                        }
                        
                        Graph_DFS_AllPaths(g, c->dest, target, current_path, all_paths);
                        
                        for (int j = 0; j < c->stack.length; j++) {
                                Stack_Pop(current_path);
                        }
                }
        }
        
        v->seen = 0;
}

PathCollection* Graph_FindAllPaths(Graph* g, int start, int end) {
        if (g == NULL) return NULL;
        
        for (int i = 0; i < g->vertices; i++) {
                g->vertex[i]->seen = 0;
        }
        
        PathCollection* all_paths = PathCollection_Construct();
        Stack* current_path = Stack_Construct();
        
        Graph_DFS_AllPaths(g, start, end, current_path, all_paths);
        
        if (current_path->movement) free(current_path->movement);
        free(current_path);
        
        return all_paths;
}

void Maze_DrawAllPaths(Maze* m, Graph* g, PathCollection* paths, SDL_Renderer* renderer) {
        
        for (int i = 0; i < paths->count; i++) {
                Maze_LoadSequence(m, paths->paths[i], m->start, WAY);
                
                Maze_Render(m, renderer, 1);
                SDL_RenderPresent(renderer);
                
        }
}

void Maze_DrawAllPathsOverlap(Maze* m, Graph* g, PathCollection* paths) {
        for (int i = 0; i < paths->count; i++) {
                Maze_LoadSequence(m, paths->paths[i], m->start, WAY);
        }
}

void Maze_Free(Maze* m) {
        if (m == NULL) return;
        Stack_Free(m->stack);

        for (int i = 0; i < m->size; i++) {
                Cell_Free(m->cells[i]);
        }

        if (m->cells != NULL) free(m->cells);
        free(m);
}
