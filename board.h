#ifndef BOARD_H
#define BOARD_H

#include "structs.h"

#define BOARD_SIZE 10

int calculateDistance(Position a, Position b);
void printBoard(const Player *p1, const Player *p2);


#endif