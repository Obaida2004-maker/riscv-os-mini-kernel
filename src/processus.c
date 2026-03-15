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
void proc_launcher(void proc()){
    proc();
    fin_processus();
}

int64_t cree_processus(void code(), char *nom)
{
    int64_t indice = -1;

    /* 1) chercher une case MORT a reutiliser */
    for (int64_t i = 1; i < pid_suiv; i++) {
        if (tab[i].etat_proc == MORT) {
            indice = i;
            break;
        }
    }

    /* 2) sinon prendre une nouvelle case si possible */
    if (indice == -1) {
        if (pid_suiv >= MAX_PROC) {
            return -1;
        }
        indice = pid_suiv;
        pid_suiv++;
    }

    tab[indice].pid = indice;
    strcpy(tab[indice].nom, nom);
    tab[indice].etat_proc = ACTIVABLE;
    memset(tab[indice].registre, 0, sizeof(tab[indice].registre));

    /* ra : on commence dans proc_launcher */
    tab[indice].registre[0] = (uint64_t)proc_launcher;

    /* sp : sommet de pile */
    tab[indice].registre[1] = (uint64_t)&tab[indice].pile[TAILLE_PILE];

    /* a0 : argument de proc_launcher = code */
    tab[indice].registre[18] = (uint64_t)code;

    return indice;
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

void fin_processus(){
    actif->etat_proc=MORT;
    ordonnance();
}

void ordonnance(void)
{
    struct processus *ancien = actif;

    /* réveiller les processus dont l'heure est arrivée */
    for (unsigned i = 0; i < pid_suiv; i++)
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

    /* chercher le prochain processus activable en tourniquet */
    uint64_t p = actif->pid;
    int trouve = 0;

    for (unsigned i = 0; i < pid_suiv; i++) {
        p = (p + 1) % pid_suiv;

        if (tab[p].etat_proc == ACTIVABLE) {
            trouve = 1;
            break;
        }
    }

    /* sécurité : si aucun trouvé, on reste sur idle */
    if (!trouve) {
        p = 0;
    }

    struct processus *nouveau = &tab[p];
    nouveau->etat_proc = ELU;
    actif = nouveau;

    if (nouveau != ancien) {
        ctx_sw(ancien->registre, nouveau->registre);
    }
}