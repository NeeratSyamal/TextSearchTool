#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "snake.h"

/* Function to move the snake randomly */
void moveSnake(int *snakeX, int *snakeY, int playerX, int playerY, int rows, int cols, int **map) {
    /* Randomly decide to move towards the player */
    int moveTowardsPlayer = rand() % 2; /* Randomly decide to move towards player or not */

    /* Determine new position based on whether to move towards the player or move randomly */
    int newX = *snakeX;
    int newY = *snakeY;

    if (moveTowardsPlayer) {
        /* Move towards the player */
        if (*snakeX < playerX) newX++; /* Move down */
        else if (*snakeX > playerX) newX--; /* Move up */

        if (*snakeY < playerY) newY++; /* Move right */
        else if (*snakeY > playerY) newY--; /* Move left */
    } else {
        /* Random movement */
        int direction = rand() % 4;
        if (direction == 0 && newX > 0) newX--; /* Move up */
        else if (direction == 1 && newX < rows - 1) newX++; /* Move down */
        else if (direction == 2 && newY > 0) newY--; /* Move left */
        else if (direction == 3 && newY < cols - 1) newY++; /* Move right */
    }

    /* Check if the new position is valid (not a wall or out of bounds) */
    if (newX >= 0 && newX < rows && newY >= 0 && newY < cols && map[newX][newY] != 1) {
        map[*snakeX][*snakeY] = 0; /* Clear old snake position */
        *snakeX = newX; /* Update snake position */
        *snakeY = newY; /* Update snake position */
    }
}
