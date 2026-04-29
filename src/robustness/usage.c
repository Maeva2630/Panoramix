/*
** EPITECH PROJECT, 2025
** G-CCP-400-MPL-4-1-panoramix-2
** File description:
** usage.c
*/

#include "robustness/usage.h"

void display_usage()
{
    FILE *usage = fopen(USAGE_FILE, "r");

    if (usage == NULL) {
        fprintf(stderr, "Failed to open the usage file\n");
        return;
    }

    fprintf(stdout, usage);
    fclose(usage);
}
