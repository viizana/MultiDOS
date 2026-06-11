/*
* Exerc¡cio 4 ==> "Processos finalmente"
* Autores: Augusto, Cristiano, Vinicius
* Descri‡Æo do problema: Criar processos utilizando as fun‡äes do arquivo
                         nucleo.h implementadas no arquivo nucleo.c para
                         simular a multiprograma‡Æo sem a utiliza‡Æo de
                         sem foros.
*/
#include <stdio.h>
#include <nucleo.h>

/*
* Vari vel que armazena um ponteiro para o arquivo de sa¡da
*/
FILE *arq;


/*
* Processo 1 impreme a string "perceba:%d" no arquivo out4.txt
* Quando sai do la‡o de repeti‡Æo impreme "terminou 1" na tela.
*/
void far processo1() {
     int i;
     for(i = 0; i < 5000; ++i) fprintf(arq,"expanda:%d\n",i);
     printf("terminou 1\n");
     termina_processo();
}

/*
* Similar ao processo 1 s¢ mudam as strings escritas.
*/
void far processo2()
{
     int i;
     for(i = 0; i < 7000; ++i) fprintf(arq,"perceba%d\n",i);
     printf("Terminou 2\n");
     termina_processo();
}

/*
* Similar aos processos 1 e 2 s¢ mudam as strings escritas.
*/
void far processo3()
{
     int i;
     for(i = 0; i < 5000; ++i) fprintf(arq,"3: %d\n",i);
     printf("Terminou 3\n");
     termina_processo();
}

/*
* Ponto de entrada: trˆs processos sÆo criados e o arquivo out4.txt
* ‚ aberto ou criado para armazenar as sa¡das. A fun‡Æo dispara_sistema()
* tranfere a execu‡Æo para o escalonador do nucleo que reveza os processos
* segundo o algoritmo round-robin.
*/
int main()
{
    cria_processo("pro 1",processo1);
    cria_processo("pro 2",processo2);
    cria_processo("pro 3",processo3);
    arq = fopen("out4.txt","w");
    dispara_sistema();
    return 0;
}

