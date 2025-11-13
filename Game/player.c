#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>
#include "player.h"

/* Function to disable input buffering */
void disableBuffering() {
    struct termios t;
    tcgetattr(STDIN_FILENO, &t);
    t.c_lflag &= ~ICANON;  /* Disable canonical mode */
    t.c_lflag &= ~ECHO;    /* Disable echoing */
    tcsetattr(STDIN_FILENO, TCSANOW, &t);
}

/* Function to enable input buffering */
void enableBuffering() {
    struct termios t;
    tcgetattr(STDIN_FILENO, &t);
    t.c_lflag |= ICANON;  /* Enable canonical mode */
    t.c_lflag |= ECHO;    /* Enable echoing */
    tcsetattr(STDIN_FILENO, TCSANOW, &t);
}

/* Function to move the player */
void movePlayer(int rows, int cols, int **map, int *playerX, int *playerY, int *visionRange) {
    int newX = *playerX;
    int newY = *playerY;

    disableBuffering();  /* Disable input buffering for immediate character input */
    printf("Move (WASD): ");
    char input = getchar();
    enableBuffering();   /* Enable input buffering again */

    switch (input) {
        case 'w': case 'W':  /* Move up */
            newX = *playerX - 1;
            break;
        case 's': case 'S':  /* Move down */
            newX = *playerX + 1;
            break;
        case 'a': case 'A':  /* Move left */
            newY = *playerY - 1;
            break;
        case 'd': case 'D':  /* Move right */
            newY = *playerY + 1;
            break;
        default:
            break;
    }

    /* Check if the new position is valid (not a wall or out of bounds) */
    if (newX >= 0 && newX < rows && newY >= 0 && newY < cols && map[newX][newY] != 1) {
        /* Check if the player reaches the treasure before updating position */
        if (map[newX][newY] == 5) {
            printf("You found the treasure! You win!\n");
            exit(0);  /* End the game immediately */
        }
        if (map[newX][newY] == 2) {
            *visionRange = 6;  /* Increase the vision range to 6 if in dark mode */
        }

        map[*playerX][*playerY] = 0;  /* Clear old player position */
        *playerX = newX;
        *playerY = newY;
        map[*playerX][*playerY] = 3;  /* Place player in new position */
    }
}
