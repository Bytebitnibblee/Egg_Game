// ===========================================================
// EGG CATCH GAME
// Made with Dev-C++ and graphics.h (BGI / WinBGIm)
//
// Controls:
//   A or LEFT  Arrow = move basket left
//   D or RIGHT Arrow = move basket right
//   P                = pause / resume
//   R                = restart  (on game over screen)
//   ESC              = go back to menu
// ===========================================================

#include <graphics.h>
#include <conio.h>
#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <windows.h>   // needed for Beep()

// -----------------------------------------------------------
// CONSTANTS  (easy to tweak if you want to experiment)
// -----------------------------------------------------------
#define SW  640    // screen width
#define SH  480    // screen height

#define BASKET_W  90    // basket width
#define BASKET_Y  415   // basket top edge (y position)
#define BASKET_SPD 22   // how far basket moves per key press

#define EGG_RX  12      // egg horizontal radius
#define EGG_RY  16      // egg vertical radius

#define MAX_EGGS  5     // max eggs allowed on screen at once

// Egg type codes
#define NORMAL  0
#define GOLDEN  1
#define ROTTEN  2

// Game state codes
#define MENU     0
#define PLAYING  1
#define PAUSED   2
#define GAMEOVER 3

// -----------------------------------------------------------
// EGG STRUCTURE
// One struct holds all info about a single egg on screen.
// -----------------------------------------------------------
struct Egg {
    int x, y;      // position of the egg centre
    int speed;     // how fast it falls (pixels per frame)
    int type;      // NORMAL, GOLDEN, or ROTTEN
    int active;    // 1 = on screen,  0 = not in use
};

// -----------------------------------------------------------
// GLOBAL VARIABLES
// Using globals keeps the code simple and beginner-friendly.
// -----------------------------------------------------------
int basketX   = SW / 2 - BASKET_W / 2;  // basket left edge
int score     = 0;
int lives     = 3;
int highScore = 0;
int baseSpeed = 3;     // egg fall speed (increases over time)
int state     = MENU;  // current game state

Egg eggs[MAX_EGGS];    // array of eggs

// -----------------------------------------------------------
// FUNCTION: spawnEgg
// Sets up one egg at the top of the screen (random position).
// -----------------------------------------------------------
void spawnEgg(int i)
{
    eggs[i].x      = EGG_RX + rand() % (SW - 2 * EGG_RX);
    eggs[i].y      = -EGG_RY;                  // just above screen
    eggs[i].speed  = baseSpeed + rand() % 3;   // slight speed variation
    eggs[i].active = 1;

    // Egg type: 10% golden, 10% rotten, 80% normal
    int r = rand() % 10;
    if      (r == 0) eggs[i].type = GOLDEN;
    else if (r == 1) eggs[i].type = ROTTEN;
    else             eggs[i].type = NORMAL;
}

// -----------------------------------------------------------
// FUNCTION: resetGame
// Called at game start and when player presses R to restart.
// -----------------------------------------------------------
void resetGame()
{
    basketX   = SW / 2 - BASKET_W / 2;
    score     = 0;
    lives     = 3;
    baseSpeed = 3;
    state     = PLAYING;

    // Mark all eggs inactive, then spawn the first one
    for (int i = 0; i < MAX_EGGS; i++)
        eggs[i].active = 0;

    spawnEgg(0);
}

// -----------------------------------------------------------
// FUNCTION: drawBackground
// Draws sky (two blue bands) + green ground + two clouds.
// -----------------------------------------------------------
void drawBackground()
{
    // Top half of sky: dark blue
    setfillstyle(SOLID_FILL, BLUE);
    bar(0, 0, SW, SH / 2);

    // Bottom half of sky: lighter blue
    setfillstyle(SOLID_FILL, CYAN);
    bar(0, SH / 2, SW, BASKET_Y);

    // Green ground strip at the bottom
    setfillstyle(SOLID_FILL, GREEN);
    bar(0, BASKET_Y + 35, SW, SH);

    // Ground dividing line
    setcolor(LIGHTGREEN);
    line(0, BASKET_Y + 35, SW, BASKET_Y + 35);

    // Cloud 1 (made of three overlapping white ellipses)
    setfillstyle(SOLID_FILL, WHITE);
    setcolor(WHITE);
    fillellipse(110, 70, 35, 18);
    fillellipse(140, 60, 28, 16);
    fillellipse(82,  65, 22, 14);

    // Cloud 2
    fillellipse(460, 90, 40, 18);
    fillellipse(490, 78, 30, 15);
    fillellipse(435, 85, 25, 14);
}

// -----------------------------------------------------------
// FUNCTION: drawBasket
// Draws a simple trapezoid basket with a yellow rim.
// -----------------------------------------------------------
void drawBasket()
{
    // Basket body (brown trapezoid shape)
    // We list 4 corner points and use fillpoly to fill them
    int pts[8] = {
        basketX,            BASKET_Y,           // top-left
        basketX + BASKET_W, BASKET_Y,           // top-right
        basketX + BASKET_W - 6, BASKET_Y + 30, // bottom-right (slightly narrower)
        basketX + 6,        BASKET_Y + 30       // bottom-left  (slightly narrower)
    };
    setfillstyle(SOLID_FILL, BROWN);
    setcolor(BROWN);
    fillpoly(4, pts);

    // Two horizontal lines to show wicker texture
    setcolor(DARKGRAY);
    line(basketX + 3,  BASKET_Y + 10, basketX + BASKET_W - 3,  BASKET_Y + 10);
    line(basketX + 5,  BASKET_Y + 20, basketX + BASKET_W - 5,  BASKET_Y + 20);

    // Yellow rim across the top of the basket
    setcolor(YELLOW);
    setlinestyle(SOLID_LINE, 0, 3);   // thick line
    line(basketX, BASKET_Y, basketX + BASKET_W, BASKET_Y);
    setlinestyle(SOLID_LINE, 0, 1);   // reset to normal thickness
}

// -----------------------------------------------------------
// FUNCTION: drawEgg
// Draws a single egg based on its type.
//   Normal = white egg with small shine spot
//   Golden = yellow egg (bonus points)
//   Rotten = dark gray egg with red X
// -----------------------------------------------------------
void drawEgg(int i)
{
    if (!eggs[i].active) return;

    // Choose colour based on type
    int col = WHITE;
    if (eggs[i].type == GOLDEN) col = YELLOW;
    if (eggs[i].type == ROTTEN) col = DARKGRAY;

    // Draw filled egg shape
    setfillstyle(SOLID_FILL, col);
    setcolor(LIGHTGRAY);
    fillellipse(eggs[i].x, eggs[i].y, EGG_RX, EGG_RY);

    // Shine spot on normal and golden eggs
    if (eggs[i].type != ROTTEN) {
        setfillstyle(SOLID_FILL, WHITE);
        setcolor(WHITE);
        fillellipse(eggs[i].x - 4, eggs[i].y - 5, 3, 4);
    }

    // Red X on rotten egg
    if (eggs[i].type == ROTTEN) {
        setcolor(RED);
        outtextxy(eggs[i].x - 4, eggs[i].y - 5, "X");
    }

    // Star symbol on golden egg
    if (eggs[i].type == GOLDEN) {
        setcolor(RED);
        outtextxy(eggs[i].x - 4, eggs[i].y - 5, "*");
    }
}

// -----------------------------------------------------------
// FUNCTION: drawHUD
// HUD = Heads-Up Display (the info shown during gameplay).
// Shows score, high score, lives, and level.
// -----------------------------------------------------------
void drawHUD()
{
    char buf[50];

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);

    // Score (top-left)
    setcolor(WHITE);
    sprintf(buf, "Score: %d", score);
    outtextxy(10, 8, buf);

    // High score (below score)
    sprintf(buf, "Best: %d", highScore);
    outtextxy(10, 24, buf);

    // Level indicator (top-centre)
    setcolor(CYAN);
    sprintf(buf, "Lv %d", (score / 5) + 1);
    outtextxy(SW / 2 - 15, 8, buf);

    // Lives as red heart symbols (top-right)
    setcolor(WHITE);
    outtextxy(SW - 120, 8, "Lives:");
    setcolor(RED);
    for (int i = 0; i < lives; i++)
        outtextxy(SW - 55 + i * 18, 8, "\x03");  // ASCII 3 = heart symbol
}

// -----------------------------------------------------------
// FUNCTION: drawMenu
// The start screen shown when the game first opens.
// -----------------------------------------------------------
void drawMenu()
{
    cleardevice();

    // Blue background
    setfillstyle(SOLID_FILL, BLUE);
    bar(0, 0, SW, SH);

    // Title box
    setfillstyle(SOLID_FILL, DARKGRAY);
    setcolor(YELLOW);
    bar(120, 90, 520, 185);
    rectangle(120, 90, 520, 185);

    settextstyle(BOLD_FONT, HORIZ_DIR, 4);
    setcolor(YELLOW);
    outtextxy(160, 110, "EGG  CATCH !");

    // Egg legend
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);

    // Normal egg sample
    setfillstyle(SOLID_FILL, WHITE);
    setcolor(LIGHTGRAY);
    fillellipse(160, 280, EGG_RX, EGG_RY);
    setcolor(WHITE);
    outtextxy(140, 305, "Normal");
    outtextxy(135, 320, "+1 point");

    // Golden egg sample
    setfillstyle(SOLID_FILL, YELLOW);
    setcolor(BROWN);
    fillellipse(320, 280, EGG_RX, EGG_RY);
    setcolor(RED);
    outtextxy(315, 273, "*");
    setcolor(YELLOW);
    outtextxy(300, 305, "Golden");
    outtextxy(295, 320, "+3 points");

    // Rotten egg sample
    setfillstyle(SOLID_FILL, DARKGRAY);
    setcolor(GREEN);
    fillellipse(480, 280, EGG_RX, EGG_RY);
    setcolor(RED);
    outtextxy(475, 273, "X");
    outtextxy(463, 305, "Rotten");
    outtextxy(458, 320, "-1 life");

    // Instructions
    setcolor(WHITE);
    outtextxy(190, 370, "ENTER  =  Start Game");
    outtextxy(190, 395, "  I    =  Instructions");

    // High score
    char buf[40];
    setcolor(CYAN);
    sprintf(buf, "High Score: %d", highScore);
    outtextxy(230, 440, buf);
}

// -----------------------------------------------------------
// FUNCTION: drawInstructions
// A simple how-to-play screen.
// -----------------------------------------------------------
void drawInstructions()
{
    cleardevice();

    setfillstyle(SOLID_FILL, DARKGRAY);
    bar(0, 0, SW, SH);

    settextstyle(BOLD_FONT, HORIZ_DIR, 3);
    setcolor(YELLOW);
    outtextxy(190, 20, "HOW TO PLAY");

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    setcolor(WHITE);

    outtextxy(60, 90,  "A / LEFT  Arrow  =  Move basket left");
    outtextxy(60, 115, "D / RIGHT Arrow  =  Move basket right");
    outtextxy(60, 140, "P                =  Pause / Resume");
    outtextxy(60, 165, "ESC              =  Back to menu");

    outtextxy(60, 210, "Catch normal eggs  = +1 point");
    setcolor(YELLOW);
    outtextxy(60, 235, "Catch golden eggs  = +3 points  (rare!)");
    setcolor(LIGHTRED);
    outtextxy(60, 260, "Catch rotten eggs  = -1 life   (avoid!)");
    setcolor(WHITE);
    outtextxy(60, 285, "Miss  normal/golden = -1 life");
    outtextxy(60, 310, "Miss  rotten egg   = no penalty");

    outtextxy(60, 355, "Speed and number of eggs increase");
    outtextxy(60, 375, "every 5 points.  You have 3 lives.");

    setcolor(GREEN);
    outtextxy(210, 440, "Press any key to go back");
}

// -----------------------------------------------------------
// FUNCTION: drawPauseOverlay
// A small box shown on top of the game when paused.
// -----------------------------------------------------------
void drawPauseOverlay()
{
    setfillstyle(SOLID_FILL, BLACK);
    setcolor(YELLOW);
    bar(205, 205, 435, 275);
    rectangle(205, 205, 435, 275);

    settextstyle(BOLD_FONT, HORIZ_DIR, 3);
    setcolor(YELLOW);
    outtextxy(240, 215, "PAUSED");

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    setcolor(WHITE);
    outtextxy(215, 252, "Press P to continue");
}

// -----------------------------------------------------------
// FUNCTION: drawGameOver
// Shown on top of the frozen game scene when all lives lost.
// -----------------------------------------------------------
void drawGameOver()
{
    // Dark box overlay
    setfillstyle(SOLID_FILL, BLACK);
    setcolor(RED);
    bar(110, 150, 530, 350);
    rectangle(110, 150, 530, 350);

    settextstyle(BOLD_FONT, HORIZ_DIR, 5);
    setcolor(RED);
    outtextxy(155, 165, "GAME OVER");

    char buf[50];
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    setcolor(WHITE);
    sprintf(buf, "Score : %d", score);
    outtextxy(215, 245, buf);

    if (score >= highScore && score > 0) {
        setcolor(YELLOW);
        outtextxy(165, 278, "** NEW HIGH SCORE! **");
    } else {
        setcolor(CYAN);
        sprintf(buf, "Best  : %d", highScore);
        outtextxy(215, 278, buf);
    }

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    setcolor(LIGHTGRAY);
    outtextxy(165, 325, "R = Restart        ESC = Menu");
}

// -----------------------------------------------------------
// FUNCTION: handleInput
// Reads keyboard input and updates state or basket position.
//
// HOW KEYBOARD MOVEMENT WORKS:
//   kbhit() returns 1 if a key has been pressed (non-blocking).
//   getch() reads that key as a number.
//   Arrow keys send TWO bytes: first is 0 or 224, second is
//   the specific key (75 = LEFT, 77 = RIGHT).
//   Regular keys like 'a', 'd' are single bytes.
//   We just add or subtract from basketX to move the basket.
// -----------------------------------------------------------
void handleInput()
{
    if (!kbhit()) return;   // no key pressed? skip

    int key = getch();

    // Arrow keys send a two-byte sequence
    if (key == 0 || key == 224) {
        int ext = getch();  // read second byte
        if (state == PLAYING) {
            if (ext == 75) basketX -= BASKET_SPD;  // LEFT arrow
            if (ext == 77) basketX += BASKET_SPD;  // RIGHT arrow
        }
        return;
    }

    // Handle single-byte keys based on current game state
    if (state == MENU) {
        if (key == 13 || key == '\r') resetGame();          // ENTER = start
        if (key == 'i' || key == 'I') state = PLAYING - 1; // use a trick:
        // Actually show instructions:
        if (key == 'i' || key == 'I') { cleardevice(); drawInstructions(); getch(); }
    }
    else if (state == PLAYING) {
        if (key == 'a' || key == 'A') basketX -= BASKET_SPD;
        if (key == 'd' || key == 'D') basketX += BASKET_SPD;
        if (key == 'p' || key == 'P') state = PAUSED;
        if (key == 27)                state = MENU;    // ESC
    }
    else if (state == PAUSED) {
        if (key == 'p' || key == 'P') state = PLAYING;
        if (key == 27)                state = MENU;
    }
    else if (state == GAMEOVER) {
        if (key == 'r' || key == 'R') resetGame();
        if (key == 27)                state = MENU;
    }
}

// -----------------------------------------------------------
// FUNCTION: updateGame
// The main logic update called once per frame.
//
// HOW COLLISION DETECTION WORKS:
//   Each egg has a centre point (x, y).
//   The basket occupies x range: basketX  to  basketX+BASKET_W
//   and sits at height BASKET_Y.
//   An egg is "caught" if:
//     (1) its y is near the basket top (BASKET_Y to BASKET_Y+20)
//     (2) its x overlaps the basket width (with small tolerance)
//   This is called AABB (box vs box) collision in 1D on each axis.
//
// HOW SCORE AND LIVES ARE UPDATED:
//   Catching normal egg  -> score + 1
//   Catching golden egg  -> score + 3
//   Catching rotten egg  -> lives - 1
//   Missing normal/golden egg -> lives - 1
//   Missing rotten egg   -> no penalty (good to miss it)
//   Every 5 score points -> baseSpeed + 1 (game gets faster)
// -----------------------------------------------------------
void updateGame()
{
    // Keep basket inside screen boundaries
    if (basketX < 0)          basketX = 0;
    if (basketX > SW - BASKET_W) basketX = SW - BASKET_W;

    // Count how many eggs are active right now
    int activeCount = 0;
    for (int i = 0; i < MAX_EGGS; i++)
        if (eggs[i].active) activeCount++;

    // Decide how many eggs should be on screen based on score
    int needed = 1;
    if (score >= 5)  needed = 2;
    if (score >= 10) needed = 3;
    if (score >= 20) needed = 4;
    if (score >= 30) needed = 5;

    // Spawn more eggs if we are below the needed count
    for (int i = 0; i < MAX_EGGS && activeCount < needed; i++) {
        if (!eggs[i].active) {
            spawnEgg(i);
            activeCount++;
        }
    }

    // Move each egg downward and check if caught or missed
    for (int i = 0; i < MAX_EGGS; i++) {
        if (!eggs[i].active) continue;

        eggs[i].y += eggs[i].speed;  // move egg down by its speed

        // --- COLLISION CHECK ---
        // Is the egg at basket height AND horizontally overlapping?
        int withinHeight = (eggs[i].y >= BASKET_Y && eggs[i].y <= BASKET_Y + 20);
        int withinWidth  = (eggs[i].x + EGG_RX >= basketX &&
                            eggs[i].x - EGG_RX <= basketX + BASKET_W);

        if (withinHeight && withinWidth) {
            // EGG CAUGHT
            if (eggs[i].type == GOLDEN) {
                score += 3;
                Beep(1200, 100);  // high beep for golden
            } else if (eggs[i].type == ROTTEN) {
                lives--;
                Beep(200, 300);   // low buzz for rotten
            } else {
                score += 1;
                Beep(880, 80);    // normal catch beep
            }

            eggs[i].active = 0;

            // Increase speed every 5 points (max speed = 10)
            baseSpeed = 3 + score / 5;
            if (baseSpeed > 10) baseSpeed = 10;
        }

        // EGG MISSED (fell off the bottom of the screen)
        else if (eggs[i].y - EGG_RY > SH) {
            if (eggs[i].type != ROTTEN) {
                lives--;          // losing a good egg costs a life
                Beep(300, 200);
            }
            // Rotten egg missed = no penalty
            eggs[i].active = 0;
        }
    }

    // Update high score live during gameplay
    if (score > highScore) highScore = score;

    // No lives left = game over
    if (lives <= 0) {
        lives = 0;
        state = GAMEOVER;
        Beep(150, 700);
    }
}

// -----------------------------------------------------------
// MAIN FUNCTION
// Sets up graphics and runs the main game loop.
// -----------------------------------------------------------
int main()
{
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");    // open the graphics window

    srand((unsigned)time(0));   // seed random number generator

    // Mark all eggs as inactive at startup
    for (int i = 0; i < MAX_EGGS; i++)
        eggs[i].active = 0;

    // Main loop: runs every frame until user closes the window
    while (1) {

        handleInput();   // check keys

        if (state == PLAYING)
            updateGame();    // move eggs, check collisions

        // --- DRAW THE CURRENT FRAME ---
        cleardevice();

        if (state == MENU) {
            drawMenu();
        }
        else {
            // Game scene (used for PLAYING, PAUSED, GAMEOVER)
            drawBackground();
            for (int i = 0; i < MAX_EGGS; i++)
                drawEgg(i);
            drawBasket();
            drawHUD();

            if (state == PAUSED)   drawPauseOverlay();
            if (state == GAMEOVER) drawGameOver();
        }

        delay(30);  // wait 30ms per frame (~33 fps)
    }

    closegraph();
    return 0;
}
