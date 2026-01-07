#include "maze.h"

int main(int argc, char* argv[]) {
// ------------------ MAZE ------------------
//Maze
        int width       = 0;
        int heigth      = 0;
        int cell_size   = 0;
        int start_x     = 0;
        int start_y     = 0;
        int end_x       = 0;
        int end_y       = 0;

        if (argc == 4) {
                width       = atoi(argv[1]);
                heigth      = atoi(argv[2]);
                cell_size   = atoi(argv[3]);
                end_x = width - 1;
                end_y = heigth - 1;
        }
        else if (argc == 8) {
                start_x     = atoi(argv[4]);
                start_y     = atoi(argv[5]);
                end_x       = atoi(argv[6]);
                end_y       = atoi(argv[7]);
        } else return 1;

        Maze* maze = Maze_Construct(width, heigth, cell_size);
        Maze_CellSet(maze, start_x, start_y, START);
        Maze_CellSet(maze, end_x, end_y, END);

// ------------------ SDL_INIT  ------------------
        SDL_Init(SDL_INIT_VIDEO);


// ------------------ SDL_START ------------------
//Setup
        SDL_Window *win = SDL_CreateWindow("Maze.343326", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width * cell_size, heigth * cell_size, SDL_WINDOW_RESIZABLE);
        SDL_Renderer *renderer = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED);
        SDL_Event event;
        int program_on = 1;

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderClear(renderer);

// ------------------ RENDERING ------------------
        Maze_GenMulti(maze, renderer, 4, 0);

        Maze_Render(maze, renderer, 1);
        SDL_RenderPresent(renderer);

        Graph* graph = Maze_ConvertToGraph(maze);
        Graph_Init(graph, 0, maze->size - 1); 
        Graph_Solve(graph);

        PathCollection* all_paths = Graph_FindAllPaths(graph, graph->start, graph->end);

        Maze_DrawAllPaths(maze, graph, all_paths, renderer);
        
        PathCollection_Free(all_paths);

        Maze_DrawBestWay(maze, graph);

        Graph_Print(graph);

        while ( program_on ) {
                while( SDL_PollEvent(&event) ) {
                        switch (event.type) {
                        case SDL_QUIT:
                                program_on = 0;
                                break;
                        }       
               
                }
                
                SDL_Delay(50);
                Maze_Render(maze, renderer, 1);
                SDL_RenderPresent(renderer);
        }
        
// ------------------ SDL_END   ------------------
        SDL_DestroyWindow(win);
        SDL_DestroyRenderer(renderer);
        SDL_Quit();

        return 0;
}
