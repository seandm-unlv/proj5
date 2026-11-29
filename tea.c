#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>
#include <stdbool.h>
#include <errno.h>

#define NUM_SUPPLIERS 9
#define NUM_ENTHUSIASTS 18

#define RED "\033[0;31m"
#define GREEN "\033[0;92m"
#define RESET "\033[0m"

enum Ingredients
{
    WHITE_LEAF,
    GREEN_LEAF,
    OOLONG_LEAF,
    CHAMOMILE,
    PEPPERMINT_OIL,
    HIBISCUS_LEAVES,
    PUFFED_RICE,
    SPICES,
    DRIED_BERRIES
};

const char *ingredientNames[NUM_SUPPLIERS] =
{
    "White Leaf",
    "Green Leaf",
    "Oolong Leaf",
    "Chamomile",
    "Peppermint Oil",
    "Hibiscus Leaves",
    "Puffed Rice",
    "Spices",
    "Dried Berries"
};

int availablePouches[NUM_SUPPLIERS];

pthread_mutex_t ingredientMutex[NUM_SUPPLIERS];

sem_t supplierSem[NUM_SUPPLIERS];
sem_t ingredientReady[NUM_SUPPLIERS];

bool running = true;

void generateRecipe(bool ingredients[])
{
    int i;

    for(i = 0; i < NUM_SUPPLIERS; i++)
        ingredients[i] = false;

    int teaCount = (rand() % 2) + 1;

    while(teaCount > 0)
    {
        int tea = rand() % 3;

        if(!ingredients[tea])
        {
            ingredients[tea] = true;
            teaCount--;
        }
    }

    int extraCount = (rand() % 4) + 1;

    while(extraCount > 0)
    {
        int extra = 3 + rand() % 6;

        if(!ingredients[extra])
        {
            ingredients[extra] = true;
            extraCount--;
        }
    }
}

void *supplierThread(void *arg)
{
    int ingredientID = *((int *)arg);

    int supplyAmount = (rand() % 10) + 1;

    while(running)
    {
        sem_wait(&supplierSem[ingredientID]);

        if(!running)
            break;

        pthread_mutex_lock(
            &ingredientMutex[ingredientID]);

        availablePouches[ingredientID] +=
            supplyAmount;

        printf(RED
               "[SUPPLIER %d] Added %d pouch(es) of %s. Stock = %d\n"
               RESET,
               ingredientID,
               supplyAmount,
               ingredientNames[ingredientID],
               availablePouches[ingredientID]);

        pthread_mutex_unlock(
            &ingredientMutex[ingredientID]);

        sem_post(
            &ingredientReady[ingredientID]);
    }

    return NULL;
}

void acquireIngredient(
    int ingredient,
    long enthusiastID)
{
    while(1)
    {
        pthread_mutex_lock(
            &ingredientMutex[ingredient]);

        if(availablePouches[ingredient] > 0)
        {
            availablePouches[ingredient]--;

            printf(GREEN
                   "Tea Enthusiast %ld acquired %s (remaining=%d)\n"
                   RESET,
                   enthusiastID,
                   ingredientNames[ingredient],
                   availablePouches[ingredient]);

            pthread_mutex_unlock(
                &ingredientMutex[ingredient]);

            return;
        }

        pthread_mutex_unlock(
            &ingredientMutex[ingredient]);

        printf(GREEN
               "Tea Enthusiast %ld waiting for %s\n"
               RESET,
               enthusiastID,
               ingredientNames[ingredient]);

        sem_post(&supplierSem[ingredient]);

        sem_wait(&ingredientReady[ingredient]);
    }
}

void *enthusiastThread(void *arg)
{
    long id = (long)arg;

    int recipes =
        15 + rand() % 11;

    int i, j;

    for(i = 0; i < recipes; i++)
    {
        bool recipe[NUM_SUPPLIERS];

        generateRecipe(recipe);

        printf(GREEN
               "\nTea Enthusiast %ld Recipe %d: ",
               id,
               i + 1);

        for(j = 0; j < NUM_SUPPLIERS; j++)
        {
            if(recipe[j])
                printf("%s ",
                       ingredientNames[j]);
        }

        printf(RESET "\n");

        for(j = 0; j < NUM_SUPPLIERS; j++)
        {
            if(recipe[j])
            {
                acquireIngredient(
                    j,
                    id);
            }
        }

        printf(GREEN
               "Tea Enthusiast %ld prepared tea.\n"
               RESET,
               id);

        usleep(1);
    }

    printf(GREEN
           "Tea Enthusiast %ld finished all recipes.\n"
           RESET,
           id);

    return NULL;
}

int main()
{
/*
    srand(time(NULL));

    printf("=============================================\n");
    printf("CS 370 Project 5 - Tea Enthusiast Problem\n");
    printf("Solved by Sean Milan\n");
    printf("=============================================\n\n");

    pthread_t suppliers[NUM_SUPPLIERS];
    pthread_t enthusiasts[NUM_ENTHUSIASTS];

    int supplierIDs[NUM_SUPPLIERS];

    int i;

    for(i = 0; i < NUM_SUPPLIERS; i++)
    {
        availablePouches[i] = 4;

        pthread_mutex_init(
            &ingredientMutex[i],
            NULL);

        sem_init(
            &supplierSem[i],
            0,
            0);

        sem_init(
            &ingredientReady[i],
            0,
            0);
    }

    for(i = 0; i < NUM_SUPPLIERS; i++)
    {
        supplierIDs[i] = i;

        if(pthread_create(
               &suppliers[i],
               NULL,
               supplierThread,
               &supplierIDs[i]) != 0)
        {
            perror(
                "Supplier thread creation failed");
            exit(EXIT_FAILURE);
        }
    }

    for(i = 0; i < NUM_ENTHUSIASTS; i++)
    {
        if(pthread_create(
               &enthusiasts[i],
               NULL,
               enthusiastThread,
               (void *)(long)(i + 1)) != 0)
        {
            perror(
                "Enthusiast thread creation failed");
            exit(EXIT_FAILURE);
        }
    }

    for(i = 0; i < NUM_ENTHUSIASTS; i++)
    {
        pthread_join(
            enthusiasts[i],
            NULL);
    }

    running = false;

    for(i = 0; i < NUM_SUPPLIERS; i++)
    {
        sem_post(
            &supplierSem[i]);
    }

    for(i = 0; i < NUM_SUPPLIERS; i++)
    {
        pthread_join(
            suppliers[i],
            NULL);
    }

    for(i = 0; i < NUM_SUPPLIERS; i++)
    {
        pthread_mutex_destroy(
            &ingredientMutex[i]);

        sem_destroy(
            &supplierSem[i]);

        sem_destroy(
            &ingredientReady[i]);
    }

    printf("\nAll tea enthusiasts have completed their recipes.\n");
    printf("Program terminating.\n");
*/
    exit(0);
}
