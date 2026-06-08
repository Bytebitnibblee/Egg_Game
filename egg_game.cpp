#include <windows.h>
#include <GL/glut.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

int basketX = 250;
int eggX = 250;
int eggY = 500;

int score = 0;
int lives = 3;

bool gameOver = false;

// Draw Text
void drawText(float x, float y, char *string)
{
    glRasterPos2f(x, y);

    while (*string)
    {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *string++);
    }
}

// Draw Basket
void drawBasket()
{
    glColor3f(0.0, 0.0, 1.0);

    glBegin(GL_POLYGON);
        glVertex2f(basketX, 20);
        glVertex2f(basketX + 80, 20);
        glVertex2f(basketX + 70, 50);
        glVertex2f(basketX + 10, 50);
    glEnd();
}

// Draw Egg
void drawEgg()
{
    glColor3f(1.0, 1.0, 0.0);

    float x = eggX;
    float y = eggY;
    float radius = 15;

    glBegin(GL_POLYGON);

    for(int i = 0; i < 100; i++)
    {
        float angle = 2.0f * 3.1416f * i / 100;

        glVertex2f(
            x + radius * cos(angle),
            y + radius * sin(angle)
        );
    }

    glEnd();
}

// Display Function
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    if(gameOver)
    {
        glColor3f(1,0,0);

        char over[] = "GAME OVER";
        drawText(220, 300, over);

        char finalScore[50];
        sprintf(finalScore, "Final Score: %d", score);
        drawText(210, 260, finalScore);

        glutSwapBuffers();
        return;
    }

    drawBasket();
    drawEgg();

    // Score
    char scoreText[50];
    sprintf(scoreText, "Score: %d", score);
    glColor3f(1,1,1);
    drawText(10, 570, scoreText);

    // Lives
    char lifeText[50];
    sprintf(lifeText, "Lives: %d", lives);
    drawText(500, 570, lifeText);

    glutSwapBuffers();
}

// Falling Logic
void update(int value)
{
    if(gameOver)
        return;

    eggY -= 5;

    // Catch Egg
    if(eggY <= 50 &&
       eggX > basketX &&
       eggX < basketX + 80)
    {
        score++;

        eggY = 500;
        eggX = rand() % 560;
    }

    // Miss Egg
    if(eggY < 0)
    {
        lives--;

        eggY = 500;
        eggX = rand() % 560;

        if(lives <= 0)
        {
            gameOver = true;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

// Keyboard Controls
void specialKeys(int key, int x, int y)
{
    if(key == GLUT_KEY_LEFT)
    {
        basketX -= 20;

        if(basketX < 0)
            basketX = 0;
    }

    if(key == GLUT_KEY_RIGHT)
    {
        basketX += 20;

        if(basketX > 520)
            basketX = 520;
    }

    glutPostRedisplay();
}

// Initialize
void init()
{
    glClearColor(0.0, 0.0, 0.0, 1.0);

    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(0, 600, 0, 600);
}

// Main Function
int main(int argc, char** argv)
{
    srand(time(0));

    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(600, 600);

    glutCreateWindow("Catch The Egg Game");

    init();

    glutDisplayFunc(display);

    glutSpecialFunc(specialKeys);

    glutTimerFunc(16, update, 0);

    glutMainLoop();

    return 0;
}
