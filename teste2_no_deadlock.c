#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Recursos compartilhados representados por mutexes
pthread_mutex_t recursoA = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t recursoB = PTHREAD_MUTEX_INITIALIZER;

// Função executada pela Thread 1 (Ordem: A -> B)
void* funcao_thread1(void* arg) {
    printf("[Thread 1] Tentando adquirir Recurso A...\n");
    pthread_mutex_lock(&recursoA);
    printf("[Thread 1] Recurso A ADQUIRIDO!\n");

    printf("[Thread 1] Dormindo por 1 segundo...\n");
    sleep(1);

    printf("[Thread 1] Tentando adquirir Recurso B...\n");
    pthread_mutex_lock(&recursoB); // Não haverá bloqueio permanente
    printf("[Thread 1] Recurso B ADQUIRIDO!\n");

    // Seção crítica
    printf("[Thread 1] Executando seção crítica...\n");
    sleep(1); // Simula trabalho

    // Liberação
    pthread_mutex_unlock(&recursoB);
    printf("[Thread 1] Recurso B liberado.\n");
    pthread_mutex_unlock(&recursoA);
    printf("[Thread 1] Recurso A liberado.\n");

    return NULL;
}

// Função executada pela Thread 2 (Ordem corrigida: A -> B)
void* funcao_thread2(void* arg) {
    printf("[Thread 2] Tentando adquirir Recurso A...\n");
    pthread_mutex_lock(&recursoA); // Se a Thread 1 já pegou, a Thread 2 espera aqui, sem segurar o B!
    printf("[Thread 2] Recurso A ADQUIRIDO!\n");

    printf("[Thread 2] Dormindo por 1 segundo...\n");
    sleep(1);

    printf("[Thread 2] Tentando adquirir Recurso B...\n");
    pthread_mutex_lock(&recursoB);
    printf("[Thread 2] Recurso B ADQUIRIDO!\n");

    // Seção crítica
    printf("[Thread 2] Executando seção crítica...\n");
    sleep(1); // Simula trabalho

    // Liberação
    pthread_mutex_unlock(&recursoB);
    printf("[Thread 2] Recurso B liberado.\n");
    pthread_mutex_unlock(&recursoA);
    printf("[Thread 2] Recurso A liberado.\n");

    return NULL;
}

int main() {
    pthread_t t1, t2;

    printf("=== TESTE 2: ELIMINANDO O DEADLOCK (MESMA ORDEM) ===\n");
    printf("Iniciando threads...\n");

    // Criação das threads
    if (pthread_create(&t1, NULL, funcao_thread1, NULL) != 0) {
        perror("Erro ao criar Thread 1");
        return 1;
    }
    if (pthread_create(&t2, NULL, funcao_thread2, NULL) != 0) {
        perror("Erro ao criar Thread 2");
        return 1;
    }

    // Aguarda finalização
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("=== SUCESSO: Programa finalizado sem bloqueios! ===\n");
    return 0;
}
