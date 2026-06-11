/*
* NUCLEO EXPANS‚NICO
* AUTORES: AUGUSTO, CRISTIANO E VIN÷CIUS
*/
#include <system.h>
#include <stdlib.h>
#include <string.h>
#define MAX_ID_SIZE 32 /* Tamanho m†ximo do nome do arquivo */

/* Estruturas auxiliares para verificar o uso da pilha do DOS */
typedef struct registros{
        unsigned bx1,es1; /* Registradores BX e EX */
}regis;

/* Guarda o valor dos registradores espec°ficos da ucp e permite o teste */
typedef union k{
        regis x;
        char far *y;
}APONTA_REG_CRIT;

/*
* Vari†vel guarda os valores dos registradores para verificar se
* a pilha do DOS est† em uso.
*/
APONTA_REG_CRIT a;

/*
* Descritor de processo ou bcp.
*/
typedef struct desc_p{
        char id[MAX_ID_SIZE]; /* Identificaá∆o do processo                */
        enum {ATIVO,TERMINADO,BLOQUEADO} estado;  /* Estado               */
        PTR_DESC contexto; /* Contexto (registradores, ponto de execuá∆o) */
        struct desc_p *prox_s; /* proximo da fila de sem†foros            */
        struct desc_p *prox; /* pr¢ximo da fila circular de processos     */
}DESCRITOR_PROC;

/* Ponteiro para descritor de processo */
typedef  DESCRITOR_PROC*  PTR_DESC_PROC;

/* Cabeáa da fila de processos (processo atual em execuá∆o) */
PTR_DESC_PROC prim = NULL;

/* Ponteiro para descritor da corotina escalador */
PTR_DESC desc;

/* Estrutura que define o tipo semaforo */
typedef struct semaforo{
        int s;  /* Inteiro n∆o negativo */
        PTR_DESC_PROC q; /* Cabeáa para a fila do sem†foro */
}semaforo;

/* Inicia a fila do sem†foro vazia e o valor inteiro */
void far inicia_semaforo(semaforo *sem,int n)
{
     sem->s = n; /* Inteiro n∆o negativo */
     sem->q = NULL;  /* Cabeáa para a fila do sem†foro */
}

/*
* Aloca dinamicamente um descritor de processo e inicia seus campos
* Insere o novo processo na fila circular de processos cuja cabeáa Ç prim
*/
void far cria_processo(const char *id,void far (*proc)())
{
     PTR_DESC_PROC n;  /* Novo ponteiro para descritor de processo        */
     PTR_DESC_PROC aux;/* Vari†vel auxiliar                               */
     n = malloc(sizeof(DESCRITOR_PROC)); /* Aloca ponteiro para descritor */
     strcpy(n->id,id);    /* Copia nome da string                         */
     n->estado = ATIVO;  /* Estado do processo                            */
     n->prox_s = NULL;  /* Pr¢ximo da fila do sem†foro                    */
     n->contexto= cria_desc(); /* Aloca descritor de corotina             */
     newprocess(proc,n->contexto); /* Inicia descritor de corotina        */
     /*Inserá∆o na fila*/
     /*--------------------------------------------------------------------*/
     if(prim == NULL) {     /* Se fila est† vazia muda a cabeáa da fila */
               prim = n;    /* e faáa pr¢ximo da fila ser o pr¢pro      */
               n->prox = n; /* processo.                                */
     }
     else {
          aux = prim;                  /* Sen∆o percorre a fila atÇ o  */
          while(aux->prox != prim) {   /* £ltimo processo              */
                          aux = aux->prox;
          }
          aux->prox = n;  /* pr¢ximo do £ltimo na fila Ç o novo processo */
          n->prox = prim; /* pr¢ximo do novo Ç o primeiro da fila        */
     }
     /*--------------------------------------------------------------------*/
}

/*
* Procura o pr¢ximo processo ativo na fila circular de processos
* se n∆o houver retorna NULL.
*/
PTR_DESC_PROC far procura_prox_ativo()
{
     PTR_DESC_PROC p; /* Vari†vel auxiliar        */
     p = prim->prox;  /* Apartir do pr¢ximo       */
     while(p->estado != ATIVO) {       /* Enquanto o estado n∆o Ç ativo    */
             if(p == prim) return NULL;/* Se voltou para o comeáo e        */
             p = p->prox; /* o estado n∆o Ç ativo retorna NULL sen∆o       */
     }                    /* va para o pr¢ximo                             */
     return p; /* retorna ponteiro para descritor do processo ativo        */
}
/*
* Retoma a execuá∆o do DOS restaurando o valor alterado da tabela de
* interrupá‰es.
*/
void far volta_dos() {
     disable(); /* desabilita interrupá‰es */
     setvect(8,p_est->int_anterior); /* restaura rotina de interrupá∆o do  */
     enable(); /* timer e habilita as interrupá‰es */
     exit(0);  /* Termino do programa volta pro DOS */
}

/*
* Corotina escalador escolhe os processos segundo o algoritmo round robin
* muda a tabela de interrupá‰es para usar o timer para mudar o processo
* corrente em execuá∆o. Se o serviáo 0x34 indicar que a pilha do DOS foi
* utilizada ent∆o o processo recebe mais uma fatia de tempo. Se n∆o Ç o caso
* chama a funá∆o procura_prox_ativo() para transferir a execuáao usando o
* iotransfer e a vari†vel global p_est do arquivo system.h. Se n∆o houver
* chama volta_dos()
*/
void far escalador()
{
     p_est->p_origem = desc; /* Descritor da corotina de origem para o iotransfer */
     p_est->p_destino = prim->contexto; /* Descritor da corotina destino para o iotransfer */
     p_est->num_vetor = 8; /* N£mero da interrupá∆o do timer */
     _AH = 0x34; /* Chama a rotina */
     _AL = 0x00; /* oculta do DOS  */
     geninterrupt(0x21);/* para verificar o uso da pilha do DOS e armazena */
     a.x.bx1 = _BX; /* o resultado nos registradores BX e EX */
     a.x.es1 = _ES;
     while(1) {
              iotransfer(); /* Tranfere a execuá∆o usando int do timer */
              disable(); /* para a corotina destino (escala processo) e desabilita as int */
              if(!*a.y) { /* Se DOS n∆o estiver em execuá∆o procura o prox°mo ativo */
                        if((prim = procura_prox_ativo()) == NULL) volta_dos(); /* Se n∆o houver volta pro DOS */
                        p_est->p_destino = prim->contexto; /* muda corotina */
                                                           /* de destino */
                                                           /* (escala o pr¢ximo processo) */
              }
              enable();  /* Processo corrente usou a pilha do DOS e recebe */
                         /* outra fatia */
     }
}

/*
* Tranfere a execuá∆o para o escalador
*/
void far dispara_sistema()
{
     PTR_DESC daux = cria_desc(); /* aloca descritor para a funá∆o e   */
     desc = cria_desc();   /* para o escalador */
     newprocess(escalador,desc); /* Inicia o descritor do escalador */
     transfer(daux,desc);/* Transfere a execuá∆o para a corotina escalador */
}

/*
* Marca estado do processo terminado e perde tempo atÇ a pr¢xima interrupá∆o
* do timer.
*/
void far termina_processo()
{
     disable(); /* desabilita as interrupá‰es */
     prim->estado = TERMINADO; /* muda o estado para terminado */
     enable(); /* habilita as interrupá‰es */
     while(1) ; /* perde tempo atÇ o escalonador ser chamado pela int do timer */
}
/* Implementaá∆o da primitiva P ou Down */
void far P(semaforo *sem)
{
     PTR_DESC_PROC aux; /* Vari†veis  */
     PTR_DESC_PROC p;   /* auxiliares */
     disable(); /* Desabilita as int ("devem ser indivis°veis") */
     /*-----------------------------------------------*/
     if(sem->s > 0) { /* se o semaforo n∆o for zero */
                sem->s = sem->s - 1; /* decrementa o valor do semaforo */
                enable();  /* habilita as int */
     }
     /* Insere na fila do semaforo e marca o estado como bloqueado */
     else { /* se o valor do semaforo Ç zero */
          prim->prox_s = NULL; /* proximo da fila de semaforo Ç NULL */
          if(sem->q == NULL) { /* Se fila est† vazia */
                      sem->q = prim; /* cabeáa da fila aponta o processo croorente */
          }
          else { /* Sen∆o percorre a fila do sem†foro */
               p = sem->q; /* atÇ o £ltimo */
               while(p->prox_s != NULL) p = p->prox_s;
               p->prox_s = prim; /* faáa proximo do ultimo da fila igual ao processo corrente */
          }
     /*---------------------------------------------*/
          prim->estado = BLOQUEADO; /* Muda o estado do processo */
          aux = prim; /* Armazena o processo atual */
          /* Se n∆o houver processos ativos volta pro DOS */
          if((prim = procura_prox_ativo()) == NULL) volta_dos();
          /* Sen∆o transfere a execuá∆o para o pr¢ximo processo ativo da */
          /* fila de processos                                           */
          transfer(aux->contexto,prim->contexto);
     }
}
/* Implementaá∆o da primitiva V ou UP*/
void far V(semaforo *sem)
{
     PTR_DESC_PROC aux; /* Variavel auxiliar */
     disable(); /* desabilita as int */
     if(!sem->q) { /* Se a fila do sem†foro est† vazia */
                 sem->s = sem->s + 1; /* Incrementa o valor do sem†foro */
     }

     else { /* Sen∆o retira o primeiro processo da fila do sem†foro e muda seu estado */
     /*-------------------------------------------*/
                    sem->q->estado = ATIVO; /* Muda estado do primeiro da fila */
                    aux = sem->q; /* Armazena o ponteiro para descritor do primeiro processo na fila */
                    sem->q = sem->q->prox_s; /* Muda a cabeáa da fila para o pr¢ximo */
                    aux->prox_s = NULL; /* Aquele que saiu n∆o aponta mais para o proximo da fila */
     /*------------------------------------------*/
     }
     enable(); /* habilita as interrupá‰es */
}