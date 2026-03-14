#include "platform.h"
#include "processus.h"
#include <stdint.h>
#include <string.h>
#include "font.h"
#include "ctype.h"
#include "cpu.h"

#define MAX_PROC 10



struct  processus tab[MAX_PROC];

static uint64_t pid_suiv=0;

struct  processus* actif;


int64_t mon_pid(){
    return actif->pid;
}

char *mon_nom(){
    return actif->nom;
}

void init_proc(){

    memset(tab,0,sizeof(tab));

    tab[0].pid=0;
    strcpy(tab[0].nom,"idle");
    tab[0].etat_proc=ELU;
    memset(tab[0].registre,0,sizeof(tab[0].registre));
    actif = &tab[0];
    pid_suiv=1;

}

int64_t cree_processus(void code(), char *nom){
    if (pid_suiv >= MAX_PROC)
    {
        return -1;
    }
    int64_t ret=pid_suiv;
    tab[pid_suiv].pid = pid_suiv;
    strcpy(tab[pid_suiv].nom, nom);
    tab[pid_suiv].etat_proc = ACTIVABLE;
    memset(tab[pid_suiv].registre, 0, sizeof(tab[pid_suiv].registre));
    tab[pid_suiv].registre[0] = (uint64_t)code;
    tab[pid_suiv].registre[1] = (uint64_t)&tab[pid_suiv].pile[TAILLE_PILE];

    pid_suiv++;
    return ret;
    
}

void idle()
{
    for (;;) {
        printf("[%s] pid = %i\n", mon_nom(), mon_pid());
        enable_it();
        hlt();
        disable_it();
    }
}

void proc1() {
    for (;;) {
        printf("[%s] pid = %i\n", mon_nom(), mon_pid());
        enable_it();
        hlt();
        disable_it();
    }
}

void proc2() {
    for (;;) {
        printf("[%s] pid = %i\n", mon_nom(), mon_pid());
        enable_it();
        hlt();
        disable_it();
    }
}

void proc3() {
    for (;;) {
        printf("[%s] pid = %i\n", mon_nom(), mon_pid());
        enable_it();
        hlt();
        disable_it();
    }
}

void ordonnance(void)
{
    uint64_t p = (actif->pid + 1) % pid_suiv;

    struct processus *ancien = actif;
    struct processus *nouveau = &tab[p];

    ancien->etat_proc = ACTIVABLE;
    nouveau->etat_proc = ELU;
    actif = nouveau;

    ctx_sw(ancien->registre, nouveau->registre);
}
