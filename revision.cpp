
#include <glut.h>
#include <stdlib.h>

// Current Scene
int currentScene = 0;

// Triangle Movement
float triangleX = 0;
float triangleX2 = 0;
float triangleY2 = 0;

int dir1 = 2;
int dir2 = 2;

// Square Movement
float squareY = 0;
float squareX = 0;

int squareDir1 = 2;
int squareDir2 = -2;


// Draw Triangles
void drawTriangles()
{
    glLoadIdentity();
    glTranslatef(triangleX, 0, 0);

    glColor3f(1, 0, 0);

    glBegin(GL_TRIANGLES);
    glVertex2f(-100, -100);
    glVertex2f(100, -100);
    glVertex2f(0, 100);
    glEnd();

    glLoadIdentity();
    glTranslatef(triangleX2, triangleY2, 0);

    glColor3f(0, 0, 1);

    glBegin(GL_TRIANGLES);
    glVertex2f(-100, -100);
    glVertex2f(100, -100);
    glVertex2f(0, 100);
    glEnd();
}


// Draw Squares
void drawSquares()
{
    glLoadIdentity();

    // Green Square
    glTranslatef(0, squareY, 0);

    glColor3f(0, 1, 0);

    glBegin(GL_QUADS);
    glVertex2f(-100, -100);
    glVertex2f(100, -100);
    glVertex2f(100, 100);
    glVertex2f(-100, 100);
    glEnd();

    glPopMatrix();


    // Yellow Square
    
    glLoadIdentity();
    glTranslatef(squareX, 0, 0);

    glColor3f(1, 0.8, 0);

    glBegin(GL_QUADS);
    glVertex2f(-100, -100);
    glVertex2f(100, -100);
    glVertex2f(100, 100);
    glVertex2f(-100, 100);
    glEnd();

    glPopMatrix();
}


// Display
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glLoadIdentity();

    if (currentScene == 0)
    {
        drawTriangles();
    }
    else
    {
        drawSquares();
    }

    glutSwapBuffers();
}


// Keyboard
void keyboard(unsigned char key, int x, int y)
{
    if (key == ' ')
    {
        currentScene = 1 - currentScene;
    }

    glutPostRedisplay();
}


// Timer
void timer(int value)
{
    triangleX += dir1;
    if (triangleX > 1000 || triangleX < -1000)
        dir1 = -dir1;

    triangleX2 += dir2;
    triangleY2 += dir2;
    if (triangleX2 > 1000 || triangleX2 < -1000)
        dir2 = -dir2;

    squareY += squareDir1;
    if (squareY > 1000 || squareY < -1000)
        squareDir1 = -squareDir1;

    squareX += squareDir2;
    if (squareX > 1000 || squareX < -1000)
        squareDir2 = -squareDir2;

    glutPostRedisplay();
    glutTimerFunc(30, timer, 0);
}


// Reshape
void reshape(int width, int height)
{
    float aspectRatio;

    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    if (height == 0)
        height = 1;

    aspectRatio = (GLfloat)width / (GLfloat)height;

    if (width >= height)
    {
        glOrtho(-1000 * aspectRatio, 1000 * aspectRatio,
            -1000, 1000, 1, -1);
    }
    else
    {
        glOrtho(-1000, 1000,
            -1000 / aspectRatio, 1000 / aspectRatio,
            1, -1);
    }

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}


// Main
int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(800, 600);

    glutCreateWindow("2D Animation");

    glClearColor(1, 1, 1, 1);

    glutDisplayFunc(display);

    glutReshapeFunc(reshape);

    glutKeyboardFunc(keyboard);

    glutTimerFunc(30, timer, 0);

    glutMainLoop();

    return 0;
}
