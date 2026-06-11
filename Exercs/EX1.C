/*
* Exerc°cio 1 ==> "Tic-tac"
* Autor: Augusto, Cristiano e Vin°cius
* Descriá∆o do problema: Mostrar na tela a string "tic-tac\n" eternamente
*                        utilizando as corotinas main, tic, tac.
*/
#include <stdio.h>
#include <system.h>
/*Ponteiros para descritores das corotinas*/
PTR_DESC d0,d1,d2;

/*
* Corotina tic escreve string "tic-" na tela e transfere a execuá∆o para
* a corotina tac em um laáo de repetiá∆o eterno.
*/
void far tic()
{
 while(1) {
     printf("tic-");
     transfer(d1,d2);
 }
}

/*
* Corotina tac escreve a string "tac\n" na tela e transfere a execuá∆o para
* a corotina tic em um laáo de repetiá∆o eterno.
*/
void far tac()
{
  while(1)
  {
   printf("tac\n");
   transfer(d2,d1);
  }
}

/*
* Ponto de entrada do programa aloca dinamicamente
* os ponteiros para descritores de corotinas e os inicializa
* usando a funá∆o newprocess(a corotina main n∆o precisa de newprocess).
* Por fim transfere a execuá∆o para a corotina tic.
*/
int main(void)
{
 d0 = cria_desc();
 d1 = cria_desc();
 d2 = cria_desc();
 newprocess(tic,d1);
 newprocess(tac,d2);
 transfer(d0,d1);
 return 0;
}