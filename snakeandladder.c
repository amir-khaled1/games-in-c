#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#define LADDER_NUMBER 9
#define SNAKE_NUMBER 9
/*Snakes and Ladders is a most played board (10x10) game where players roll a dice to move along a numbered grid.
The goal is to reach the last square first. If a player lands on a ladder, they move ahead, but if they land on a snake, they slide back.

So, as the game is quite easy to understand we can easily code them using C language to create a Snake and Ladder Project.
The functionality of the code will be as follows:

Only two players play this game and take turns making moves alternately.
Random values can be generated using a dice to increase or decrease the value.
Points will be maintained using variables.
The game will end after any player attains 100 points.*/
// problem : how to know if the current cell is a snake head or a ladder foot
// problem : if we know it is a snake head (resp a ladder foot) how to know where the snake foot is (resp ladder head)
// solution : change the board into a matrix of cells
// each cell contain the snake head or tail

typedef struct
{
    struct cell *head;
    struct cell *tail;

} snake;
typedef struct
{
    struct cell *top;
    struct cell *bottom;
} ladder;
typedef struct cell
{
    int score;
    snake *snake;
    ladder *ladder;

} cell;

cell *score_to_cell(int score, cell board[10][10])
{
    int line, col;
    // // from a given score get the equivalent cell
    if (score % 10 != 0)
    {
        line = score / 10;
        if (line % 2 == 0)
        {
            col = score % 10 - 1;
        }
        else
        {
            col = 10 - score % 10;
        }
    }
    else
    {
        line = score / 10 - 1;
        if (line % 2 == 0)
        {
            col = 9;
        }
        else
        {
            col = 0;
        }
    }
    line = 9 - line;
    return &(board[line][col]);
}
void move_player(int *score, int dice_roll, cell board[10][10])
{
    *score = (*score) + dice_roll;
    cell *c = score_to_cell(*score, board);
    if (c->snake != NULL)
    {
        *score = c->snake->tail->score;
        printf("you landed on a snake head, you will be returned to cell number: %d\n", *score);
    }
    if (c->ladder != NULL)
    {
        *score = c->ladder->top->score;
        printf("you landed on a ladder, you will go up to the cell number: %d\n", *score);
    }
}
void player_turn(int player_number, int *score, cell board[10][10])
{

    // take player one input
    printf("(player %s)press enter to roll the dice\n", player_number == 1 ? "one" : "two");
    char c;
    scanf("%c", &c);
    // player one roll the dice
    int dice_roll = rand() % 6 + 1;
    printf("(player %s) got %d moves\n", player_number == 1 ? "one" : "two", dice_roll);
    printf("new square: %d", (*score) + dice_roll);
    // moving the player
    move_player(score, dice_roll, board);
}
int main()
{
    srand(time(NULL));
    int player_score_1 = 0, player_score_2 = 0;
    cell board[10][10];
    // intitalise board score
    int score = 100;
    for (int i = 0; i < 10; i++)
    {
        if (i % 2 == 0)
        {
            for (int j = 0; j < 10; j++)
            {
                board[i][j].score = score;
                board[i][j].snake = NULL;
                board[i][j].ladder = NULL;
                score--;
            }
        }
        else
        {
            for (int j = 0; j < 10; j++)
            {
                score++;
                board[i][j].score = score;
                board[i][j].snake = NULL;
                board[i][j].ladder = NULL;
            }
        }

        score -= 10;
    }
    // intialize snakes and ladders
    snake snakes[SNAKE_NUMBER] = {
        [0].head = &(board[8][4]),
        [0].tail = &(board[9][5]),

        [1].head = &(board[5][8]),
        [1].tail = &(board[8][9]),

        [2].head = &(board[5][6]),
        [2].tail = &(board[7][5]),

        [3].head = &(board[8][4]),
        [3].tail = &(board[9][5]),

        [4].head = &(board[4][4]),
        [4].tail = &(board[4][6]),

        [5].head = &(board[3][1]),
        [5].tail = &(board[8][1]),

        [6].head = &(board[3][4]),
        [6].tail = &(board[4][0]),

        [7].head = &(board[0][2]),
        [7].tail = &(board[2][2]),

        [8].head = &(board[0][5]),
        [8].tail = &(board[2][5]),

    };
    // ladders intialization
    ladder ladders[LADDER_NUMBER] = {
        [0].bottom = score_to_cell(4, board),
        [0].top = score_to_cell(14, board),

        [1].bottom = score_to_cell(9, board),
        [1].top = score_to_cell(31, board),

        [2].bottom = score_to_cell(1, board),
        [2].top = score_to_cell(38, board),

        [3].bottom = score_to_cell(21, board),
        [3].top = score_to_cell(42, board),

        [4].bottom = score_to_cell(36, board),
        [4].top = score_to_cell(44, board),

        [5].bottom = score_to_cell(28, board),
        [5].top = score_to_cell(84, board),

        [6].bottom = score_to_cell(51, board),
        [6].top = score_to_cell(67, board),

        [7].bottom = score_to_cell(80, board),
        [7].top = score_to_cell(100, board),

        [8].bottom = score_to_cell(71, board),
        [8].top = score_to_cell(91, board),
    };
    // link the cells to the snake
    for (int i = 0; i < SNAKE_NUMBER; i++)
    {
        cell *pcell = snakes[i].head;
        (*pcell).snake = &(snakes[i]);
    }
    // link the cells to the ladders
    for (int i = 0; i < LADDER_NUMBER; i++)
    {
        cell *pcell = ladders[i].bottom;
        pcell->ladder = &(ladders[i]);
    }
    int game_is_running = 1, player_one_dice_roll, player_two_dice_roll;
    printf("welcome to the snakes and ladders game \n ");
    while (game_is_running)
    {
        player_turn(1, &player_score_1, board);
        // if player one win
        if (player_score_1 == 100)
        {
            printf("player one has won\n");
            break;
        }
        player_turn(2, &player_score_2, board);
        // if player two win
        if (player_score_2 == 100)
        {
            printf("player two has won\n");
            break;
        }
    }
    printf("game over\n");
    return 0;
}