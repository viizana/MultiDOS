/*
* Exerc°cio 5 ==> "Produtor & Consumidor"
* Autores: Augusto, Crintiano, Vin°cius
* Descriá∆o do problema: Implementaá∆o do problema cl†ssico
*                        "produtor/consumidor" conforme visto em so1
*                         para testar o mecanismo de semaforos do nucleo.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <nucleo.h>

#define MAX 500
#define N 100 /*Tamanho do buffer*/

/*
* Ponteiro para o arquivo de sa°da out5.txt
*/
FILE *arq;

/*
* Sem†foros para exclus∆o m£tua
*/
semaforo mutex,vazia,cheia;

/*
* Buffer e vari†veis para in°cio e fim
*/
int v[N];
int p = 0;
int q = 0;

/*
* Processo produtor escreve valores pares no buffer compartilhado
*/
void far produtor() {
     int i,j;
     for(i = 0; i < MAX; i++) {
           P(&vazia);
           j = i * 2;
           P(&mutex);
           v[q] = j;
           fprintf(arq,"produziu v[%d] = %d\n",q,j);
           q = (q+1) % N;
           V(&mutex);
           V(&cheia);
     }
     printf("Terminou produtor\n");
     termina_processo();
}

/*
* Processo consumidor retira itens do buffer compartilhado
*/
void far consumidor()
{
     int i,j;
     for(i = 0; i < MAX; i++) {
           P(&cheia);
           P(&mutex);
           j = v[p];
           fprintf(arq,"Retirou v[%d] = %d\n",p,j);
           p = (p+1) % N;
           V(&mutex);
           V(&vazia);
     }
     printf("Terminou consumidor\n");
     termina_processo();
}

/*
* Ponto de entrada: Abre ou cria o arquivo out5.txt, cria os dois processos
*                   inicia os sem†foros com valores apropriados.
*                   A execuá∆o Ç tranferida para a corotina do escalonador
*                   no nucleo.
*/
int main()
{
    arq = fopen("out5.txt","w");/*Na aula foi dito pra abrir o arquivo aqui!*/
    cria_processo("Produtor",produtor);
    cria_processo("Consumidor",consumidor);
    inicia_semaforo(&mutex,1);
    inicia_semaforo(&cheia,0);
    inicia_semaforo(&vazia,N);
    dispara_sistema();
    return 0;
}