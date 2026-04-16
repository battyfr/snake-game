#include <graphics.h>
#include <conio.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <vector>

using namespace std;

// Game variables
int lengthmax;
int x1, y1;
char direc, last;
bool playing, eaten;
int fruitx, fruity;
vector<int> snakex, snakey;
int score1;
char score[50];

// Function declarations
void fruit();
void graphic();
void move();
void start();
void update();
void resetGame();
bool gameOver();

int main() {
    bool wantToPlay = true;
    
    while (wantToPlay) {
        resetGame();
        start();
        
        while (playing) {
            update();
            
            // Wall collision
            if (x1 < 0 || x1 >= 350 || y1 < 10 || y1 >= 350) {
                playing = false;
            }
            
            // Self collision
            for (int i = 1; i < snakex.size(); i++) {
                if (x1 == snakex[i] && y1 == snakey[i]) {
                    playing = false;
                    break;
                }
            }
        }
        
        wantToPlay = gameOver();
    }
    
    closegraph();
    return 0;
}

void resetGame() {
    lengthmax = 2;
    x1 = 30;
    y1 = 170;
    direc = 'd';
    last = 'd';
    playing = true;
    eaten = false;
    score1 = 0;
    
    snakex.clear();
    snakey.clear();
    
    for (int i = 0; i < lengthmax; i++) {
        snakex.push_back(x1 - (i + 1) * 10);
        snakey.push_back(y1);
    }
}

void start() {
    srand(time(NULL));
    initwindow(350, 350, "SnakeGame");

    // Score bar
    setcolor(GREEN);
    setfillstyle(SOLID_FILL, GREEN);
    rectangle(0, 0, 350, 10);
    floodfill(5, 5, GREEN);

    setcolor(WHITE);
    sprintf(score, "SCORE : %d", score1);
    outtextxy(10, 0, (char*)score);

    // Generate fruit
    bool valid;
    do {
        valid = true;
        fruitx = (rand() % 35) * 10;
        fruity = (rand() % 34) * 10 + 10;
        
        if (fruitx == x1 && fruity == y1) valid = false;
        for (int i = 0; i < snakex.size(); i++) {
            if (fruitx == snakex[i] && fruity == snakey[i]) {
                valid = false;
                break;
            }
        }
    } while (!valid);

    // Draw fruit
    setcolor(RED);
    setfillstyle(SOLID_FILL, RED);
    rectangle(fruitx, fruity, fruitx + 10, fruity + 10);
    floodfill(fruitx + 5, fruity + 5, RED);

    graphic();
}

void update() {
    delay(100);

    snakex.insert(snakex.begin(), x1);
    snakey.insert(snakey.begin(), y1);

    if (snakex.size() > lengthmax) {
        snakex.pop_back();
        snakey.pop_back();
    }

    fruit();
    move();
    graphic();
}

void move() {
    if (kbhit()) {
        int key = getch();
        if (key == 0 || key == 224) {  // Arrow keys
            key = getch();  // Get actual code
            if (key == 72 && last != 's') direc = 'w';   // Up
            else if (key == 80 && last != 'w') direc = 's'; // Down
            else if (key == 75 && last != 'd') direc = 'a'; // Left
            else if (key == 77 && last != 'a') direc = 'd'; // Right
        }
    }

    last = direc;

    if (direc == 's') y1 += 10;
    else if (direc == 'a') x1 -= 10;
    else if (direc == 'w') y1 -= 10;
    else if (direc == 'd') x1 += 10;
}

void graphic() {
    cleardevice();

    // Score bar
    setcolor(GREEN);
    setfillstyle(SOLID_FILL, GREEN);
    rectangle(0, 0, 350, 10);
    floodfill(5, 5, GREEN);

    setcolor(WHITE);
    sprintf(score, "SCORE : %d", score1);
    outtextxy(10, 0, (char*)score);

    // Fruit
    setcolor(RED);
    setfillstyle(SOLID_FILL, RED);
    rectangle(fruitx, fruity, fruitx + 10, fruity + 10);
    floodfill(fruitx + 5, fruity + 5, RED);

    // Snake body
    setcolor(WHITE);
    setfillstyle(SOLID_FILL, WHITE);
    for (int i = 0; i < snakex.size(); i++) {
        rectangle(snakex[i], snakey[i], snakex[i] + 10, snakey[i] + 10);
        floodfill(snakex[i] + 5, snakey[i] + 5, WHITE);
    }

    // Snake head
    rectangle(x1, y1, x1 + 10, y1 + 10);
    floodfill(x1 + 5, y1 + 5, WHITE);
}

void fruit() {
    if (x1 == fruitx && y1 == fruity) {
        eaten = true;
    }

    if (eaten) {
        eaten = false;
        lengthmax++;
        score1++;

        bool valid;
        do {
            valid = true;
            fruitx = (rand() % 35) * 10;
            fruity = (rand() % 34) * 10 + 10;
            
            if (fruitx == x1 && fruity == y1) valid = false;
            for (int i = 0; i < snakex.size(); i++) {
                if (fruitx == snakex[i] && fruity == snakey[i]) {
                    valid = false;
                    break;
                }
            }
        } while (!valid);

        setcolor(RED);
        setfillstyle(SOLID_FILL, RED);
        rectangle(fruitx, fruity, fruitx + 10, fruity + 10);
        floodfill(fruitx + 5, fruity + 5, RED);
    }
}

bool gameOver() {
    cleardevice();
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    
    setcolor(RED);
    outtextxy(90, 100, (char*)"GAME OVER!");
    
    setcolor(WHITE);
    sprintf(score, "Final Score : %d", score1);
    outtextxy(80, 140, (char*)score);
    
    setcolor(YELLOW);
    outtextxy(40, 190, (char*)"Press [R] to Restart");
    outtextxy(50, 220, (char*)"Press [ESC] to Quit");
    
    while (true) {
        if (kbhit()) {
            int key = getch();
            if (key == 'r' || key == 'R') {
                closegraph();
                return true;   // Restart
            }
            else if (key == 27) {  // ESC
                return false;  // Quit
            }
        }
        delay(50);
    }
}
