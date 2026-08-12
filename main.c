#include <raylib.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define ROWS 20
#define COLS 10

typedef struct {
    int grid[ROWS][COLS];
    int score;
} GameState;

typedef enum PieceType {
    PIECE_EMPTY,
    PIECE_I,
    PIECE_O,
    PIECE_T,
    PIECE_S,
    PIECE_Z,
    PIECE_J,
    PIECE_L
} PieceType;

typedef struct {
    Vector2 position;
} Mino;

typedef struct {
    Vector2 position;
    PieceType type;
    int rotationIndex;
    Color color;
} Tetrominoe;

// const Vector2 CoordsTable[8][4] = {
//     { {0, 0}, {0, 0}, {0, 0}, {0, 0} },
//     { {0, 1}, {1, 1}, {2, 1}, {3, 1} },
//     { {1, 0}, {0, 1}, {1, 1}, {2, 1} },
//     { {1, 0}, {2, 0}, {0, 1}, {1, 1} },
//     { {1, 0}, {2, 0}, {0, 1}, {1, 1} },
//     { {0, 0}, {1, 0}, {1, 1}, {2, 1} },
//     { {0, 0}, {0, 1}, {1, 1}, {2, 1} },
//     { {2, 0}, {0, 1}, {1, 1}, {2, 1} }
// };

const uint16_t CoordsTable[8][4] = {
    { 0b0, 0b0, 0b0, 0b0 }, //EMPTY
    { 0b0000111100000000, 0b0010001000100010, 0b0000000011110000, 0b0100010001000100 }, //I
    { 0b0000011001100000, 0b0000011001100000, 0b0000011001100000, 0b0000011001100000 }, //O
    { 0b0000010011100000, 0b0000010001100100, 0b0000000011100100, 0b0000010011000100 }, //T
    { 0b0000011011000000, 0b0000010001100010, 0b0000000001101100, 0b0000100011000100 }, //S
    { 0b0000110001100000, 0b0000001001100100, 0b0000000011000110, 0b0000010011001000 }, //Z
    { 0b0000100011100000, 0b0000011001000100, 0b0000000011100010, 0b0000010001001100 }, //J
    { 0b0000001011100000, 0b0000010001000110, 0b0000000011101000, 0b0000110001000100 }  //L
};

const Color ColorTable[8] = {
    BLACK,
    SKYBLUE,
    YELLOW,
    PURPLE,
    GREEN,
    RED,
    BLUE,
    ORANGE
};

void ShufflePieces(enum PieceType* bag, int bagSize) {
    int i = bagSize - 1;
    while(i > 0) {
        int RandomIndex = rand() % (i + 1);
        enum PieceType placeHolder = bag[i];
        bag[i] = bag[RandomIndex];
        bag[RandomIndex] = placeHolder;
        i--;
    }
}

Tetrominoe CreateTetrominoe(PieceType pieceType) {
    Tetrominoe tetrimino;
    tetrimino.position.x = (float) COLS / 2;
    tetrimino.position.y = 0;
    tetrimino.type = pieceType;
    tetrimino.rotationIndex = 0;
    tetrimino.color = ColorTable[pieceType];
    return tetrimino;
}

void MovePieceDown(Tetrominoe* tetrimino, float tileSize) {
    tetrimino->position.y++;
}

int main() {
    InitWindow(0, 0, "tetris");
    SetTargetFPS(60);

    srand(time(NULL));
    const int screenWidth = GetScreenWidth();
    const int screenHeight = GetScreenHeight();
    const float tileSize = ((float) screenHeight) / ROWS;
    const float gridWidth = COLS * tileSize;
    const float gridHeight = ROWS * tileSize;
    const float startPosX = (screenWidth - gridWidth) / 2;
    const int fallInterval = 30;
    int fallTimer = 0;
    GameState gameState;
    bool IsTetrominoLocked = true;
    enum PieceType bag[7] = {PIECE_I, PIECE_O, PIECE_T, PIECE_S, PIECE_Z, PIECE_J, PIECE_L};
    int bagSize = sizeof(bag) / sizeof(PieceType);
    int PiecesLeft = 0;
    Tetrominoe tetrimino;

    memset(gameState.grid, 0, sizeof(gameState.grid));
    gameState.score = 0;

    while(!WindowShouldClose()) {
        if(!PiecesLeft) {
            ShufflePieces(bag, bagSize);
            PiecesLeft = bagSize;
        }

        if(IsTetrominoLocked) {
            tetrimino = CreateTetrominoe(bag[PiecesLeft - 1]);
            PiecesLeft--;
            IsTetrominoLocked = false;
        } else {
            if(++fallTimer >= fallInterval) {
                fallTimer = 0;
                MovePieceDown(&tetrimino, tileSize);
            }
        }

        BeginDrawing();
        ClearBackground(DARKGRAY);
        for(int i = 0; i < ROWS; i++) {
            DrawLine(startPosX, i * tileSize, startPosX + gridWidth, i * tileSize, RAYWHITE);
            for(int j = 0; j < COLS; j++) {
                Rectangle rect;
                DrawRectangleV(
                    (Vector2){startPosX + j * tileSize, i * tileSize},
                    (Vector2){tileSize, tileSize},
                    BLACK);
                DrawLine(startPosX + j * tileSize, 0, startPosX + j * tileSize, gridHeight, RAYWHITE);
            }
        }

        for(int i = 0; i < 16; i++) {
            if(CoordsTable[tetrimino.type][tetrimino.rotationIndex] & (1 << i)) {
                int row = i / 4;
                int col = i % 4;
                gameState.grid[row][col] = tetrimino.type;
                tetrimino.position.x += col;
                tetrimino.position.y += row;
            }
        }

        for(int i = 0; i < ROWS; i++) {
            for(int j = 0; j < COLS; j++) {
                DrawRectangleV(
                    (Vector2){startPosX + j * tileSize, i * tileSize},
                    (Vector2){tileSize, tileSize},
                    ColorTable[gameState.grid[i][j]]
                );
            }
        }
        EndDrawing();
    };
    CloseWindow();
    return 0;
}

