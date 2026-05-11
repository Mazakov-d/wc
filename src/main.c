#include <stdio.h>
#include <fcntl.h>
#include <errno.h>
#include <stdbool.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

bool    check_errno_set()
{
    if (errno != 0)
    {
        printf("Error: %s\n", strerror(errno));
        return true;
    }
    return false;
}

int open_file(char *filename)
{
    int fd;

    if (filename)
        fd = open(filename, O_RDONLY);
    else
        fd = 0;
    check_errno_set();
    return fd;
}

size_t ft_strlen(char *str)
{
    size_t i;

    i = 0;
    while (str && str[i])
        i++;
    return i;
}

char    *ft_strcat(char *str_a, char *str_b)
{
    int i;
    int j;
    char *str;

    str = malloc(sizeof(char) * (ft_strlen(str_a) + ft_strlen(str_b) + 1));
    if (check_errno_set())
        return NULL;
    i = 0;
    while (str_a && str_a[i])
    {
        str[i] = str_a[i];
        i++;
    }
    j = 0;
    while (str_b && str_b[j])
    {
        str[i + j] = str_b[j];
        j++;
    }
    str[i + j] = '\0';
    return str;
}

int count_words(char *str)
{
    int i = 0, count = 0;
    bool in_word = false;

        while (str && str[i])
        {
            if (!isspace((unsigned char)str[i]))
            {
                if (!in_word)
                {
                    in_word = 1;
                    count++;
                }
            }
            else
            {
                in_word = 0;
            }
            i++;
        }
        return count;
}

int get_number_of_char(char *content)
{
    int count = 0;
    int i = 0;
    while (content && content[i])
    {
        if ((content[i] & 0xC0) != 0x80)
            count++;
        i++;
    }
    return count;
}

int get_number_of_lines(char *content)
{
    int i;
    int count;

    count = 0;
    i = 0;
    while (content && content[i])
    {
        if (content[i] == '\n')
            count++;
        i++;
    }
    return (count);
}

char    *get_the_raw_file(char *filename, int *total_bytes)
{
    int fd;
    int bytes;
    char    *raw_file;
    char    *tmp;
    char    buff[20];

    raw_file = malloc(1);
    if (!raw_file)
        return NULL;
    raw_file[0] = '\0';
    fd = open_file(filename);
    if (fd == -1)
    {
        free(raw_file);
        return NULL;
    }
    while (1)
    {
        bytes = read(fd, buff, 19);
        if (check_errno_set())
        {
            close(fd);
            free(raw_file);
            return NULL;
        }
        if (bytes == 0)
            break;
        *total_bytes = *total_bytes + bytes;
        buff[bytes] = 0;
        tmp = ft_strcat(raw_file, buff);
        free(raw_file);
        if (!tmp)
        {
            close(fd);
            return NULL;
        }
        raw_file = tmp;
    }
    close(fd);
    return (raw_file);
}

bool    is_flag(char *str)
{
    if (str[0] == '-')
        return true;
    return false;
} 

void    get_data(char *flag, char *filename)
{
    int     total_bytes = 0;
    char    *raw_file;

    if (ft_strlen(flag) != 2 && ft_strlen(flag) != 0)
    {
        printf("Error: wrong flag\n");
        return ;
    }
    raw_file = get_the_raw_file(filename, &total_bytes);
    if (!raw_file)
        return ;
    if ((flag && flag[1] == 'l') || !flag)
        printf("\t%d", get_number_of_lines(raw_file));
    if ((flag && flag[1] == 'w') || !flag)
        printf("\t%d", count_words(raw_file));
    if ((flag && flag[1] == 'c') || !flag)
        printf("\t%d", total_bytes);
    if (flag && flag[1] == 'm')
        printf("\t%d", get_number_of_char(raw_file));
    if (filename)
        printf(" %s", filename);
    printf("\n");
    free(raw_file);
}

int main(int ac, char **av)
{
    if (ac == 2)
    {
        if (is_flag(av[1]))
        {
            get_data(av[1], NULL);
        }
        else
            get_data(NULL, av[1]);
    }
    else if (ac == 3)
    {
        if (is_flag(av[1]))
            get_data(av[1], av[2]);
        
    }
}