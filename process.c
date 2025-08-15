#include "bsq.h"

int process_map(char *filename)
{
    int     fd;
    t_map   *map;
    t_square square;
    
    // Open the file or use standard input
    if (filename == 0)
        fd = 0;  // Standard input
    else
        fd = open(filename, O_RDONLY);
    
    if (fd < 0)
        return (map_error());
    
    // Parse the map
    map = parse_map(fd);
    
    // Close the file descriptor if it's not standard input
    if (fd != 0)
        close(fd);
    
    if (!map)
        return (map_error());
    
    // Find the biggest square
    square = find_biggest_square(map);
    
    // Fill the square
    fill_square(map, square);
    
    // Print the result
    print_map(map);
    
    // Free memory
    free_map(map);
    
    return (1);
} 