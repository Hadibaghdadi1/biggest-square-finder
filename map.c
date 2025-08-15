#include "bsq.h"

int map_error(void)
{
    ft_putstr(2, "map error\n");
    return (0);
}

t_map *parse_map(int fd)
{
    t_map *map;

    map = (t_map *)malloc(sizeof(t_map));
    if (!map)
        return (NULL);
    map->grid = NULL;
    if (!read_first_line(fd, map))
    {
        free(map);
        return (NULL);
    }
    if (!read_map_content(fd, map))
    {
        free_map(map);
        return (NULL);
    }
    if (!validate_map(map))
    {
        free_map(map);
        return (NULL);
    }
    return (map);
}

int read_first_line(int fd, t_map *map)
{
    char    buffer[1024];
    int     i;
    int     bytes_read;
    int     num_end;

    i = 0;
    while (i < 1023)
    {
        bytes_read = read(fd, &buffer[i], 1);
        if (bytes_read <= 0 || buffer[i] == '\n')
            break;
        i++;
    }
    if (i < 4 || bytes_read <= 0 || buffer[i] != '\n')
        return (0);
    buffer[i] = '\0';
    
    // Find where the number ends and the characters begin
    num_end = 0;
    while (num_end < i && buffer[num_end] >= '0' && buffer[num_end] <= '9')
        num_end++;
    
    // Parse the height
    if (num_end == 0) // No digits found
        return (0);
        
    char temp = buffer[num_end];
    buffer[num_end] = '\0';
    map->height = ft_atoi(buffer);
    buffer[num_end] = temp;
    if (map->height <= 0)
        return (0);
    
    // Check if we have exactly 3 characters after the number
    if (i - num_end != 3)
        return (0);
    
    // Get the empty, obstacle, and full characters
    map->empty = buffer[num_end];
    map->obstacle = buffer[num_end + 1];
    map->full = buffer[num_end + 2];
    
    // Check if the characters are valid and distinct
    if (map->empty == map->obstacle || map->empty == map->full || 
        map->obstacle == map->full)
        return (0);
    
    return (1);
}

int read_map_content(int fd, t_map *map)
{
    char    buffer[1024];
    int     bytes_read;
    int     line_length;
    int     i;
    int     j;
    
    if (map->height <= 0)
        return (0);
        
    map->grid = (char **)malloc(sizeof(char *) * map->height);
    if (!map->grid)
        return (0);
    
    i = 0;
    line_length = -1;
    while (i < map->height)
    {
        j = 0;
        while (j < 1023)
        {
            bytes_read = read(fd, &buffer[j], 1);
            if (bytes_read <= 0 || buffer[j] == '\n')
                break;
            j++;
        }
        
        // Validate line break
        if (buffer[j] != '\n' && bytes_read > 0)
            return (0);
            
        if (bytes_read <= 0 && j == 0 && i < map->height - 1)
            return (0);
        
        // Check line length consistency
        if (line_length == -1)
            line_length = j;
        else if (j != line_length)
            return (0);
        
        // Allocate and copy the line
        map->grid[i] = (char *)malloc(sizeof(char) * (j + 1));
        if (!map->grid[i])
            return (0);
        j = -1;
        while (buffer[++j])
            map->grid[i][j] = buffer[j];
        map->grid[i][j] = '\0';
        i++;
    }
    
    // Store the width
    map->width = line_length;
    
    // Check if we've read enough lines
    if (i != map->height)
        return (0);
        
    if (map->width <= 0)
        return (0);
    
    return (1);
}

int validate_map(t_map *map)
{
    int i;
    int j;
    
    if (map->width <= 0 || map->height <= 0)
        return (0);
    
    for (i = 0; i < map->height; i++)
    {
        for (j = 0; j < map->width; j++)
        {
            if (map->grid[i][j] != map->empty && map->grid[i][j] != map->obstacle)
                return (0);
        }
    }
    
    return (1);
}

void free_map(t_map *map)
{
    int i;
    
    if (map)
    {
        if (map->grid)
        {
            for (i = 0; i < map->height; i++)
            {
                if (map->grid[i])
                    free(map->grid[i]);
            }
            free(map->grid);
        }
        free(map);
    }
} 