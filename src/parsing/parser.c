/*
** EPITECH PROJECT, 2025
** G-CCP-400-MPL-4-1-panoramix-2
** File description:
** parser.c
*/

#include "parser/parser.h"

args_t *parse_args(char **argv)
{
    args_t *new_struct = malloc(sizeof(args_t));

    int converted_args[NB_ARGS];

    for (int i = 0; i < NB_ARGS; i++) {
        converted_args[i] = strtol(argv[i], NULL, 10);
        if (converted_args[i] <= 0) {
            fprintf(stderr, "Argument must be an integer > 0\n");
            return NULL;
        }
    }
    new_struct->nb_villagers = converted_args[0];
    new_struct->pot_size = converted_args[1];
    new_struct->nb_fight = converted_args[2];
    new_struct->nb_refills = converted_args[3];

    return new_struct;
}
