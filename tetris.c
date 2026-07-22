#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <raylib.h>
#include <stdint.h>
#include <stdio.h>

#define ROWS 25
#define COLS 15

typedef enum {red, blue, green, yellow, orange,} Colors;
Color colorMap[] = {RED, BLUE, GREEN, YELLOW, ORANGE};

typedef struct{
    bool active;
    Color color;
} Cell;

typedef struct{
    int x;
    int y;
} Position;

Cell board[ROWS][COLS];
Vector2 lookup[4] = {};

Vector2 Max(Vector2 block[4]){
    Vector2 result = {0, 0};

    for(int i = 0; i < 4; i++){
        result.x = block[i].x > result.x ? block[i].x : result.x;
        result.y = block[i].y > result.y ? block[i].y : result.y;
    }
    return result;
}

typedef struct{
    Vector2 blocks[4];
    Position position;
    Color color;
    Vector2 max;
} Tetromino;

bool gameOver = false;

char scoreText[100];
int score = 0;

int blockSize = 30;

bool isLocked = false;

bool shouldPause = false;

int keyCooldownA = 0;
int keyCooldownD = 0;
int keyCooldownS = 0;

int autoPieceMovement = 0;

Vector2 pieceA[4] = {{0, 0}, {1, 0}, {0, 1}, {1, 1}}; 
Vector2 pieceB[4] = {{0, 0}, {1, 0}, {0, 1}, {0, 2}}; 
Vector2 pieceC[4] = {{0, 0}, {0, 1}, {0, 2}, {0, 3}}; 
Vector2 pieceD[4] = {{0, 0}, {1, 0}, {2, 0}, {1, 1}}; 

bool canMovehorizontally(Tetromino* T, int direction){   
    int tempPosX;
    int tempPosY;
    for (int i = 0; i < 4; i++) {
        tempPosY = (*T).position.y + (*T).blocks[i].y;
        tempPosX = (*T).position.x + (*T).blocks[i].x + direction;
        if(board[tempPosY][tempPosX].active){
            return false;
        }
    }
    return true;
}

void controls(Tetromino* T){

    //lock the Tetromino if it hits the bottom of the board or if there's another piece underneath it.
    for(int i = 0; i < 4; i++){
        int posY = (*T).position.y + (*T).blocks[i].y;
        int posX = (*T).position.x + (*T).blocks[i].x;
        if(board[posY + 1][posX].active || posY + 1 >= ROWS){
            for(int i = 0; i < 4; i++){
                int x = (*T).position.x + (*T).blocks[i].x;
                int y = (*T).position.y + (*T).blocks[i].y;
                board[y][x].active = true;
                board[y][x].color = (*T).color;
            }
            isLocked = true;
            return;
        }
    }

    if(IsKeyDown(KEY_A) && keyCooldownA >= 20 && (*T).position.x > 0){
        if(canMovehorizontally(T, -1)){
            (*T).position.x--;
            keyCooldownA = 0;
        }
    }
    if(IsKeyDown(KEY_D) && keyCooldownD >= 20 && (*T).position.x < COLS - (*T).max.x){
        if(canMovehorizontally(T, 1)){
            (*T).position.x++;
            keyCooldownD = 0;
        }
    }
    if(IsKeyDown(KEY_S) && keyCooldownS >= 20 && (*T).position.y < ROWS - (*T).max.y){
        (*T).position.y++;
        keyCooldownS = 0;
    }

    //automatic downwards movement.
    if((*T).position.y < ROWS - (*T).max.y && !isLocked){
        autoPieceMovement++;
    }

    keyCooldownA++;
    keyCooldownD++;
    keyCooldownS++;

    if(autoPieceMovement == 10){
        autoPieceMovement = 0;
       (*T).position.y++;
    }
}


Tetromino createTetromino(){
    int pos = rand() % 4;
    int colorPos = rand() % 5;
    Vector2* tempBlock;
    switch (pos) {
        case 0: tempBlock = pieceA; break;
        case 1: tempBlock = pieceB; break;
        case 2: tempBlock = pieceC; break;
        case 3: tempBlock = pieceD; break;
    }
    Tetromino T = {
        .position= {COLS / 2, 0},
        .color = colorMap[colorPos],
    };
    for(int i = 0; i < 4; i++){
        T.blocks[i] = tempBlock[i];
        lookup[i] = tempBlock[i];
    }
    T.max.x = Max(T.blocks).x + 1,
    T.max.y = Max(T.blocks).y + 1;
    
    return T;
}

bool hasFullLines(){
    for(int j = ROWS - 1; j <= 0; j--){
        bool isLineFull = true;
        for(int i = 0; i < COLS; i++){
            if(!board[j][i].active){
                isLineFull = false; 
                break;
            }
        }
        if(isLineFull) return true;
    }
    return false;
}


void clearLine(){
    for(int j = ROWS - 1; j >= 0; j--){
        for(int i = 0; i < COLS; i++){
            if(!board[j][i].active){
                return;
            }
        }
        for(int i = 0; i < COLS; i++){
            board[j][i].active = false;
        }
    }
    shouldPause = true;
}

int main(){
    SetConfigFlags(FLAG_FULLSCREEN_MODE | FLAG_MSAA_4X_HINT);
    InitWindow(0, 0, "Tetris"); 
    SetTargetFPS(60);

    srand(time(NULL));

    const int screenWidth = GetScreenWidth();
    const int screenHeight = GetScreenHeight();

    int boardWidth = COLS * blockSize;
    int boardHeight = ROWS * blockSize;

    int boardOffsetX = (screenWidth - boardWidth) / 2;
    int boardOffsetY = (screenHeight - boardHeight) / 2;

    Tetromino T = createTetromino();

    while(!WindowShouldClose()){
        if(!isLocked){
            controls(&T);
        }else {
            clearLine();
            if(shouldPause){
                usleep(300000);
                shouldPause = false;
            }
            T = createTetromino();
            isLocked = false;
            int posX;
            for(int i = 0; i < 4; i++){
                posX = T.position.x + T.blocks[i].x;
                if(board[0][posX].active){
                    CloseWindow();
                }
            }
        }

        BeginDrawing();
        ClearBackground(BLACK);

        DrawRectangle(screenWidth / 4, 0, screenWidth / 2, screenHeight, RAYWHITE);

        for (int y = 0; y < ROWS; y++) {
            for (int x = 0; x < COLS; x++) {
                DrawRectangleLines(
                    boardOffsetX + x * blockSize,
                    boardOffsetY + y * blockSize,
                    blockSize,
                    blockSize,
                    BLACK
                );
            }
        }

        if(!isLocked){
            for(int i = 0; i < 4; i++){
                int x = T.position.x + T.blocks[i].x;
                int y = T.position.y + T.blocks[i].y;

                DrawRectangle(
                    boardOffsetX + x * blockSize,
                    boardOffsetY + y * blockSize,
                    blockSize,
                    blockSize,
                    T.color
                );
                DrawRectangleLines(
                    boardOffsetX + x * blockSize,
                    boardOffsetY + y * blockSize,
                    blockSize,
                    blockSize,
                    BLACK
                );
            }
        }

        for(int i = 0; i < COLS; i++){
            for(int j = 0; j < ROWS; j++){
                if(board[j][i].active){
                    DrawRectangle(
                        boardOffsetX + i * blockSize,
                        boardOffsetY + j * blockSize,
                        blockSize,
                        blockSize,
                        board[j][i].color
                    );
                    DrawRectangleLines(
                        boardOffsetX + i * blockSize,
                        boardOffsetY + j * blockSize,
                        blockSize,
                        blockSize,
                        BLACK
                    );

                }

            }
        }

        snprintf(scoreText, sizeof(scoreText), "score:%d", score);
            DrawText(scoreText, 10, 10, 56, DARKPURPLE);
            EndDrawing();

        }
        CloseWindow();
        return 0;
}

