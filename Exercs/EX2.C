/*
* Exerc¡cio 2 ==> "Tic-tac Modificado"
* Autor: Augusto, Cristiano e Vin¡cius
* Descri‡Æo do problema: Imprimir na tela "tic-tac\n" 100 vezes utilizando o
*                        mecanismo de corotinas.
*/
#include <stdio.h>
#include <system.h>
#define NUM_TICTAC 100

/*
* Ponteiros para descritores de corotinas
*/
PTR_DESC d0,d1,d2;

/*
* Semelhante a fun‡Æo fun‡Æo tic do programa ex1.c
* imprime na tela a string "tic-" e transfere a execu‡Æo
* para a corotina tac em um la‡o de repeti‡Æo. Ap¢s 100 escritas
* a execu‡Æo ‚ tranferida para a corotina main.
*/
void far tic()
{
 int i = 0;
 while(i++ < NUM_TICTAC) {
      printf("tic-");
      transfer(d1,d2);
 }
 transfer(d1,d0);
}

/*
* Semelhante a corotina tac do programa ex1.c
* imprime na tela a string "tac\n" e tranfere a execu‡Æo
* para a corotina tic em um la‡o de repeti‡Æo eterno.
*/
void far tac()
{
  while(1) {
   printf("tac\n");
   transfer(d2,d1);
   }
}

/*
* Ponto de entrada do programa.
* Aloca dinamicamente os ponteiros para descritores de corotinas
* e os associa as fun‡äes main,tic e tac por meio da fun‡Æo newprocess.
* Tranfere o controle para a corotina tic. Por fim, quando a corotina tic
* transfere a execu‡Æo para main, na tela a string "FIM\n" ‚ mostrada e o
* programa termina.
*/
int main(void)
{
    d0 = cria_desc();
    d1 = cria_desc();
    d2 = cria_desc();
    newprocess(tic,d1);
    newprocess(tac,d2);
    transfer(d0,d1);
    printf("FIM\n");
    return 0;
}