
#include <glut.h>
#include <cmath>

// Ball
float ballX = -300;
float ballY = -230;
float radius = 20;

// Jump
float speedY = 0;
bool jumping = false;

// Game
bool gameOver = false;


// Draw Ball
void drawBall()
{
    glPushMatrix();

    glTranslatef(ballX, ballY, 0);

    glColor3f(1, 0, 0);

    glBegin(GL_TRIANGLE_FAN);

    glVertex2f(0, 0);

    for (int i = 0; i <= 360; i++)
    {
        float angle = i * 3.14 / 180;

        glVertex2f(radius * cos(angle),
            radius * sin(angle));
    }

    glEnd();

    glPopMatrix();
}


// Draw Ground
void drawGround()
{
    glColor3f(0, 0.7, 0);

    glBegin(GL_QUADS);
    glVertex2f(-400, -300);
    glVertex2f(400, -300);
    glVertex2f(400, -250);
    glVertex2f(-400, -250);
    glEnd();
}


// Draw Obstacles
void drawObstacles()
{
    glColor3f(0, 0, 1);

    // First Obstacle
    glBegin(GL_QUADS);
    glVertex2f(-80, -250);
    glVertex2f(-30, -250);
    glVertex2f(-30, -180);
    glVertex2f(-80, -180);
    glEnd();

    // Second Obstacle
    glBegin(GL_QUADS);
    glVertex2f(140, -250);
    glVertex2f(190, -250);
    glVertex2f(190, -180);
    glVertex2f(140, -180);
    glEnd();
}


// Check Collision
void checkCollision()
{
    if (ballX + radius > -80 &&
        ballX - radius < -30 &&
        ballY - radius < -180 &&
        ballY + radius > -250)
    {
        gameOver = true;
    }

    if (ballX + radius > 140 &&
        ballX - radius < 190 &&
        ballY - radius < -180 &&
        ballY + radius > -250)
    {
        gameOver = true;
    }
}


// Display
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glLoadIdentity();

    drawGround();
    drawObstacles();
    drawBall();

    if (gameOver)
    {
        glColor3f(1, 1, 1);
        glRasterPos2f(-60, 50);

        char text[] = "GAME OVER";

        for (int i = 0; text[i] != '\0'; i++)
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);
    }

    glutSwapBuffers();
}


// Special Keyboard
void keyboard(int key, int x, int y)
{
    if (gameOver)
        return;

    if (key == GLUT_KEY_RIGHT)
        ballX += 15;

    if (key == GLUT_KEY_LEFT)
        ballX -= 15;

    checkCollision();

    glutPostRedisplay();
}


// Normal Keyboard
void normalKeyboard(unsigned char key, int x, int y)
{
    if (key == 'r' || key == 'R')
    {
        ballX = -300;
        ballY = -230;
        speedY = 0;
        jumping = false;
        gameOver = false;
    }

    if (key == ' ' && jumping == false && gameOver == false)
    {
        speedY = 17;
        jumping = true;
    }

    glutPostRedisplay();
}


// Timer
void timer(int value)
{
    if (jumping && gameOver == false)
    {
        ballY += speedY;
        speedY -= 0.5;

        if (ballY <= -230)
        {
            ballY = -230;
            speedY = 0;
            jumping = false;
        }

        checkCollision();
    }

    glutPostRedisplay();

    glutTimerFunc(16, timer, 0);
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
        glOrtho(-400 * aspectRatio, 400 * aspectRatio,
            -400, 400, 1, -1);
    }
    else
    {
        glOrtho(-400, 400,
            -400 / aspectRatio, 400 / aspectRatio,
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

    glutCreateWindow("Ball Game");

    glClearColor(0.6, 0.7, 0.8, 1);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    glutSpecialFunc(keyboard);
    glutKeyboardFunc(normalKeyboard);

    glutTimerFunc(16, timer, 0);

    glutMainLoop();

    return 0;
}
