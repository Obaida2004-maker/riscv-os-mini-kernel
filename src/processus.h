#ifndef __PROCESSUS_H__
#define __PROCESSUS_H__

#include <stdint.h>

#define TAILLE_CHAINE 20
#define TAILLE_PILE 4096
#define NB_REGISTRES 18


typedef enum {
    ELU = 0,
    ACTIVABLE,
    ENDORMI
} etat;

struct processus
{
    int64_t pid;
    char nom[TAILLE_CHAINE];
    etat etat_proc;
    uint64_t registre[NB_REGISTRES];
    uint64_t pile[TAILLE_PILE];
    uint64_t temps_reveille;
};



void init_proc(void);
int64_t cree_processus(void code(), char *nom);
void ordonnance(void);
int64_t mon_pid(void);
char *mon_nom(void);
void idle();
void proc1();
void proc2();
void proc3();
void dors(uint64_t nbr_secs);
void ctx_sw(uint64_t *ancien, uint64_t *nouveau);

#endif