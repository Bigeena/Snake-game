#include <GL/gl.h>
#include <GL/glut.h>
#include "game.h"
#include<stdlib.h>
#define COLUMNS 40  //x coordinate
#define ROWS 40  //y coordinate
#define FPS 10  //speed for snake

extern short sDirection; //to excess sDirection variable
bool gameover=false;

int score=0;  //for score

void timed_callback(int);
void display_callback();
void reshape_callback(int, int);
void keyboard_callback(int,int,int); //key pressed, both for mouse position
void init()
{
    glClearColor(0.0,1.0,0.0,1.0); //to change the background color (intensity of red,green,blue,alpha)
    initGrid(COLUMNS,ROWS);  //grid is initialized
}
int main(int argc, char **argv)
{
    glutInit(&argc,argv); //initialize glut
    glutInitDisplayMode (GLUT_RGB | GLUT_DOUBLE); //initializing the glut mode glut_double-asks double buffering
    glutInitWindowSize (500,500); //initializing window position
    glutCreateWindow("SNAKE");  //title of window
    glutDisplayFunc(display_callback);
    glutReshapeFunc(reshape_callback); //is called when window is created, maximized,minimized and reshaped in screen
    glutTimerFunc(0,timed_callback,0);  //it triggers after specified no of ms, to move snake (mili sec,function pointer, integer value)
    //glutKeyboardFunc();  //takes keyboard callback, triggers key when key is pressed
    glutSpecialFunc(keyboard_callback);
    init();
    glutMainLoop();
    return 0;
}
int index=0;
void display_callback()
{
    glClear(GL_COLOR_BUFFER_BIT); //to clear buffer
    drawgrid();  //grid is drawn in every frame
    /*glRectd(index,20,index+1,21);  //for snake size and speed
    index++;
    if(index>40)
    {
        index=0;
    }*/
    drawsnake();
    drawfood();
    glutSwapBuffers();  //to swap 2 buffers of glut_double
    if(gameover)
    {
        char _score[10];
        itoa(score,_score,10); //converts integer value to char
        char text[50]="Your score: ";
        strcat(text,_score);
        MessageBox(NULL,text,"GAME OVER",0);
        exit(0);
    }
}
void reshape_callback(int w,int h) //argument width and height of window
{
    glViewport(0,0, (GLsizei)w, (GLsizei)h);  //sets viewport of window which starts from 0,0 to w,h
    glMatrixMode (GL_PROJECTION);  //setting up projection mode from matrix mode
    glLoadIdentity(); //make sure that no change is made from beginning i.e from default to the matrix
    glOrtho(0.0,COLUMNS,0.0,ROWS,-1.0,1.0);  //orthographic projection (left,right,buttom,top,znear,zfar)
    glMatrixMode (GL_MODELVIEW);  //switch back to model view matrix from projection matrix
}
void timed_callback(int)
{
    glutPostRedisplay();  //to call display function
    glutTimerFunc(1000/FPS,timed_callback,0); //1sec=1000ms
}
//GLUT_KEY_UP  : toidentify which key is pressed
void keyboard_callback(int key,int,int)
{
    switch(key)
    {
    case GLUT_KEY_UP:
        if(sDirection!=DOWN)
            sDirection=UP;
        break;
    case GLUT_KEY_DOWN:
        if(sDirection!=UP)
            sDirection=DOWN;
        break;
    case GLUT_KEY_RIGHT:
        if(sDirection!=LEFT)
            sDirection=RIGHT;
        break;
    case GLUT_KEY_LEFT:
        if(sDirection!=RIGHT)
            sDirection=LEFT;
        break;
    case  GLUT_KEY_F1:
        sDirection=PAUSE;
    default:
        break;
    }
}
