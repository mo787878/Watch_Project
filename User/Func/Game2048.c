#include "Game2048.h"

#include <stddef.h>

static uint32_t Game2048_Random(
    game2048_t *game)
{
    uint32_t value = game->random_state;

    value ^= value << 13;
    value ^= value >> 17;
    value ^= value << 5;

    game->random_state = value;
    return value;
}

static bool Game2048_SpawnTile(
    game2048_t *game)
{
    uint8_t empty_count = 0U;
    uint8_t target;
    uint16_t new_value;
    uint8_t row;
    uint8_t column;

    for (row = 0U; row < GAME2048_SIZE; row++)
    {
        for (column = 0U;
             column < GAME2048_SIZE;
             column++)
        {
            if (game->board[row][column] == 0U)
            {
                empty_count++;
            }
        }
    }

    if (empty_count == 0U)
    {
        return false;
    }

    target = (uint8_t)(Game2048_Random(game) % empty_count);

    new_value =
        (Game2048_Random(game) % 10U == 0U)
            ? 4U
            : 2U;

    for (row = 0U; row < GAME2048_SIZE; row++)
    {
        for (column = 0U;
             column < GAME2048_SIZE;
             column++)
        {
            if (game->board[row][column] == 0U)
            {
                if (target == 0U)
                {
                    game->board[row][column] =
                        new_value;
                    return true;
                }

                target--;
            }
        }
    }

    return false;
}

static bool Game2048_HasEmptyCell(
    const game2048_t *game)
{
    uint8_t row;
    uint8_t column;

    for (row = 0U; row < GAME2048_SIZE; row++)
    {
        for (column = 0U;
             column < GAME2048_SIZE;
             column++)
        {
            if (game->board[row][column] == 0U)
            {
                return true;
            }
        }
    }

    return false;
}

static bool Game2048_HasPossibleMerge(
    const game2048_t *game)
{
    uint8_t row;
    uint8_t column;

    for (row = 0U; row < GAME2048_SIZE; row++)
    {
        for (column = 0U;
             column < GAME2048_SIZE;
             column++)
        {
            if (column + 1U < GAME2048_SIZE &&
                game->board[row][column] ==
                    game->board[row][column + 1U])
            {
                return true;
            }

            if (row + 1U < GAME2048_SIZE &&
                game->board[row][column] ==
                    game->board[row + 1U][column])
            {
                return true;
            }
        }
    }

    return false;
}

static void Game2048_ReadLine(
    const game2048_t *game,
    game2048_move_t move,
    uint8_t line_index,
    uint16_t line[GAME2048_SIZE])
{
    uint8_t index;

    for (index = 0U; index < GAME2048_SIZE; index++)
    {
        switch (move)
        {
        case GAME2048_LEFT:
            line[index] =
                game->board[line_index][index];
            break;

        case GAME2048_RIGHT:
            line[index] =
                game->board[line_index]
                           [GAME2048_SIZE - 1U -
                            index];
            break;

        case GAME2048_UP:
            line[index] =
                game->board[index][line_index];
            break;

        case GAME2048_DOWN:
            line[index] =
                game->board[GAME2048_SIZE - 1U -
                            index]
                           [line_index];
            break;

        default:
            line[index] = 0U;
            break;
        }
    }
}

static void Game2048_WriteLine(
    game2048_t *game,
    game2048_move_t move,
    uint8_t line_index,
    const uint16_t line[GAME2048_SIZE])
{
    uint8_t index;

    for (index = 0U; index < GAME2048_SIZE; index++)
    {
        switch (move)
        {
        case GAME2048_LEFT:
            game->board[line_index][index] =
                line[index];
            break;

        case GAME2048_RIGHT:
            game->board[line_index]
                       [GAME2048_SIZE - 1U -
                        index] =
                line[index];
            break;

        case GAME2048_UP:
            game->board[index][line_index] =
                line[index];
            break;

        case GAME2048_DOWN:
            game->board[GAME2048_SIZE - 1U -
                        index]
                       [line_index] =
                line[index];
            break;

        default:
            break;
        }
    }
}

static bool Game2048_SlideLine(
    game2048_t *game,
    const uint16_t source[GAME2048_SIZE],
    uint16_t destination[GAME2048_SIZE])
{
    uint16_t compact[GAME2048_SIZE] = {0};
    uint8_t compact_count = 0U;
    uint8_t source_index;
    uint8_t output_index = 0U;
    uint8_t index;
    uint16_t merged_value;
    bool changed = false;

    for (source_index = 0U;
         source_index < GAME2048_SIZE;
         source_index++)
    {
        if (source[source_index] != 0U)
        {
            compact[compact_count++] =
                source[source_index];
        }
    }

    for (index = 0U;
         index < GAME2048_SIZE;
         index++)
    {
        destination[index] = 0U;
    }

    source_index = 0U;

    while (source_index < compact_count)
    {
        if (source_index + 1U < compact_count &&
            compact[source_index] ==
                compact[source_index + 1U])
        {
            merged_value =
                (uint16_t)(compact[source_index] * 2U);

            destination[output_index++] =
                merged_value;

            if (game->score >
                UINT32_MAX - merged_value)
            {
                game->score = UINT32_MAX;
            }
            else
            {
                game->score += merged_value;
            }

            if (merged_value >= 2048U)
            {
                game->won = true;
            }

            source_index += 2U;
        }
        else
        {
            destination[output_index++] =
                compact[source_index];

            source_index++;
        }
    }

    for (index = 0U; index < GAME2048_SIZE; index++)
    {
        if (destination[index] != source[index])
        {
            changed = true;
            break;
        }
    }

    return changed;
}

void Game2048_Init(
    game2048_t *game,
    uint32_t seed)
{
    uint8_t row;
    uint8_t column;

    if (game == NULL)
    {
        return;
    }

    for (row = 0U; row < GAME2048_SIZE; row++)
    {
        for (column = 0U;
             column < GAME2048_SIZE;
             column++)
        {
            game->board[row][column] = 0U;
        }
    }

    game->score = 0U;
    game->random_state =
        seed == 0U ? 0x20482048U : seed;
    game->game_over = false;
    game->won = false;

    Game2048_SpawnTile(game);
    Game2048_SpawnTile(game);

    game->game_over =
        !Game2048_HasEmptyCell(game) &&
        !Game2048_HasPossibleMerge(game);
}

void Game2048_Restart(
    game2048_t *game,
    uint32_t seed)
{
    Game2048_Init(game, seed);
}

bool Game2048_Move(
    game2048_t *game,
    game2048_move_t move)
{
    uint8_t line_index;
    uint16_t source[GAME2048_SIZE];
    uint16_t destination[GAME2048_SIZE];
    bool moved = false;

    if (game == NULL ||
        game->game_over ||
        (move != GAME2048_LEFT &&
         move != GAME2048_RIGHT &&
         move != GAME2048_UP &&
         move != GAME2048_DOWN))
    {
        return false;
    }

    for (line_index = 0U;
         line_index < GAME2048_SIZE;
         line_index++)
    {
        Game2048_ReadLine(
            game,
            move,
            line_index,
            source);

        if (Game2048_SlideLine(
                game,
                source,
                destination))
        {
            moved = true;
        }

        Game2048_WriteLine(
            game,
            move,
            line_index,
            destination);
    }

    if (!moved)
    {
        return false;
    }

    Game2048_SpawnTile(game);

    game->game_over =
        !Game2048_HasEmptyCell(game) &&
        !Game2048_HasPossibleMerge(game);

    return true;
}

uint16_t Game2048_GetCell(
    const game2048_t *game,
    uint8_t row,
    uint8_t column)
{
    if (game == NULL ||
        row >= GAME2048_SIZE ||
        column >= GAME2048_SIZE)
    {
        return 0U;
    }

    return game->board[row][column];
}

uint32_t Game2048_GetScore(
    const game2048_t *game)
{
    if (game == NULL)
    {
        return 0U;
    }

    return game->score;
}

bool Game2048_IsGameOver(
    const game2048_t *game)
{
    if (game == NULL)
    {
        return true;
    }

    return game->game_over;
}

bool Game2048_IsWon(
    const game2048_t *game)
{
    if (game == NULL)
    {
        return false;
    }

    return game->won;
}