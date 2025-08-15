#include "bsq.h"

int main(int argc, char **argv)
{
    int i;

    if (argc == 1)
        process_map(0); // Read from standard input
    else
    {
        i = 1;
        while (i < argc)
        {
            process_map(argv[i]);
            if (i < argc - 1)
                write(1, "\n", 1);
            i++;
        }
    }
    return (0);
} 