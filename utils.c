#include "bsq.h"

int ft_atoi(char *str)
{
    int result;
    int i;
    
    result = 0;
    i = 0;
    
    while (str[i] >= '0' && str[i] <= '9')
    {
        result = result * 10 + (str[i] - '0');
        i++;
    }
    
    return (result);
}

int ft_strlen(char *str)
{
    int i;
    
    i = 0;
    while (str[i])
        i++;
    
    return (i);
}

void ft_putstr(int fd, char *str)
{
    write(fd, str, ft_strlen(str));
} 