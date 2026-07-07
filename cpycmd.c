#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void handle_error(const char *prompt)
{
    perror(prompt);
    getchar();
    exit(EXIT_FAILURE);
}

int main(const int argc, const char *const *const argv)
{
    if (argc <= 0)
        return 0;

    size_t *const index = (size_t *const)malloc((argc + 1) * sizeof(size_t));
    if (!index)
        handle_error("Error allocating memory");

    size_t total_length = 0;
    const size_t *const end = index + argc;
    {
        size_t *restrict index_ptr = index;
        const char *const *restrict argv_ptr = argv;
        do
        {
            *index_ptr++ = total_length;
            total_length += strlen(*argv_ptr++) + 1;

        } while (index_ptr != end);
        *index_ptr = total_length;
    }

    char *const output = (char *)malloc(total_length);
    if (!output)
        handle_error("Error allocating memory");

    {
        const size_t *restrict index_ptr = index;
        const char *const *restrict argv_ptr = argv;
        do
        {
            const size_t i0 = *index_ptr++;
            const size_t i1 = *index_ptr;
            memcpy(output + i0, *argv_ptr++, i1 - i0 - 1);
            *(output + i1 - 1) = ' ';
        } while (end != index_ptr);
    }

    FILE *file = fopen("output.txt", "w");
    if (!file)
        handle_error("Error opening file");
    fwrite(output, 1, total_length - 1, file);
    fclose(file);

    free(index);
    free(output);
    return 0;
}
