#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <errno.h>

// Recursos compartilhados representados por mutexes
pthread_mutex_t recursoA = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t recursoB = PTHREAD_MUTEX_INITIALIZER;

// Função executada pela Thread 1
void* funcao_thread1(void* arg) {
    int sucesso = 0;
    int tentativas = 0;

    while (!sucesso) {
        tentativas++;
        printf("[Thread 1] Tentativa %d: Adquirindo Recurso A...\n", tentativas);
        pthread_mutex_lock(&recursoA);
        printf("[Thread 1] Recurso A ADQUIRIDO!\n");

        // Dorme para incentivar a concorrência
        sleep(1);

        printf("[Thread 1] Tentando adquirir Recurso B (sem bloquear)...\n");
        // Tenta adquirir o Recurso B
        if (pthread_mutex_trylock(&recursoB) == 0) {
            printf("[Thread 1] Recurso B ADQUIRIDO! Executando seção crítica...\n");
            sleep(1); // Simula trabalho
            
            // Liberação
            pthread_mutex_unlock(&recursoB);
            pthread_mutex_unlock(&recursoA);
            printf("[Thread 1] Recursos B e A liberados. Concluído!\n");
            sucesso = 1;
        } else {
            // Se falhar em adquirir o segundo recurso, libera o primeiro (evita o Hold and Wait)
            printf("[Thread 1] AVISO: Falha ao adquirir Recurso B. Liberando Recurso A para evitar deadlock...\n");
            pthread_mutex_unlock(&recursoA);
            
            // Espera um tempo aleatório/pequeno antes de tentar novamente (evita Livelock)
            usleep((rand() % 500 + 100) * 1000); 
        }
    }
    return NULL;
}

// Função executada pela Thread 2
void* funcao_thread2(void* arg) {
    int sucesso = 0;
    int tentativas = 0;

    while (!sucesso) {
        tentativas++;
        printf("[Thread 2] Tentativa %d: Adquirindo Recurso B...\n", tentativas);
        pthread_mutex_lock(&recursoB);
        printf("[Thread 2] Recurso B ADQUIRIDO!\n");

        // Dorme para incentivar a concorrência
        sleep(1);

        printf("[Thread 2] Tentando adquirir Recurso A (sem bloquear)...\n");
        // Tenta adquirir o Recurso A
        if (pthread_mutex_trylock(&recursoA) == 0) {
            printf("[Thread 2] Recurso A ADQUIRIDO! Executando seção crítica...\n");
            sleep(1); // Simula trabalho
            
            // Liberação
            pthread_mutex_unlock(&recursoA);
            pthread_mutex_unlock(&recursoB);
            printf("[Thread 2] Recursos A e B liberados. Concluído!\n");
            sucesso = 1;
        } else {
            // Se falhar em adquirir o segundo recurso, libera o primeiro (evita o Hold and Wait)
            printf("[Thread 2] AVISO: Falha ao adquirir Recurso A. Liberando Recurso B para evitar deadlock...\n");
            pthread_mutex_unlock(&recursoB);
            
            // Espera um tempo aleatório/pequeno antes de tentar novamente (evita Livelock)
            usleep((rand() % 500 + 100) * 1000);
        }
    }
    return NULL;
}

int main() {
    pthread_t t1, t2;
    srand(time(NULL));

    printf("=== TESTE 3: PREVENÇÃO COM TIMEOUT/TRYLOCK ===\n");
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

    printf("=== SUCESSO: Programa finalizado. Deadlock evitado com recuo! ===\n");
    return 0;
}
