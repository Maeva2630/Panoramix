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
    pthread_mutex_init(&context->wait, NULL);
    sem_init(&context->sem_villagers, 0, 0);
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

void free_context(context_t *context, args_t *parser)
{
    pthread_mutex_destroy(&context->wait);
    sem_destroy(&context->sem_villagers);
    sem_destroy(&context->druid);
    free(context);
    free(parser);
}

static bool handle_villager_potion(context_t *context, unsigned int id)
{
    printf("Villager %d: I need a drink... I see %d servings left.\n",
        id, context->cooking_pot);
    if (context->cooking_pot > 0) {
        context->cooking_pot--;
        return true;
    }
    if (context->is_done) {
        pthread_mutex_unlock(&context->wait);
        return false;
    }
    printf("Villager %d: Hey Pano wake up! We need more potion.\n", id);
    sem_post(&context->druid);
    sem_wait(&context->sem_villagers);
    context->cooking_pot--;
    pthread_mutex_unlock(&context->wait);
    return true;
}

static void *villager_actions(void *current_context)
{
    villager_context_t *args = (villager_context_t *) current_context;
    context_t *context = args->context;
    unsigned int id = args->id;
    bool has_drank = false;

    printf("Villager %d: Going into battle!\n", id);
    while (args->fights > 0) {
        pthread_mutex_lock(&context->wait);
        has_drank = handle_villager_potion(context, id);
        if (has_drank) {
            pthread_mutex_unlock(&context->wait);
            args->fights--;
            printf("Villager %d: Take that roman scum! Only %d left.\n",
                id, args->fights);
            continue;
        }
    }
    printf("Villager %d: I'm going to sleep now.\n", id);
    free(args);
    return NULL;
}

static void end_druid_job(context_t *context)
{
    pthread_mutex_lock(&context->wait);
    context->is_done = true;
    pthread_mutex_unlock(&context->wait);
    for (unsigned int i = 0; i < context->nb_villagers; i++)
        sem_post(&context->sem_villagers);
    printf("Druid: I'm out of viscum. I'm going back to... zZz\n");
}

static void *druid_actions(void *current_context)
{
    context_t *context = (context_t *) current_context;

    printf("Druid: I'm ready... but sleepy...\n");
    sem_wait(&context->druid);
    while (context->left_potions > 0) {
        printf("Druid: Ah! Yes, yes, I'm awake! Working on it! "
            "Beware I can only make %d more refills after this one.\n",
            context->left_potions - 1);
        context->left_potions--;
        context->cooking_pot = context->pot_size;
        for (unsigned int i = 0; i < context->nb_villagers; i++)
            sem_post(&context->sem_villagers);
        if (context->left_potions == 0)
            break;
        sem_wait(&context->druid);
    }
    end_druid_job(context);
    return NULL;
}

void handle_procedure(args_t *parser)
{
    pthread_t villagers[parser->nb_villagers];
    pthread_t druid;
    context_t *context = init_context(parser);
    villager_context_t *args = NULL;

    pthread_create(&druid, NULL, druid_actions, context);
    for (unsigned int i = 0; i < parser->nb_villagers; i++) {
        args = malloc(sizeof(villager_context_t));
        args->id = i;
        args->fights = context->nb_fight;
        args->context = context;
        pthread_create(&villagers[i], NULL, villager_actions, (void *)args);
    }
    for (unsigned int i = 0; i < parser->nb_villagers; i++)
        pthread_join(villagers[i], NULL);
    sem_post(&context->druid);
    pthread_join(druid, NULL);
    free_context(context, parser);
}
