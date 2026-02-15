#ifndef GAME_H_INCLUDED
#define GAME_H_INCLUDED

#define UP 1  //define constant to move snake/ constant for direction
#define DOWN -1
#define RIGHT 2
#define LEFT -2

#define MAX 60

#define PAUSE 0

void initGrid(int,int);
void drawgrid();
void drawsnake();
void drawfood();
void random(int&,int&);

#endif // GAME_H_INCLUDED
