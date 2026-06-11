/*
* Exerc°cio 3 ==> "Tic-tac + escalador"
* Autores: Augusto, Cristiano e Vin°cius
* Descriá∆o do problema: Imprimir na tela "tic-tac\n" eternamente alternando a
                         a execuá∆o das corotinas tic e tac por meio da
                         interrup∆o do timer e a corotina escalador
*/
#include <stdio.h>
#include <system.h>

/*
* Ponteiros para descritores das corotinas
* main,escalador,tic e tac
*/
PTR_DESC dmain,dtic,dtac,desc;

/*
* Corotina tic escreve a string "tic-" na tela em um laáo eterno
*/
void far tic()
{
     while(1) printf("tic-");
}

/*
* Corotina tac escreve a string "tac\n" na tela em um laáo eterno
*/

void far tac()
{
     while(1) printf("tac\n");
}
/*
* Corotina escalador alterna a execuá∆o das corotinas tic e tac
* a cada interrupá∆o do timer.
*/
void far escalador()
{
     p_est->p_origem = desc;
     p_est->num_vetor = 8;
     while(1) {
              iotransfer();
              disable();
              if(p_est->p_destino == dtic) p_est->p_destino = dtac;
              else p_est->p_destino = dtic;
              enable();
     }
}

/*
* Ponto de entrada do programa : aloca dinamicamente e inicializa descritores
* para corotinas e tranfere a execuá∆o para a corotina escalador.
*/
int main() {
    dmain = cria_desc();
    dtic = cria_desc();
    dtac = cria_desc();
    desc = cria_desc();
    newprocess(tic,dtic);
    newprocess(tac,dtac);
    newprocess(escalador,desc);
    transfer(dmain,desc);
    return 0;
}