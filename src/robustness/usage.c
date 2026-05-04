/*
** EPITECH PROJECT, 2025
** G-CCP-400-MPL-4-1-panoramix-2
** File description:
** usage.c
*/

#include "robustness/usage.h"

void display_usage(void)
{
    FILE *usage = fopen(USAGE_FILE, "r");
    char *line = NULL;
    size_t size = 0;

    if (usage == NULL) {
        fprintf(stderr, "Failed to open the usage file\n");
        return;
    }
    while (getline(&line, &size, usage) != -1)
        printf("%s", line);
    free(line);
    fclose(usage);
}
