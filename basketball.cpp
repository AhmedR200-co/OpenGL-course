
#include <glut.h>
#include <cmath>
#include <cstdlib>

/*
    Basketball Adventure

    Scenes:
    1. Gym: Wall, Windows and Door.
    2. Basketball Court: Wall, Player, Ball and Basket.

    Controls:
    Mouse Click = Open the door.
    SPACE       = Open the door.
    Arrow Keys  = Move the ball.
    B           = Back to Gym.
    R           = Reset the game.
    ESC         = Exit.

    Functions:
    display()        : Draw all objects.
    reshape()        : Adjust the window and Aspect Ratio.
    keyboard()       : Move the ball.
    normalKeyboard() : Handle keyboard letters.
    main()           : Start the program.

    Transformations:
    glTranslatef()   : Move objects.
    glPushMatrix()   : Save the current transformation.
    glPopMatrix()    : Restore the previous transformation.
*/


// =================================
// 1. Global Variables
// =================================

int scene = 1;

float ballX = -300;
float ballY = -450;


int score = 0;

int windowWidth = 800;
int windowHeight = 600;

float worldWidth = 1000;
float worldHeight = 1000;


// =================================
// 2. Display Function
// =================================

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    // =================================
    // Scene 1: Gym
    // =================================

    if (scene == 1)
    {
        // Gym Wall
        glColor3f(0.85, 0.75, 0.62);

        glBegin(GL_QUADS);
        glVertex2f(-1000, -1000);
        glVertex2f(1000, -1000);
        glVertex2f(1000, 1000);
        glVertex2f(-1000, 1000);
        glEnd();


        // Windows
        glColor3f(0.3, 0.7, 0.9);

        glBegin(GL_QUADS);

        glVertex2f(-950, 100);
        glVertex2f(-550, 100);
        glVertex2f(-550, 650);
        glVertex2f(-950, 650);

        glVertex2f(-450, 100);
        glVertex2f(-50, 100);
        glVertex2f(-50, 650);
        glVertex2f(-450, 650);

        glEnd();


        // Window Frames
        glColor3f(1, 1, 1);

        glBegin(GL_LINES);

        glVertex2f(-750, 100);
        glVertex2f(-750, 650);

        glVertex2f(-950, 375);
        glVertex2f(-550, 375);

        glVertex2f(-250, 100);
        glVertex2f(-250, 650);

        glVertex2f(-450, 375);
        glVertex2f(-50, 375);

        glEnd();


        // Door Frame
        glColor3f(0.2, 0.15, 0.1);

        glBegin(GL_QUADS);

        glVertex2f(250, -1000);
        glVertex2f(950, -1000);
        glVertex2f(950, 850);
        glVertex2f(250, 850);

        glEnd();


        // Door
        glColor3f(0.45, 0.22, 0.10);

        glBegin(GL_QUADS);

        glVertex2f(300, -1000);
        glVertex2f(900, -1000);
        glVertex2f(900, 800);
        glVertex2f(300, 800);

        glEnd();


        // Door Decoration
        glColor3f(0.7, 0.4, 0.2);

        glBegin(GL_LINES);

        glVertex2f(600, -1000);
        glVertex2f(600, 800);

        glEnd();


        // Door Handles
        glColor3f(1, 0.8, 0);

        glBegin(GL_POLYGON);

        for (int i = 0; i < 360; i += 5)
        {
            float x = 550 + 25 * cos(i * 3.14 / 180);
            float y = 25 * sin(i * 3.14 / 180);

            glVertex2f(x, y);
        }

        glEnd();


        glBegin(GL_POLYGON);

        for (int i = 0; i < 360; i += 5)
        {
            float x = 650 + 25 * cos(i * 3.14 / 180);
            float y = 25 * sin(i * 3.14 / 180);

            glVertex2f(x, y);
        }

        glEnd();

    }


    // =================================
    // Scene 2: Basketball Court
    // =================================

    else
    {
        // Court Wall
        glColor3f(0.85, 0.75, 0.62);

        glBegin(GL_QUADS);

        glVertex2f(-1000, -1000);
        glVertex2f(1000, -1000);
        glVertex2f(1000, 1000);
        glVertex2f(-1000, 1000);

        glEnd();


        // =================================
        // Basketball Hoop
        // =================================

        // Hoop Pole
        glColor3f(0.2, 0.2, 0.2);

        glBegin(GL_QUADS);

        glVertex2f(850, -250);
        glVertex2f(900, -250);
        glVertex2f(900, 700);
        glVertex2f(850, 700);

        glEnd();


        // Backboard
        glColor3f(1, 1, 1);

        glBegin(GL_QUADS);

        glVertex2f(650, 600);
        glVertex2f(1000, 600);
        glVertex2f(1000, 800);
        glVertex2f(650, 800);

        glEnd();


        // Backboard Inner Lines
        glColor3f(1, 0, 0);

        glBegin(GL_LINES);

        glVertex2f(750, 700);
        glVertex2f(900, 700);

        glVertex2f(750, 700);
        glVertex2f(750, 600);

        glVertex2f(900, 700);
        glVertex2f(900, 600);

        glEnd();


        // Basket Rim
        glColor3f(1, 0.1, 0);

        glBegin(GL_LINES);

        glVertex2f(550, 550);
        glVertex2f(850, 550);

        glEnd();


        // Basket Net
        glColor3f(1, 1, 1);

        glBegin(GL_LINES);

        glVertex2f(560, 550);
        glVertex2f(610, 300);

        glVertex2f(620, 550);
        glVertex2f(650, 300);

        glVertex2f(680, 550);
        glVertex2f(680, 300);

        glVertex2f(740, 550);
        glVertex2f(710, 300);

        glVertex2f(830, 550);
        glVertex2f(770, 300);

        glVertex2f(590, 450);
        glVertex2f(800, 450);

        glVertex2f(610, 350);
        glVertex2f(770, 350);

        glEnd();


        // =================================
        // Player: Head
        // =================================

        glColor3f(1, 0.75, 0.55);

        glBegin(GL_POLYGON);

        for (int i = 0; i < 360; i += 5)
        {
            float x = -500 + 100 * cos(i * 3.14 / 180);
            float y = 350 + 100 * sin(i * 3.14 / 180);

            glVertex2f(x, y);
        }

        glEnd();


        // Player: Hair
        glColor3f(0.15, 0.08, 0.03);

        glBegin(GL_POLYGON);

        for (int i = 0; i < 360; i += 5)
        {
            float x = -500 + 85 * cos(i * 3.14 / 180);
            float y = 420 + 85 * sin(i * 3.14 / 180);

            glVertex2f(x, y);
        }

        glEnd();


        // Player: Body
        glColor3f(0.1, 0.3, 1);

        glBegin(GL_QUADS);

        glVertex2f(-600, -100);
        glVertex2f(-400, -100);
        glVertex2f(-400, 200);
        glVertex2f(-600, 200);

        glEnd();


        // =================================
        // Player: Arms
        // =================================

        glPushMatrix();

        // Move the arms using Translation

        glColor3f(1, 0.75, 0.55);

        glBegin(GL_LINES);

        glVertex2f(-600, 120);
        glVertex2f(-750, -20);

        glVertex2f(-400, 120);
        glVertex2f(-250, -20);

        glEnd();

        glPopMatrix();


        // Player: Legs
        glColor3f(0.1, 0.1, 0.1);

        glBegin(GL_LINES);

        glVertex2f(-550, -100);
        glVertex2f(-600, -400);

        glVertex2f(-450, -100);
        glVertex2f(-400, -400);

        glEnd();


        // Player: Shoes
        glColor3f(1, 1, 1);

        glBegin(GL_LINES);

        glVertex2f(-600, -400);
        glVertex2f(-680, -420);

        glVertex2f(-400, -400);
        glVertex2f(-320, -420);

        glEnd();


        // =================================
        // Basketball
        // =================================

        glPushMatrix();

        // Move the ball using Translation
        glTranslatef(ballX, ballY, 0);

        // Ball Body
        glColor3f(1, 0.4, 0);

        glBegin(GL_POLYGON);

        for (int i = 0; i < 360; i += 5)
        {
            float x = 45 * cos(i * 3.14 / 180);
            float y = 45 * sin(i * 3.14 / 180);

            glVertex2f(x, y);
        }

        glEnd();


        // Ball Lines
        glColor3f(0, 0, 0);

        glBegin(GL_LINES);

        glVertex2f(-45, 0);
        glVertex2f(45, 0);

        glVertex2f(0, -45);
        glVertex2f(0, 45);

        glVertex2f(-30, -30);
        glVertex2f(30, 30);

        glEnd();

        glPopMatrix();

    }

    glutSwapBuffers();
}


// =================================
// 3. Reshape
// =================================

void reshape(int width, int height)
{
    float aspectRatio;

    windowWidth = width;
    windowHeight = height;

    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    if (height == 0)
        height = 1;

    aspectRatio = (GLfloat)width / (GLfloat)height;

    if (width >= height)
    {
        worldWidth = 1000 * aspectRatio;
        worldHeight = 1000;

        glOrtho(-worldWidth, worldWidth,
            -worldHeight, worldHeight,
            1, -1);
    }
    else
    {
        worldWidth = 1000;
        worldHeight = 1000 / aspectRatio;

        glOrtho(-worldWidth, worldWidth,
            -worldHeight, worldHeight,
            1, -1);
    }

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// =================================
// 5. Special Keyboard
// =================================

void keyboard(int key, int x, int y)
{
    if (scene == 2)
    {
        if (key == GLUT_KEY_RIGHT)
            ballX += 30;

        if (key == GLUT_KEY_LEFT)
            ballX -= 30;

        if (key == GLUT_KEY_UP)
            ballY += 30;

        if (key == GLUT_KEY_DOWN)
            ballY -= 30;


        // Ball Boundaries
        if (ballX < -955) ballX = -955;
        if (ballX > 955) ballX = 955;

        if (ballY < -955) ballY = -955;
        if (ballY > 955) ballY = 955;


        // Basket Detection
        if (ballX > 550 && ballX < 850 &&
            ballY > 300 && ballY < 550)
        {
            score++;

            ballX = -300;
            ballY = -450;
        }
    }

    glutPostRedisplay();
}


// =================================
// 6. Normal Keyboard
// =================================

void normalKeyboard(unsigned char key, int x, int y)
{
    // Open Door Using Keyboard
    if (scene == 1 && key == ' ')
    {
        scene = 2;

        ballX = -300;
        ballY = -450;
    }


    // Back to Gym
    if (key == 'b' || key == 'B')
        scene = 1;


    // Reset Game
    if (key == 'r' || key == 'R')
    {
        ballX = -300;
        ballY = -450;
        score = 0;
    }


    // Exit
    if (key == 27)
        exit(0);

    glutPostRedisplay();
}



// =================================
// 8. Main
// =================================

int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(800, 600);

    glutCreateWindow("Basketball Adventure");

    // Background Color
    glClearColor(96 / 255.0f,
        121 / 255.0f,
        56 / 255.0f, 1.0f);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutSpecialFunc(keyboard);
    glutKeyboardFunc(normalKeyboard);

    glutMainLoop();

    return 0;
}
