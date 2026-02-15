#include <GL/gl.h>
#include <GL/glut.h>
#include <ctime>  //for time
#include "game.h" //declaration for function and constant will be contain by header file

extern int score;
int gridX,gridY;
int snake_length = 5;
bool food=true;
int foodX,foodY;

short sDirection=RIGHT; //by default we keep it right
extern bool gameover;

int posX[60]={20,20,20,20,20},posY[60]={20,19,18,17,16};  //snake position or size vertically and horizontally
void initGrid(int x, int y)  //dimention of grid is initialized
{
    gridX=x;
    gridY=y;
}
void unit(int,int);
void drawgrid()
{
    for(int x=0;x<gridX;x++)  //for border red part
    {
        for(int y=0;y<gridY;y++)
        {
            unit(x,y);
        }
    }
}
void unit(int x,int y)
{
    if(x==0 || y==0 || x==gridX-1 || y==gridY-1)
    {
        glColor3f(0.082,0.278,0.204);
        glRectd(x,y,x+1, y+1);
    }else
    {
        glLineWidth(1.0);
        if((x+y) % 2 == 0){
             glColor3f(0.090,0.612,0.290);
        }else{
             glColor3f(0.643,0.835,0.098);
        }
        glRectd(x,y,x+1, y+1);
    //glLineWidth(1.0);
    //glColor3f(1.0,1.0,1.0); //RGB value
    glBegin(GL_LINE_LOOP); //drawing mode
    glVertex2f(x,y);
    glVertex2f(x+1,y);
    glVertex2f(x+1,y+1);
    glVertex2f(x,y+1);
    glEnd();  //to end drawing mode
    }
}
void drawfood()
{
    if(food)
        random(foodX,foodY);
    food=false;
    glColor3f(0.655,0.086,0.180);
    glRectf(foodX,foodY,foodX+2,foodY+2);
}
void drawsnake()
{
    if(sDirection!=PAUSE){
    for(int i=snake_length-1;i>0;i--)
    {
        posX[i]=posX[i-1];
        posY[i]=posY[i-1];
    }}
    if(sDirection==UP)
        posY[0]++;
    else if(sDirection==DOWN)
        posY[0]--;
    else if(sDirection==RIGHT)
        posX[0]++;
    else if(sDirection==LEFT)
        posX[0]--;
    for(int i=0;i<snake_length;i++)  //body of snake
    {
        if(i==0)
            glColor3f(0.0,0.0,0.70);  //color of head of snake
        else
            glColor3f(0.0,0.0,1.0);  //color of body of snake

    }
    if(posX[0]==0 || posX[0]==gridX-1 || posY[0]==0 || posY[0]==gridY-1)
        gameover=true;
    for (int i = 0; i < snake_length; i++) {
        glRectd(posX[i],posY[i],posX[i]+1,posY[i]+1);  //drawing element
    }
    for(int j=1;j<snake_length;j++){
        if (posX[j] == posX[0] && posY[j] == posY[0])
            gameover = true;
    }
    if (posX[0] == foodX && posY[0] == foodY || posX[0] == foodX + 1 && posY[0] == foodY || posX[0] == foodX && posY[0] == foodY + 1 || posX[0] == foodX + 1 && posY[0] == foodY + 1) {
    if (snake_length < MAX) {
      snake_length++;
    }
    score++;
    food = true;
  }
}
void random(int &x,int &y)
{
    int maxX=gridX-2;  //range for 1 to 38
    int maxY=gridY-2;
    int minm=1;
    srand(time(NULL));
    x=minm + rand() %(maxX - minm);
    y=minm + rand() %(maxY - minm);
}
