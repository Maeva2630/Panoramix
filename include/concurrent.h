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

    pthread_mutex_t wait;
    
    unsigned int potion;
    unsigned int pot_size;
    bool need_potion;
    unsigned int left_potions;

    sem_t druid;

} context_t;

#endif
