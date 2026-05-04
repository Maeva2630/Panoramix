/*
** EPITECH PROJECT, 2025
** G-CCP-400-MPL-4-1-panoramix-2
** File description:
** main.c
*/

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

#include "parsing/parser.h"
#include "concurrent.h"

void *villager_actions(void *current_context)
{
    villager_args_t *args = (villager_args_t *) current_context;
    unsigned int id = args->id;
    context_t *context = args->context;
    unsigned int fights = context->nb_fight;

    printf("Villager %d : Going into battle!\n", id);
    usleep(100000);
    bool has_drank = false;

    while (fights > 0) {
        pthread_mutex_lock(&context->wait);
        has_drank = false;
        if (context->cooking_pot > 0) {
            printf("Villager %d: I need a drink... I see %d servings left.\n",
                id, context->cooking_pot);
            context->cooking_pot--;
            has_drank = true;
        } else {
            if (context->is_done)
            {
                pthread_mutex_unlock(&context->wait);
                break;
            }
            printf("Villager %d: Hey Pano wake up! We need more potion.\n", id);
            sem_post(&context->druid);
            pthread_mutex_unlock(&context->wait);
            sem_wait(&context->sem_villagers);
            continue;
        }
        pthread_mutex_unlock(&context->wait);

        usleep(100000);

        if (has_drank) {
            fights--;
            printf("Villager %d: Take that roman scum! Only %d left.\n", id, fights);
        }
    }
    printf("Villager %d: I'm going to sleep now.\n", id);
    free(args);
    return NULL;
}

void *druid_actions(void *current_context)
{
    context_t *context = (context_t *) current_context;

    printf("Druid: I'm ready... but sleepy...\n");

    usleep(100000);

    sem_wait(&context->druid);

    while (context->left_potions > 0) {
        printf("Druid: Ah! Yes, yes, I'm awake! Working on it! "
            "Beware I can only make %d more refills after this one.\n",
            context->left_potions);
        usleep(100000);
        context->left_potions--;
        context->cooking_pot = context->pot_size;
        for (unsigned int i = 0; i < context->nb_villagers; i++)
            sem_post(&context->sem_villagers);
        sem_wait(&context->druid);
    }
    pthread_mutex_lock(&context->wait);
    context->is_done = true;
    pthread_mutex_unlock(&context->wait);
    for (unsigned int i = 0; i < context->nb_villagers; i++)
        sem_post(&context->sem_villagers);
    printf("Druid: I'm out of viscum. I'm going back to... zZz\n");
    return NULL;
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

    //INIT;
    pthread_t villagers[parser->nb_villagers];
    pthread_t druid;
    context_t *context = init_context(parser);
    
    pthread_create(&druid, NULL, druid_actions, context);

    for (unsigned int i = 0; i < parser->nb_villagers; i++) {
        villager_args_t *args = malloc(sizeof(villager_args_t));
        args->id = i;
        args->context = context;
        pthread_create(&villagers[i], NULL, villager_actions, (void *)args);
        usleep(50000);
    }

    for (unsigned int i = 0; i < parser->nb_villagers; i++)
        pthread_join(villagers[i], NULL);

    pthread_join(druid, NULL);

    return 0;
}
