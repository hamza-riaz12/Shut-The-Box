#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
// Function prototypes
void display_box(int grid[2][9], int d1, int d2);
void random_number(int *dice1, int *dice2);
void tiles_movement(int grid[2][9], int d1, int d2);
void score_counter(int grid[2][9], int *score);
int sum1(int, int);
int is_movement_valid(int grid[2][9], int d1, int d2);
void StoreGameData(int p1, int p2, int p3, int p4, int win);
int Check(int Grid[2][9], int number);
void Header();

int main()
{
    // Grids for players
    int grid1[2][9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    int grid2[2][9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    int grid3[2][9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    int grid4[2][9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    // Game settings and player information
    int mode = 0;
    int p1_turn = 1, p2_turn = 0, p3_turn = 0, p4_turn = 0;
    int p1 = 0, p2 = 0, p3 = 0, p4 = 0;
    int d1 = 0, d2 = 0;
    int elp1 = 0, elp2 = 0, elp3 = 0, elp4 = 0;
    int stb = 0;
    int win = 0;
    int p1win = 0, p2win = 0;
    // Start the game
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, 6);
    printf("In which mode do you want to play the game?\n");
    printf("To play in 2 players mode (Enter 2) or to play in 4 players mode (Enter 4): ");
    scanf("%d", &mode);
    // system("cls");
    Header();
    // Game mode selection
    if (mode == 2) // 2 players mode
    {
        // Player 1 and 2 alternate turns
        while (!p1win && !p2win)
        {
            if (p1_turn)
            {
                printf("\n\nPlayer 1's Turn\n");
                random_number(&d1, &d2);
                display_box(grid1, d1, d2);
                // Perform movement and validate
                if (is_movement_valid(grid1, d1, d2) == 1)
                {
                    p1_turn = 1;
                    p2_turn = 0;
                    tiles_movement(grid1, d1, d2);
                    display_box(grid1, d1, d2);
                    score_counter(grid1, &p1);
                }
                else if (is_movement_valid(grid1, d1, d2) == 0)
                {
                    score_counter(grid1, &p1);
                    printf("\nPlayer 1 cannot lower more tiles. Player 1 scored %d points.\n", p1);
                    p1_turn = 0;
                    p2_turn = 1;
                }
            }
            if (p2_turn)
            {

                printf("\n\nPlayer 2's Turn\n");
                random_number(&d1, &d2);
                display_box(grid2, d1, d2);
                // Perform movement and validate
                if (is_movement_valid(grid2, d1, d2) == 1)
                {
                    p2_turn = 1;
                    p1_turn = 0;
                    tiles_movement(grid2, d1, d2);
                    display_box(grid2, d1, d2);
                    score_counter(grid2, &p2);
                }

                else
                {
                    score_counter(grid2, &p2);
                    printf("\nPlayer 2 cannot lower more tiles. Player 2 scored %d points.\n", p2);
                    p2_turn = 0;
                    p1_turn = 1;
                    if (p1 < p2)
                    {
                        win = 1;
                        p1win = 1;
                        StoreGameData(p1, p2, p3, p4, win);
                    }
                    else if (p1 = p2)
                    {
                        printf("Game Draws");
                    }
                    else
                    {
                        win = 2;
                        p2win = 1;
                        StoreGameData(p1, p2, p3, p4, win);
                    }
                }
            }
        }
        if (p1win == 1)
        {
            printf("Congratulations . player 1 won");
        }
        else
        {
            printf("Congratulations . player 2 won");
        }
    }
    else if (mode == 4)
    {
        // 4 players mode
        printf("Only lower the tiles in down position\n");
        printf("Only lower the tiles which number sum equal to dice number sum\n");
        // 4 players alternate turns in rounds
        while (stb == 0)
        {
            // Loop through each round
            if (p1_turn)
            {
                // Player 1's turn
                printf("\n\nPlayer 1's Turn\n");
                random_number(&d1, &d2);
                display_box(grid1, d1, d2);
                // Perform movement and validate
                if (is_movement_valid(grid1, d1, d2) == 1)
                {
                    p1_turn = 1;
                    p2_turn = 0;
                    tiles_movement(grid1, d1, d2);
                    display_box(grid1, d1, d2);
                    score_counter(grid1, &p1);
                }
                else if (is_movement_valid(grid1, d1, d2) == 0)
                {
                    score_counter(grid1, &p1);
                    printf("\nPlayer 1 cannot lower more tiles. Player 1 scored %d points.\n", p1);
                    p1_turn = 0;
                    p2_turn = 1;
                }
            }
            else if (p2_turn)
            {
                printf("\n\nPlayer 2's Turn\n");
                random_number(&d1, &d2);
                display_box(grid2, d1, d2);
                // Perform movement and validate
                if (is_movement_valid(grid2, d1, d2) == 1)
                {
                    p2_turn = 1;
                    p3_turn = 0;
                    tiles_movement(grid2, d1, d2);
                    display_box(grid2, d1, d2);
                    score_counter(grid2, &p2);
                }
                else if (is_movement_valid(grid2, d1, d2) == 0)
                {
                    score_counter(grid2, &p2);
                    printf("\nPlayer 1 cannot lower more tiles. Player 2 scored %d points.\n", p1);
                    p2_turn = 0;
                    p3_turn = 1;
                }
            }
            else if (p3_turn)
            {
                // Player 3's turn
                printf("\n\nPlayer 3's Turn\n");
                random_number(&d1, &d2);
                display_box(grid3, d1, d2);
                // Perform movement and validate
                if (is_movement_valid(grid3, d1, d2) == 1)
                {
                    p3_turn = 1;
                    p4_turn = 0;
                    tiles_movement(grid3, d1, d2);
                    display_box(grid3, d1, d2);
                    score_counter(grid3, &p3);
                }
                else if (is_movement_valid(grid3, d1, d2) == 0)
                {
                    score_counter(grid3, &p3);
                    printf("\nPlayer 1 cannot lower more tiles. Player 3 scored %d points.\n", p1);
                    p3_turn = 0;
                    p4_turn = 1;
                }
            }
            else if (p4_turn)
            {
                printf("\n\nPlayer 4th Turn\n");
                random_number(&d1, &d2);
                display_box(grid4, d1, d2);
                // Perform movement and validate
                if (is_movement_valid(grid4, d1, d2) == 1)
                {
                    p3_turn = 0;
                    p4_turn = 1;
                    tiles_movement(grid4, d1, d2);
                    display_box(grid4, d1, d2);
                    score_counter(grid4, &p4);
                }
                else if (is_movement_valid(grid4, d1, d2) == 0)
                {
                    score_counter(grid4, &p4);
                    printf("\nPlayer 4 cannot lower more tiles. Player 4 scored %d points.\n", p1);
                    p3_turn = 0;
                    p4_turn = 0;
                    if ((p1 < p2) && (p1 < p3) && (p1 < p4))
                    {
                        printf("\nPlayer 1 won the game of Shut the Box\n");
                        win = 1;
                        StoreGameData(p1, p2, p3, p4, win);
                        stb = 1;
                        break;
                    }
                    else if ((p2 < p1) && (p2 < p3) && (p2 < p4))
                    {
                        printf("\nPlayer 2 won the game of Shut the Box\n");
                        win = 2;
                        StoreGameData(p1, p2, p3, p4, win);
                        stb = 1;
                        break;
                    }
                    else if ((p3 < p1) && (p3 < p2) && (p3 < p4))
                    {
                        printf("\nPlayer 3 won the game of Shut the Box\n");
                        win = 3;
                        StoreGameData(p1, p2, p3, p4, win);
                        stb = 1;
                        break;
                    }
                    else if ((p4 < p1) && (p4 < p2) && (p4 < p3))
                    {
                        printf("\nPlayer 4 won the game of Shut the Box\n");
                        win = 4;
                        StoreGameData(p1, p2, p3, p4, win);
                        stb = 1;
                        break;
                    }
                    else if (p1 == p2 || p1 == p3 || p1 == p4 || p2 == p1 || p2 == p3 || p2 == p4 || p3 == p2 || p3 == p1 || p3 == p4 || p4 == p2 || p4 == p3 || p4 == p1)
                    {
                        printf("Match Draws");
                    }
                }
            }
            // Check if any player has won
        }
    }
    // Clean up and close the file
    return 0;
}
// Function definitions
// Function to display the box (grids)
void display_box(int grid[2][9], int d1, int d2)
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, 10);
    printf("\n\t\t\t+-----+-----+-----+-----+-----+-----+-----+-----+");
    printf("\n\t\t\t| ");
    for (int j = 0; j < 9; j++)
    {
        printf(" %d | ", grid[0][j]);
    }
    printf(" |\n\t\t\t+---;--+-----+-----+-----+-----+-----+-----+----+");
    printf("\n\t\t\t| ");
    for (int j = 0; j < 9; j++)
    {
        printf(" %d | ", grid[1][j]);
    }
    printf(" |\n\t\t\t+-----+-----+-----+-----+-----+-----+-----+-----+");
    printf("\n\t\t\t|<<Random number of Dices>> | %d |       | %d |   |", d1, d2);
    printf("\n\t\t\t+-----------------------------------------------+\n\n");
}

// Function to roll the dice and set the values in dice1 and dice2
void random_number(int *dice1, int *dice2)
{
    srand(time(NULL));
    *dice1 = (rand() % 6) + 1;
    *dice2 = (rand() % 6) + 1;
}

// Function to move tiles according to the dice roll
void tiles_movement(int grid[2][9], int d1, int d2)
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, 6);
    int loop = 0;
    int num_tiles;         // Number of tiles to move
    int selected_tiles[4]; // Array to hold the tiles selected by the user
    do
    {
        printf("Enter the number of tiles you want to move (1-4): ");
        scanf("%d", &num_tiles);
        // Validate the number of tiles
        if (num_tiles < 1 || num_tiles > 2)
        {
            printf("Invalid number of tiles. Please enter a number from 1 and 2.\n");
            continue;
        }
        // Ask the user to enter the tiles they want to move
        printf("Enter the tiles you want to move (e.g., 1 2 3 4): ");
        for (int i = 0; i < num_tiles; i++)
        {
            scanf("%d", &selected_tiles[i]);
            // Validate each tile number
            if (selected_tiles[i] < 1 || selected_tiles[i] > 9 || Check(grid, selected_tiles[i]) == 0)
            {
                printf("Invalid tile number.\n");
                loop = 0;
                break;
            }
        }
        // If any tile number was invalid, prompt the user again
        if (loop)
        {
            loop = 0;
            break;
        }
        int sum=d1+d2;
        int sum1=0;
        for(int i=0; i<num_tiles; i++)
        {
            sum1=sum1+selected_tiles[i];
        }
        if(sum==sum1)
        {
        // Perform the movement
        // Swap the tiles based on the selected tiles array
        // Check if the movement is valid and if tiles can be moved
        if (is_movement_valid(grid, d1, d2) == 1)
        {
            for (int i = 0; i < num_tiles; i++)
            {
                int tile_index = selected_tiles[i] - 1; // Convert to array index
                grid[1][tile_index] = grid[0][tile_index];
                grid[0][tile_index] = 0;
            }
            loop = 0; // Valid movement
        }
        else if (is_movement_valid(grid, d1, d2) == 0)
        {
            printf("Invalid tile movement. Please try again.\n");
            loop = 1;
            continue;
        }
        }
        else 
        {
            printf("Invalid number choosen");
        }

    } while (loop != 0);
}
int sum1(int d1, int d2)
{
    int sum = d1 + d2;
    return sum;
}
// Function to validate the tile movement based on dice roll
int is_movement_valid(int grid[2][9], int d1, int d2)
{
    int sum = sum1(d1, d2);
    int tiles_sum = 0;
    // Calculate the sum of the selected tiles
    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            if ((sum == ((grid[0][i]) + (grid[0][j]))) || (sum == (grid[0][j])))
            {

                return 1;
            }
        }
    }
    return 0;
}
// Function to count and display score
void score_counter(int grid[2][9], int *score)
{
    // Check the tiles in the top row for points
    *score = 0;
    for (int i = 0; i < 9; i++)
    {
        if (grid[0][i] != 0)
        {
            *score += (grid[0][i]);
        }
    }
    printf("The score of player is==%d", *score);
}
void StoreGameData(int p1, int p2, int p3, int p4, int win)
{
    FILE *file;
    // Open or create a file for writing
    file = fopen("score.txt", "w");

    if (file == NULL)
    {
        printf("Error opening file.\n");
    }

    // Write data to the file
    fprintf(file, "The Score Of Player 1 is:%d\nThe Score Of Player 2 is:%d\nThe Score Of Player 3 is:%d\nThe Score Of Player 4 is:%d\nThe Person who wins the game is Player: %d", p1, p2, p3, p3, win);

    // Close the file
    fclose(file);
}
int Check(int Grid[2][9], int number)
{
    int index = number - 1;
    if (Grid[0][index] == 0)
    {
        return 0;
    }
    return 1;
}
void Header()
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, 9);
    printf("\t\t  ______   __                    __              __      __                 \n");
    printf("\t\t /      \\ /  |                  /  |            /  |    /  |                \n");
    printf("\t\t/$$$$$$  |$$ |____   __    __  _$$ |_          _$$ |_   $$ |____    ______  \n");
    printf("\t\t$$ \\__$$/ $$      \\ /  |  /  |/ $$   |        / $$   |  $$      \\  /      \\ \n");
    printf("\t\t$$      \\ $$$$$$$  |$$ |  $$ |$$$$$$/         $$$$$$/   $$$$$$$  |/$$$$$$  |\n");
    printf("\t\t $$$$$$  |$$ |  $$ |$$ |  $$ |  $$ | __         $$ | __ $$ |  $$ |$$    $$ |\n");
    printf("\t\t/  \\__$$ |$$ |  $$ |$$ \\__$$ |  $$ |/  |        $$ |/  |$$ |  $$ |$$$$$$$$/ \n");
    printf("\t\t$$    $$/ $$ |  $$ |$$    $$/   $$  $$/         $$  $$/ $$ |  $$ |$$       |\n");
    printf("\t\t $$$$$$/  $$/   $$/  $$$$$$/     $$$$/           $$$$/  $$/   $$/  $$$$$$$/ \n");

    printf("\n\n");
    printf("      \t\t\t           _______                      \n");
    printf("      \t\t\t          /       \\                     \n");
    printf("      \t\t\t          $$$$$$$  |  ______   __    __ \n");
    printf("      \t\t\t          $$ |__$$ | /      \\ /  \\  /  |\n");
    printf("      \t\t\t          $$    $$< /$$$$$$  |$$  \\/$$/ \n");
    printf("      \t\t\t          $$$$$$$  |$$ |  $$ | $$  $$<  \n");
    printf("      \t\t\t          $$ |__$$ |$$ \\__$$ | /$$$$  \\ \n");
    printf("      \t\t\t          $$    $$/ $$    $$/ /$$/ $$  |\n");
    printf("      \t\t\t          $$$$$$$/   $$$$$$/  $$/   $$/ \n");
}
