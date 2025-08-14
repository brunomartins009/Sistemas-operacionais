#include <stdio.h>
#include <stdlib.h>
#include <semaphore.h>
#include <pthread.h>
#include <unistd.h>
#define N 5
#define esquerda (nfilosofo+4)%N

#define direita (nfilosofo+1)%N
#define pensar 0
#define fome 1
#define comer 2

void *filosofo(void *num);
void pegarGarfo(int);
void deixarGarfo(int);
void testar(int);

sem_t mutex;
sem_t S[N];
int estado[N];
int nfilosofo[N]={0,1,2,3,4};

int main(){
    int i;
    pthread_t thread_id[N];
    sem_init(&mutex,0,1);
    for(i=0; i< N; i++)
        sem_init(&S[i],0,0);
    for(i=0;i<N;i++)
    {
        pthread_create(&thread_id[i], NULL, filosofo, &nfilosofo[i]);
        printf("Filosofo %d esta pensando\n", i+1);
    }
    for(i=0; i< N; i++)
        pthread_join(thread_id[i], NULL);
return 0;
}
void *filosofo(void *num)
{
    while(1){
        int *i = num;
        sleep(1);
        pegarGarfo(*i);
        sleep(1);
        deixarGarfo(*i);
    }
}

void pegarGarfo(int nfilosofo)
{
    sem_wait(&mutex);
    estado[nfilosofo] = fome;
    printf("\nFilosofo %d esta com fome\n", nfilosofo+1);
    testar(nfilosofo);
    sem_post(&mutex);
    sem_wait(&S[nfilosofo]);
    sleep(1);

}
void deixarGarfo(int nfilosofo)
{
    sem_wait(&mutex);
    estado[nfilosofo]=pensar;
    printf("\n-------------------------------------------------------------------\n");
    printf("filosofo %d deixou os garfos G%d e G%d", nfilosofo+1, esquerda+1, nfilosofo+1);
    printf("\n-------------------------------------------------------------------\n");
    printf("\nfilosofo %d esta pensando\n", nfilosofo+1);
    testar(esquerda);
    testar(direita);
    sem_post(&mutex);
}

void testar(int nfilosofo)
{
    if(estado[nfilosofo] == fome)
    {
        if(estado[esquerda] != comer)
        {
            if(estado[direita] != comer)
            {
                estado[nfilosofo] = comer;
                sleep(2);
                printf("\n-------------------------------------------------------------------\n");
                printf("Filosofo %d pegou os garfos G%d e G%d e esta comendo", nfilosofo+1, esquerda+1, nfilosofo+1);
                printf("\n-------------------------------------------------------------------\n");
                sem_post(&S[nfilosofo]);
            }
            else
            {
                printf("\nFilsofo %d não pode comer pois o garfo G%d esta ocupado\n", nfilosofo+1, nfilosofo+1);

            }
        
        }
        else
        {
            printf("\nFilosofo %d não pode comer agora pois o G%d esta ocupado\n", nfilosofo+1, esquerda+1);
        }

    }
}