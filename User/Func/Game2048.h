#ifndef GAME2048_H
#define GAME2048_H

#include <stdbool.h>
#include <stdint.h>

#define GAME2048_SIZE 4U

typedef enum
{
    GAME2048_LEFT = 0,
    GAME2048_RIGHT,
    GAME2048_UP,
    GAME2048_DOWN
} game2048_move_t;

typedef struct
{
    uint16_t board[GAME2048_SIZE][GAME2048_SIZE];
    uint32_t score;
    uint32_t random_state;
    bool game_over;
    bool won;
} game2048_t;

void Game2048_Init(
    game2048_t *game,
    uint32_t seed);

void Game2048_Restart(
    game2048_t *game,
    uint32_t seed);

bool Game2048_Move(
    game2048_t *game,
    game2048_move_t move);

uint16_t Game2048_GetCell(
    const game2048_t *game,
    uint8_t row,
    uint8_t column);

uint32_t Game2048_GetScore(
    const game2048_t *game);

bool Game2048_IsGameOver(
    const game2048_t *game);

bool Game2048_IsWon(
    const game2048_t *game);

#endif