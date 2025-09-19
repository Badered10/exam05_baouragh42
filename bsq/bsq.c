#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>
#include <limits.h>

typedef struct s_map
{
    int lines;
    int width;

    char empty;
    char obstacle;
    char full;

    char **map;
} t_map;

bool ft_isdigit(int c)
{
    return (c >= '0' && c <= '9');
}

bool ft_isprint(int c)
{
    return (c >= ' ' && c <= '~');
}
bool parse_first_line(char *line, t_map *map)
{
    int i = 0;

    long lines = 0;
    while (ft_isdigit(line[i])) // 213abc\0
    {
        lines = lines * 10 + line[i] - '0';
        i++;
    }
    if (!line[i])
        return (false);
    if (is_print(line[i]) && is_print(line[i + 1]) && is_print(line[i + 2]) && !line[i + 3])
    {
        map->empty = line[i];
        map->obstacle = line[i + 1];
        map->full = line[i + 2];
        map->lines = lines;
    }
    else
        return (false);

    return (true);
}

bool check_first(FILE *in, t_map *map)
{
    char *line = NULL;
    size_t n = 0;
    int len = 0;

    len = getline(&line, &n, in);
    if (len <= 0)
        return (free(line) ,false);
    if (line[len - 1] != '\n')
        return (free(line) ,false);
    line[len - 1] = '\0';
    if (!parse_first_line(line, map))
        return (free(line) ,false);
    free(line);
    return(true);
}

void free_map(t_map *map)
{
    int i = -1;

    while (map->map[++i])
        free(map->map[i]);
    free(map->map);
    free(map);
}

int ft_strlen(char *str)
{
    int i = -1;
    while(str[++i])
        ;
    return (i);
}

void print_map(t_map *map)
{
    for (int i = 0; i < map->lines; i++)
        printf("%s\n", map->map[i]);
}

t_map *get_map(char *name)
{
    FILE * in = name ? fopen(name, "r") : stdin;
    if (!in)
        return (NULL);

    t_map *map = malloc(sizeof(t_map));
    if (!map)
        return (fclose(in), NULL);

    if (!check_first(in , map))
        return (fclose(in), NULL);

    map->map = calloc (map->lines + 1, sizeof(char *)); // 
    char *line;
    size_t n = 0;
    int len = 0;
    for(int i = 0; i < map->lines; i++)
    {
        line = NULL;
        len = getline(&line, &n, in);
        if (len <= 0 || line[len - 1] != '\n')
            return (fclose(in), free(line), free_map(map), NULL);
        line[len - 1] = '\0';
        if (i == 0)
            map->width = ft_strlen(line);
        else if (ft_strlen(line) != map->width)
            return (fclose(in), free(line), free_map(map), NULL);
        map->map[i] = line;
    }
    return (map);
}

bool check_map (t_map *map)
{
    if (!map)
        return (false);
    if (map->lines < 1 || map->width < 1)
        return (free_map(map), false);
    if (map->empty == map->full || map->full == map->obstacle || map->obstacle == map->empty)
        return (free_map(map), false);
    
    for (int i = 0; i < map->lines; i++)
    {
        for (int j = 0; j < map->width; j++)
        {
            if (map->map[i][j] != map->obstacle && map->map[i][j] != map->empty)
                return (free_map(map), false);
        }
    }
    return (true);        
}

int min3(int a, int b, int c)
{
    int min = a;
    if (b < min)
        min = b;
    if (c < min)
        min = c;
    return min;
}


t_map *bsq_logic(t_map *map)
{
    int **int_map = calloc(map->lines, sizeof(int *));
    int max_size = 0;
    int max_i = 0;
    int max_j = 0;

    for (int i = 0; i < map->lines; i++)
    {
        int_map[i] = calloc(map->width, sizeof(int));
        for(int j = 0; j < map->width; j++)
        {
            int left = 0;
            int up = 0;
            int up_left = 0;
            if (i > 0 && j > 0)
            {
                up = int_map[i -1][j];
                left = int_map[i][j-1];
                up_left = int_map[i-1][j-1];
            }
            if (map->map[i][j] == map->obstacle)
                int_map[i][j] = 0;
            else if(i == 0 || j == 0)
                int_map[i][j] = 1;
            else if (i > 0 && j > 0)
                int_map[i][j] = min3(up, left, up_left) + 1;

            int curr = int_map[i][j];
            if (curr > max_size)
            {
                max_size = curr;
                max_i = i;
                max_j = j;
            }
        }
    }
    for(int i = 0; i < map->lines; i++)
        free(int_map[i]);
    free(int_map);

    for(int i = max_i - (max_size - 1); i <= max_i; i++)
        for(int j = max_j - (max_size - 1); j <= max_j; j++)
            map->map[i][j] = map->full;
    return (map);
}

int bsq(char *name)
{
    t_map *map = get_map(name);
    if (!check_map(map))
       return (printf("Error: invalid map\n"), -1);
    map = bsq_logic(map);
    print_map(map);
    free_map(map);
    return (true);
}

int main(int ac, char **av) // ./a.out
{
    if (ac == 1)
        bsq(NULL);
    else if (ac == 2)
        bsq(av[1]);
    else 
        printf("Error: invalid map\n");
}