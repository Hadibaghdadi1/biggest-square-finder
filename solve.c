#include "bsq.h"

// The algorithm uses a dynamic programming approach
// where we compute the size of the square ending at each position
t_square find_biggest_square(t_map *map)
{
    int **dp;
    t_square square;
    int i, j;
    
    // Initialize the result - start with the top-left square
    square.size = 0;
    square.x = 0;
    square.y = 0;
    
    // Allocate memory for the dp array
    dp = (int **)malloc(sizeof(int *) * map->height);
    if (!dp)
        return (square);
    
    for (i = 0; i < map->height; i++)
    {
        dp[i] = (int *)malloc(sizeof(int) * map->width);
        if (!dp[i])
        {
            // Free previously allocated memory
            while (--i >= 0)
                free(dp[i]);
            free(dp);
            return (square);
        }
    }
    
    // Fill the dp array
    for (i = 0; i < map->height; i++)
    {
        for (j = 0; j < map->width; j++)
        {
            // If obstacle, set dp[i][j] to 0
            if (map->grid[i][j] == map->obstacle)
                dp[i][j] = 0;
            else
            {
                // If at the edge, set to 1
                if (i == 0 || j == 0)
                    dp[i][j] = 1;
                else
                {
                    // Otherwise, take the minimum of the three adjacent cells and add 1
                    dp[i][j] = 1 + min3(dp[i-1][j], dp[i][j-1], dp[i-1][j-1]);
                }
                
                // Update the result if we found a bigger square
                // If same size, keep the one that's most top-left (smaller i, smaller j)
                if (dp[i][j] > square.size || 
                    (dp[i][j] == square.size && 
                     (i - dp[i][j] + 1 < square.y || 
                      (i - dp[i][j] + 1 == square.y && j - dp[i][j] + 1 < square.x))))
                {
                    square.size = dp[i][j];
                    square.x = j - square.size + 1;
                    square.y = i - square.size + 1;
                }
            }
        }
    }
    
    // Free the dp array
    for (i = 0; i < map->height; i++)
        free(dp[i]);
    free(dp);
    
    return (square);
}

// Helper function to find the minimum of three integers
int min3(int a, int b, int c)
{
    int min = a;
    if (b < min)
        min = b;
    if (c < min)
        min = c;
    return (min);
}

void fill_square(t_map *map, t_square square)
{
    int i, j;
    
    for (i = square.y; i < square.y + square.size; i++)
    {
        for (j = square.x; j < square.x + square.size; j++)
        {
            map->grid[i][j] = map->full;
        }
    }
}

void print_map(t_map *map)
{
    int i;
    
    for (i = 0; i < map->height; i++)
    {
        write(1, map->grid[i], map->width);
        write(1, "\n", 1);
    }
} 