#include<graphics.h>
#include<conio.h>
#include<stdlib.h>
#include<time.h>
#include<stdio.h>

int main()
{
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    srand(time(0));

    int basketX = 250;
    int eggX = rand() % 600;
    int eggY = 50;

    int score = 0;
    int lives = 3;
    int speed = 5;

    char text[50];

    while(lives > 0)
    {
        cleardevice();

        // Draw basket
        setcolor(YELLOW);
        rectangle(basketX, 440, basketX + 80, 460);

        // Draw egg
        setfillstyle(SOLID_FILL, WHITE);
        fillellipse(eggX, eggY, 10, 15);

        // Display score
        sprintf(text, "Score: %d", score);
        outtextxy(10, 10, text);

        // Display lives
        sprintf(text, "Lives: %d", lives);
        outtextxy(10, 30, text);

        // Basket movement
        if(kbhit())
        {
            char key = getch();

            if(key == 'a' || key == 'A')
                basketX -= 25;

            if(key == 'd' || key == 'D')
                basketX += 25;
        }

        // Prevent basket going outside screen
        if(basketX < 0)
            basketX = 0;

        if(basketX > 560)
            basketX = 560;

        // Move egg downward
        eggY += speed;

        // Catch egg
        if(eggY >= 430 &&
           eggX >= basketX &&
           eggX <= basketX + 80)
        {
            score++;

            // Increase speed every 5 points
            if(score % 5 == 0)
                speed++;

            eggY = 50;
            eggX = rand() % 600;
        }

        // Missed egg
        if(eggY > 480)
        {
            lives--;
            eggY = 50;
            eggX = rand() % 600;
        }

        delay(30);
    }

    // Game Over screen
    cleardevice();
    settextstyle(3, 0, 4);
    outtextxy(200, 200, "GAME OVER");

    sprintf(text, "Final Score: %d", score);
    outtextxy(200, 250, text);

    getch();
    closegraph();

    return 0;
}
