/*---------------------------------------------------------------
 * UNIFAL − Universidade Federal de Alfenas.
 * BACHARELADO EM CIENCIA DA COMPUTACAO.
 * Trabalho   : Jantar dos Filosofos
 * Disciplina : Sistemas Operacionais
 * Professor  : Adriana Ávila
 * Aluno      : Bruno Martins Cordeiro
 *			  : Mateus Henrique Martins
 * Matricúla  : 2020.1.08.006
 *			  : 2020.1.08.022
 * Data       : 31/07/2022
 *------------------------------------------------------------*/


#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>         //incluida apenas para utilizar a função sleep
#include <pthread.h> 
#define N 5

int garfo[N];                           //vetor de garfos
void *filosofo(void *id){               //ações dos filosofos (pensar, comer)   
    int nfilosofo = *((int*)id);        
    
    while(1){
        printf("Filosofo %d esta pensando\n", nfilosofo+1); //começa a execução com os filosofos pensando
        sleep(1);
        printf("Filosofo %d esta com fome\n", nfilosofo+1);  //filosofo fica com fome
        while(1){
            if(garfo[nfilosofo] == 1)           //checa disponibilidade do garfo da esquerda
                continue;                       //caso garfo esteja indisponivel(pula o restante da execução e vai para outro filosofo aleatorio)
            if(garfo[(nfilosofo+1)%N] == 1)     //checa garfo da direita
                continue;                       //caso garfo esteja indisponivel(pula o restante da execução e vai para outro filosofo aleatorio)
            garfo[nfilosofo] = 1;               //filosofo pega garfo da esquerda
            garfo[(nfilosofo+1)%N] = 1;         //filosofo pega garfo da direita
            printf("\n++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++\n");
            printf("Filosofo %d pegou os garfos #%d e #%d e esta comendo\n", nfilosofo+1, nfilosofo+1, 1 + ((nfilosofo+1)%N));
            printf("++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++\n\n");
            sleep(1); 
            garfo[nfilosofo] = 0;               //coloca o garfo da esquerda na mesa
            garfo[(nfilosofo+1)%N] = 0;         //coloca o garfo da direita na mesa
            printf("------------------------------------------------------------\n");
            printf("Filosofo %d colocou os garfos #%d e #%d na mesa\n", nfilosofo+1, nfilosofo+1, 1 + ((nfilosofo+1)%N));
            printf("------------------------------------------------------------\n");
            break;
        }
    }
}

void *filosofoN(void *id)         //função filósofo para usar com o ultimo filosofo (N)
{
    int nfilosofo = *((int*)id);
    while(1)
    {
        printf("Filosofo %d está pensando\n", nfilosofo+1);
        sleep(1);  
        printf("Filosofo %d está com fome\n", nfilosofo+1);
        while(1)
        {
            if(garfo[(nfilosofo+1)%N] == 1)         //ordem dos ifs invertida
                continue;
            if(garfo[nfilosofo] == 1)
                continue;                     
            garfo[(nfilosofo+1)%N] = 1;
            garfo[nfilosofo] = 1;
            printf("\n++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++\n");
            printf("Filosofo %d pegou os garfos #%d e #%d e esta comendo\n", nfilosofo+1, nfilosofo+1, 1 + ((nfilosofo+1)%N));
            printf("++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++\n\n");
            sleep(1);
            garfo[nfilosofo] = 0;
            garfo[(nfilosofo+1)%N] = 0;   
            printf("------------------------------------------------------------\n");  
            printf("Filosofo %d colocou os garfos #%d e #%d na mesa\n", nfilosofo+1, nfilosofo+1, 1 + ((nfilosofo+1)%N));
            printf("------------------------------------------------------------\n");
            break;
        }
    }
}

int main(void)
{
    pthread_t thread_ids[N];            //declara o vetor de threads para a quantidade de filosofos
    int nfilosofos[N];  

    for (int i = 0; i < N; i++){        //cria a mesa com N filosofos
            nfilosofos[i] = i;
    }

    for (int i = 0; i < N; i++){        //deixa todos os garfos como disponíveis
            garfo[i] = 0;
    }

    for (int i = 0; i < N-1; i++){      //cria uma thread de tipo unica para cada filósofo
        pthread_create(&thread_ids[i], NULL, filosofo, (void*)&nfilosofos[i]); 
    }

    pthread_create(&thread_ids[N-1], NULL, filosofoN,(void*) &nfilosofos[N-1]); // reverte a ordem no úlitmo filósofo para evitar ciclo infinito

    for (int i = 0; i < N; i++){        //juntar e comandar todas as threads
        pthread_join(thread_ids[i], NULL); 
    }
    return 0;
}
