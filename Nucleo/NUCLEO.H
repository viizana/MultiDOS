#include <system.h>
typedef struct desc_p {
        char id[32];
        enum {ATIVO,TERMINADO,BLOQUEADO} estado;
        PTR_DESC contexto;
        struct desc_p *prox_s;
        struct desc_p *prox;

}DESCRITOR_PROC;
typedef DESCRITOR_PROC* PTR_DESC_PROC;
typedef struct semaforo{
        int s;
        PTR_DESC_PROC q;
}semaforo;
extern void far cria_processo(const char *id,void far (*proc)());
extern void far dispara_sistema();
extern void far termina_processo();
extern void far P(struct semaforo *sem);
extern void far V(struct semaforo *sem);
extern void far inicia_semaforo(struct semaforo *sem,int n);