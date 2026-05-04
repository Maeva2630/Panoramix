/*
** EPITECH PROJECT, 2025
** G-CCP-400-MPL-4-1-panoramix-2
** File description:
** main.c
*/

#include <stdlib.h>
#include <stdio.h>

#include "parsing/parser.h"
#include "concurrent.h"

void *villager_actions(void *current_context)
{
    context_t *context = (context_t *) current_context;
    unsigned int fights = context->nb_fight;
    
    printf("Villager %d : Going into battle!\n", context->id);

    while (fights > 0) {

        fights--;
    }
}

int main(int argc, char **argv)
{
    //PARSING
    if (argc != 5) {
        fprintf(stderr, "There must be 5 arguments\n");
        return 84;
    }
    args_t *parser = parse_args(argv + 1);
    if (parser == NULL) {
        return 84;
    }
    printf("nb_villagers: %d, pot_size: %d, nb_fight: %d, nb_refills %d\n", 
    parser->nb_villagers, parser->pot_size, parser->nb_fight, parser->nb_refills);

    //INIT

    pthread_t villagers[parser->nb_villagers];
    pthread_t druid;

    return 0;
}
