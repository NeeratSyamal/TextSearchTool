#ifndef PLAYER_H
#define PLAYER_H


// Function prototypes
void movePlayer(int rows, int cols, int **map, int *playerX, int *playerY, int *visionRange);
void disableBuffering();
void enableBuffering();

#endif // PLAYER_H
