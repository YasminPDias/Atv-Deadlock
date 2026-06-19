#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Três recursos compartilhados representados por mutexes
pthread_mutex_t recursoA = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t recursoB = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t recursoC = PTHREAD_MUTEX_INITIALIZER;

// Thread 1: Adquire A, depois tenta B
void* funcao_thread1(void* arg) {
    printf("[Thread 1] Tentando adquirir Recurso A...\n");
    pthread_mutex_lock(&recursoA);
    printf("[Thread 1] Recurso A ADQUIRIDO!\n");

    printf("[Thread 1] Dormindo por 1 segundo...\n");
    sleep(1);

    printf("[Thread 1] Tentando adquirir Recurso B...\n");
    pthread_mutex_lock(&recursoB); // Ficará bloqueada aguardando o recurso em posse da Thread 2
    printf("[Thread 1] Recurso B ADQUIRIDO!\n");

    // Liberação
    pthread_mutex_unlock(&recursoB);
    pthread_mutex_unlock(&recursoA);
    return NULL;
}

// Thread 2: Adquire B, depois tenta C
void* funcao_thread2(void* arg) {
    printf("[Thread 2] Tentando adquirir Recurso B...\n");
    pthread_mutex_lock(&recursoB);
    printf("[Thread 2] Recurso B ADQUIRIDO!\n");

    printf("[Thread 2] Dormindo por 1 segundo...\n");
    sleep(1);

    printf("[Thread 2] Tentando adquirir Recurso C...\n");
    pthread_mutex_lock(&recursoC); // Ficará bloqueada aguardando o recurso em posse da Thread 3
    printf("[Thread 2] Recurso C ADQUIRIDO!\n");

    // Liberação
    pthread_mutex_unlock(&recursoC);
    pthread_mutex_unlock(&recursoB);
    return NULL;
}

// Thread 3: Adquire C, depois tenta A
void* funcao_thread3(void* arg) {
    printf("[Thread 3] Tentando adquirir Recurso C...\n");
    pthread_mutex_lock(&recursoC);
    printf("[Thread 3] Recurso C ADQUIRIDO!\n");

    printf("[Thread 3] Dormindo por 1 segundo...\n");
    sleep(1);

    printf("[Thread 3] Tentando adquirir Recurso A...\n");
    pthread_mutex_lock(&recursoA); // Ficará bloqueada aguardando o recurso em posse da Thread 1
    printf("[Thread 3] Recurso A ADQUIRIDO!\n");

    // Liberação
    pthread_mutex_unlock(&recursoA);
    pthread_mutex_unlock(&recursoC);
    return NULL;
}

int main() {
    pthread_t t1, t2, t3;

    printf("=== TESTE 4: DEADLOCK COM 3 THREADS E 3 RECURSOS ===\n");
    printf("Ciclo de dependência circular: Thread 1 (A->B) -> Thread 2 (B->C) -> Thread 3 (C->A)\n");
    printf("Iniciando as 3 threads...\n");

    // Criação das threads
    pthread_create(&t1, NULL, funcao_thread1, NULL);
    pthread_create(&t2, NULL, funcao_thread2, NULL);
    pthread_create(&t3, NULL, funcao_thread3, NULL);

    // Aguarda finalização (bloqueio mútuo circular eterno)
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

    printf("Programa finalizado com sucesso (Não deve chegar aqui!).\n");
    return 0;
}
