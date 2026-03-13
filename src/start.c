#include <stdint.h>
#include <stdio.h>
#include <cpu.h>
#include "trap.h"
#include "screen.h"
#include "processus.h"

/* on peut s'entrainer a utiliser GDB avec ce code de base */
/* par exemple afficher les valeurs de n et res avec la commande display */
/* une fonction bien connue */
uint32_t fact(uint32_t n)
{
    uint32_t res;
    if (n <= 1) {
        res = 1;
    } else {
        res = fact(n - 1) * n;
    }
    return res;
}

void idle()
{
    for (;;) {
        printf("[%s] pid = %i\n", mon_nom(), mon_pid());
        ordonnance();
    }
}

void proc1() {
    for (;;) {
        printf("[%s] pid = %i\n", mon_nom(), mon_pid());
        ordonnance();
    }
}

void kernel_start()
{

    
    init_uart();
    printf("> Test [printf UART] (1/1)\n");
    init_ecran();
    printf("Truc\nSalut\n1\t2\t3\nAB\bC\nBEEF\rRABBIT");
    for (int i=0;i<90;i++) {printf("%d\n",i);}
    printf("Hello\n");
    printf("\f");
    
    init_proc();
    cree_processus(proc1,"proc1");
    init_traitant(mon_traitant);
    enable_timer();
    enable_it();
    
    idle();
    
    /* quand on saura gerer l'ecran, on pourra afficher x */
    
    /* on ne doit jamais sortir de kernel_start */
    while (1) {
        /* cette fonction arrete le processeur */
        hlt();
    }
}
