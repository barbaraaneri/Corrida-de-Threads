#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>


pthread_barrier_t barreira;


typedef struct {
    int id;          
    int total;        
} Args;

void *corrida(void *arg)
{
    Args *a = (Args *) arg;

    printf("[Thread %d] Começou \n", a->id);
    pthread_barrier_wait(&barreira);


    for (int i = 0; i < 100; i++) {
        printf("[Thread %d] contagem: %d\n", a->id, i);
    }

    printf("[Thread %d] Finalizou a corrida! \n", a->id);
    return NULL;
}


int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Uso: %s <numero_de_threads>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int x = atoi(argv[1]);
    if (x <= 0) {
        fprintf(stderr, "Erro: numero_de_threads deve ser > 0.\n");
        return EXIT_FAILURE;
    }

    pthread_t *threads = malloc(x * sizeof(pthread_t));
    Args      *args    = malloc(x * sizeof(Args));
    if (!threads || !args) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    if (pthread_barrier_init(&barreira, NULL, x) != 0) {
        perror("pthread_barrier_init");
        return EXIT_FAILURE;
    }

    printf("Corrida de %d thread(s)\n\n", x);

    for (int i = 0; i < x; i++) {
        args[i].id    = i;
        args[i].total = x;
        if (pthread_create(&threads[i], NULL, corrida, &args[i]) != 0) {
            perror("pthread_create");
            return EXIT_FAILURE;
        }
    }

    for (int i = 0; i < x; i++) {
        pthread_join(threads[i], NULL);
    }

  
    pthread_barrier_destroy(&barreira);
    free(threads);
    free(args);

    printf("\n Finalizou a corrida \n");
    return EXIT_SUCCESS;
}