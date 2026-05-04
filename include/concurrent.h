/*
** EPITECH PROJECT, 2025
** G-CCP-400-MPL-4-1-panoramix-2
** File description:
** concurrent.h
*/

#ifndef CONCURRENT_H
#define CONCURRENT_H
    #include <pthread.h>
    #include <semaphore.h>
    #include <stdbool.h>
    #include "parsing/parser.h"

typedef struct context_s {
    unsigned int id;
    sem_t sem_villagers;
    unsigned int nb_fight;
    unsigned int nb_villagers;

    pthread_mutex_t wait;
    
    unsigned int cooking_pot;
    unsigned int pot_size;
    bool need_potion;
    unsigned int left_potions;

    bool is_done;

    sem_t druid;

} context_t;

typedef struct {
    unsigned int id;
    context_t *context;
} villager_args_t;


context_t *init_context(args_t *args);

#endif
