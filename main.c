#include <raylib.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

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
    Vector2 poisition;
} Mino;

typedef struct {
    Vector2 position;
    PieceType type;
    Mino minos[4];
    Color color;
} Tetrominoe;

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

Tetrominoe CreateTetrominoe() {
    Tetrominoe tetrimino;
    tetrimino.position.x = (float) COLS / 2;
    tetrimino.position.y = 0;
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
    bool IsTetrominoLocked = false;
    enum PieceType bag[7] = {PIECE_I, PIECE_O, PIECE_T, PIECE_S, PIECE_Z, PIECE_J, PIECE_L};
    int bagSize = sizeof(bag) / sizeof(PieceType);
    int PiecesLeft = 0;
    const Vector2 CoordsTable[8][4] = {
        { {0, 0}, {0, 0}, {0, 0}, {0, 0} },
        { {0, 0}, {0, 0}, {0, 0}, {0, 0} },
    };

    while(!WindowShouldClose()) {

        if(!PiecesLeft) {
            ShufflePieces(bag, bagSize);
            PiecesLeft = bagSize;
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
        EndDrawing();
    };
    CloseWindow();
    return 0;
}

