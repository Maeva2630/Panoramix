/*
** EPITECH PROJECT, 2025
** G-CCP-400-MPL-4-1-panoramix-2
** File description:
** main.c
*/

#include "parsing/parser.h"
#include "concurrent.h"

int main(int argc, char **argv)
{
    args_t *parser = NULL;

    if (argc != 5) {
        fprintf(stderr, "There must be 5 arguments\n");
        return 84;
    }
    parser = parse_args(argv + 1);
    if (parser == NULL) {
        return 84;
    }
    handle_procedure(parser);
    return 0;
}
