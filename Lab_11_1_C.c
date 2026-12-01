#include <stdio.h>

// Функція підраховує кількість пар "SQ" або "QS" у файлі
int Count(const char* filename)
{
    FILE* file;

    if (fopen_s(&file, filename, "r") != 0)
        return -1;

    int prev, current;
    int k = 0;

    prev = fgetc(file);

    while (prev != EOF)
    {
        current = fgetc(file);

        if (current == EOF)
            break;

        if ((prev == 'S' && current == 'Q') ||
            (prev == 'Q' && current == 'S'))
        {
            k++;
        }

        prev = current;
    }

    fclose(file);
    return k;
}

// Функція перевіряє, чи містить файл пару "SQ" або "QS"
int HasPair(const char* filename)
{
    FILE* file;

    if (fopen_s(&file, filename, "r") != 0)
        return -1;

    int prev, current;

    prev = fgetc(file);

    while (prev != EOF)
    {
        current = fgetc(file);

        if (current == EOF)
            break;

        if ((prev == 'S' && current == 'Q') ||
            (prev == 'Q' && current == 'S'))
        {
            fclose(file);
            return 1;
        }

        prev = current;
    }

    fclose(file);
    return 0;
}

int main()
{
    const char* filename = "t.txt";

    int k = Count(filename);

    if (k == -1)
    {
        printf("Error opening file!\n");
        return 1;
    }

    printf("File contains %d groups of 'SQ' or 'QS'\n", k);

    int result = HasPair(filename);

    if (result == -1)
        printf("Error opening file!\n");
    else if (result == 1)
        printf("File contains a pair 'SQ' or 'QS'\n");
    else
        printf("File does not contain a pair 'SQ' or 'QS'\n");

    return 0;
}