#include "platform.h"
#include "processus.h"
#include <stdint.h>
#include <string.h>
#include "font.h"
#include "ctype.h"
#include "cpu.h"
#include "trap.h"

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
        enable_it();
        hlt();
        disable_it();
    }
}

void proc1()
{
    for (;;) {
        printf("[temps = %u] processus %s pid = %i\n",
               nbr_secondes(),
               mon_nom(),
               mon_pid());
        dors(2);
    }
}

void proc2()
{
    for (;;) {
        printf("[temps = %u] processus %s pid = %i\n",
               nbr_secondes(),
               mon_nom(),
               mon_pid());
        dors(3);
    }
}

void proc3()
{
    for (;;) {
        printf("[temps = %u] processus %s pid = %i\n",
               nbr_secondes(),
               mon_nom(),
               mon_pid());
        dors(5);
    }
}

void dors(uint64_t nbr_secs){
    if (actif->pid == 0) {
        return;
    }
    actif->etat_proc=ENDORMI;
    actif->temps_reveille=nbr_secs+nbr_secondes();
    ordonnance();
}


void ordonnance(void)
{
    struct processus *ancien = actif;

    /* réveiller les processus dont l'heure est arrivée */
    for (unsigned i = 1; i < pid_suiv; i++)
    {
        if (tab[i].etat_proc == ENDORMI &&
            tab[i].temps_reveille <= nbr_secondes())
        {
            tab[i].etat_proc = ACTIVABLE;
        }
    }

    /* si l'ancien etait ELU, il redevient ACTIVABLE */
    if (ancien->etat_proc == ELU) {
        ancien->etat_proc = ACTIVABLE;
    }

    /* chercher d'abord un processus utilisateur activable (pid >= 1) */
    uint64_t p = actif->pid;
    int trouve = 0;

    for (unsigned i = 1; i < pid_suiv; i++) {
        p++;
        if (p >= pid_suiv) {
            p = 1;   /* on boucle seulement sur les processus 1..pid_suiv-1 */
        }

        if (tab[p].etat_proc == ACTIVABLE) {
            trouve = 1;
            break;
        }
    }

    /* si aucun processus utilisateur n'est activable, on prend idle */
    if (!trouve) {
        p = 0;
    }

    struct processus *nouveau = &tab[p];

    if (nouveau == ancien) {
        nouveau->etat_proc = ELU;
        actif = nouveau;
        return;
    }

    nouveau->etat_proc = ELU;
    actif = nouveau;

    ctx_sw(ancien->registre, nouveau->registre);
}
