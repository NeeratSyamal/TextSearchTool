#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "player.h"
#include "snake.h"

int manhattanDistance(int x1, int y1, int x2, int y2){
    return abs(x1 - x2) + abs(y2 - y1);
}

/* Function to print the map */
void printMap(int rows, int cols, int **map, int playerX, int playerY, int visionRange) {
    int i, j;

    /* Print the top border */
    for (i = 0; i < cols + 2; i++) {
        printf("*");
    }
    printf("\n");

    /* Print the map with borders */
    for (i = 0; i < rows; i++) {
        printf("*"); /* Left border */
        for (j = 0; j < cols; j++) {
#ifdef DARK
            int dist = manhattanDistance(playerX, playerY, i, j);
            if (dist <= visionRange) {
                switch (map[i][j]) {
                    case 0: printf("."); break; /* Empty space */
                    case 1: printf("O"); break; /* Wall */
                    case 2: printf("@"); break; /* Lantern */
                    case 3: printf("P"); break; /* Player */
                    case 4: printf("~"); break; /* Snake */
                    case 5: printf("$"); break; /* Treasure */
                }
            } else {
                printf(" ");
            }
#else
            switch (map[i][j]) {
                case 0: printf(" "); break;
                case 1: printf("O"); break;
                case 2: printf("@"); break;
                case 3: printf("P"); break;
                case 4: printf("~"); break;
                case 5: printf("$"); break;
            }
#endif
        }
        printf("*\n"); /* Right border */
    }

    /* Print the bottom border */
    for (i = 0; i < cols + 2; i++) {
        printf("*");
    }
    printf("\n");
}

int main() {
    int rows, cols;
    int playerX = 0, playerY = 0;  /* Initial player position */
    int snakeX = 0, snakeY = 0;    /* Initial snake position */
    int visionRange = 3;           /* Initial vision range in dark mode */

    /* Open the file (map.txt) */
    FILE *file = fopen("map.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    /* Read the first 2 numbers (rows and cols) from the file */
    fscanf(file, "%d %d", &rows, &cols);

    /* Dynamically allocate memory for the map */
    int **map = malloc(rows * sizeof(int *));
    for (int i = 0; i < rows; i++) {
        map[i] = malloc(cols * sizeof(int));
    }

    /* Read the map data into the array */
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            fscanf(file, "%d", &map[i][j]);
            /* Find the player initial position */
            if (map[i][j] == 3) {
                playerX = i;
                playerY = j;
            }
            /* Find the snake initial position */
            if (map[i][j] == 4) {
                snakeX = i;
                snakeY = j;
            }
        }
    }
    fclose(file);  /* Close the file */

    srand(time(NULL));  /* Initialize random snake random movement */

    /* Main game loop */
    while (1) {
        system("clear");  /* Clear the terminal screen */

        /* Print the map before moving the player */
        printMap(rows, cols, map, playerX, playerY, visionRange);

        /* Move the player */
        movePlayer(rows, cols, map, &playerX, &playerY, &visionRange);

        /* Move the snake */
        map[snakeX][snakeY] = 0;  /* Clear old snake position */
        moveSnake(&snakeX, &snakeY, playerX, playerY, rows, cols, map);
        map[snakeX][snakeY] = 4;  /* Place snake in new position */

        /* Check if the player reached the treasure */
        if (map[playerX][playerY] == 5) {
            system("clear");
            printMap(rows, cols, map, playerX, playerY, visionRange);
            printf("You found the treasure! You win!\n");
            break;
        }

        /* Check if the snake caught the player */
        if (snakeX == playerX && snakeY == playerY) {
            system("clear");
            printMap(rows, cols, map, playerX, playerY, visionRange);
            printf("The snake caught the player! Game over.\n");
            break;
        }

        /* Check if player reached lantern and increase visibility */
        if (map[playerX][playerY] == 2) {
            visionRange = 6;
        }
    }

    /* Free allocated memory for the map */
    for (int i = 0; i < rows; i++) {
        free(map[i]);
    }
    free(map);

    return 0;
}
