#include "stack.h"

//Stack construct, allocates empty list
Stack* Stack_Construct() {
        Stack* temp = malloc(sizeof(Stack));
        temp->length = 0;
        temp->movement = NULL;

        return temp;
}

// Inverts given direction reference 
void Stack_InvertDir(DIRS* direction) {
        if (*direction == DIR_UP) *direction = DIR_DOWN;
        else if (*direction == DIR_RIGHT) *direction = DIR_LEFT;
        else if (*direction == DIR_DOWN) *direction = DIR_UP;
        else if (*direction == DIR_LEFT) *direction = DIR_RIGHT;
}

// Converts given direction to a same directed WALL definition
int Stack_ConvertDir(DIRS direction) {
        int wall = 0;
        if (direction == DIR_UP) wall = WALL_UP;
        else if (direction == DIR_RIGHT) wall = WALL_RIGHT;
        else if (direction == DIR_DOWN) wall = WALL_DOWN;
        else if (direction == DIR_LEFT) wall = WALL_LEFT;
        return wall;
}

// Pushes direction on the top of a stack related with the maze
void Stack_Push(Stack* stack, DIRS direction) {
        if (stack == NULL) return;

        DIRS* new_movement = realloc(stack->movement, (stack->length + 1) * sizeof(DIRS));

        if (new_movement == NULL) {
                printf("Fatal error: Stack_Push function failed to reallocate the memory.\n");
                exit(EXIT_FAILURE);
        }

        stack->movement = new_movement;

        stack->movement[stack->length] = direction;

        stack->length++;
}

// Pops the last element on the stack
DIRS Stack_Pop(Stack* stack) {
        if(stack->length == 0) return DIR_FAIL;
        DIRS temp = stack->movement[stack->length - 1];

        stack->length--;

        if (stack->length == 0 ) {
                free(stack->movement);
                stack->movement = NULL;
        } else {
                DIRS* new_movement = realloc(stack->movement, stack->length * sizeof(DIRS));
                stack->movement = new_movement;
        }

        return temp;
}

// Prints the stack to the terminal
void Stack_Print(Stack* stack) {
        for (int i = 0; i < stack->length; i++) {
                if(stack->movement[i] == DIR_UP)        printf("UP");
                if(stack->movement[i] == DIR_DOWN)      printf("DOWN");
                if(stack->movement[i] == DIR_RIGHT)     printf("RIGHT");
                if(stack->movement[i] == DIR_LEFT)      printf("LEFT");

                printf("\n");
        }
}

void Stack_Free(Stack* stack) {
        if (stack == NULL) return;
        if (stack->movement != NULL) free(stack->movement);
        free(stack);
}
