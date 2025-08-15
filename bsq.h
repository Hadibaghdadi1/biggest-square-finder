#ifndef BSQ_H
# define BSQ_H

# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>

typedef struct s_map
{
    int     width;
    int     height;
    char    empty;
    char    obstacle;
    char    full;
    char    **grid;
}               t_map;

typedef struct s_square
{
    int     size;
    int     x;
    int     y;
}               t_square;

// Main processing function
int     process_map(char *filename);

// Map functions
t_map   *parse_map(int fd);
int     read_first_line(int fd, t_map *map);
int     read_map_content(int fd, t_map *map);
void    free_map(t_map *map);
int     validate_map(t_map *map);

// Square finding algorithm
t_square find_biggest_square(t_map *map);
void    fill_square(t_map *map, t_square square);
void    print_map(t_map *map);
int     min3(int a, int b, int c);

// Utility functions
int     ft_atoi(char *str);
int     ft_strlen(char *str);
void    ft_putstr(int fd, char *str);
int     map_error(void);

#endif 