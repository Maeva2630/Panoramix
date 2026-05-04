/*
** EPITECH PROJECT, 2025
** G-CCP-400-MPL-4-1-panoramix-2
** File description:
** parser.h
*/

#ifndef PARSER_H
    #define PARSER_H
    #include <stdio.h>
    #include <string.h>
    #include <stdlib.h>

    #include "robustness/usage.h"

    #define NB_ARGS 4

typedef struct args_s {
    unsigned int nb_villagers;
    unsigned int pot_size;
    unsigned int nb_fight;
    unsigned int nb_refills;
} args_t;


args_t *parse_args(char **argv);

#endif
