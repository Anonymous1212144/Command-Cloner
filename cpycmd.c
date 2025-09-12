#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    char *command = NULL;

    size_t cmd_len = 0;
    size_t seen = 0;

    for (int i = 0; i < argc; ++i)
    {
        char *str = argv[i];
        if (!i)
            str = "java";

        while (1)
        {
            if (seen == cmd_len)
            {
                if (i == argc && !*str)
                    break;
                if (!cmd_len)
                    cmd_len++;
                else if (!(cmd_len <<= 1))
                    cmd_len--;
                command = realloc(command, cmd_len);
                if (!command)
                {
                    perror("Error storing command");
                    exit(1);
                }
            }
            if (!*str)
            {
                command[seen++] = ' ';
                break;
            }
            command[seen++] = *(str++);
        }
    }

    FILE *file = fopen("copied.bat", "w");
    if (!file)
    {
        perror("Error opening file");
        return 1;
    }
    fwrite(command, 1, seen - 1, file);
    fclose(file);
    return 0;
}