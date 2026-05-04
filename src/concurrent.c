/*
** EPITECH PROJECT, 2025
** G-CCP-400-MPL-4-1-panoramix-2
** File description:
** concurrent.c
*/

#include "concurrent.h"
#include "parsing/parser.h"

context_t *init_context(args_t *args)
{
    context_t *context = NULL;

    if (!args)
        return NULL;

    context = malloc(sizeof(context_t));
    context->id = 0;
    sem_init(&context->sem_villagers, 0, args->nb_villagers);
    sem_init(&context->druid, 0, 0);
    context->nb_fight = args->nb_fight;
    context->nb_villagers = args->nb_villagers;
    context->left_potions = args->nb_refills;
    context->pot_size = args->pot_size;
    context->cooking_pot = args->pot_size;
    context->need_potion = false;
    context->is_done = false;
    return context;
}
