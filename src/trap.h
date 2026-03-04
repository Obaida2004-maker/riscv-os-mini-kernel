#ifndef __TRAP_H__
#define __TRAP_H__

#include <stdint.h>

/* fonction assembleur */
extern void mon_traitant(void);

/* fonctions de trap.c */
void init_traitant(void (*traitant)());
void enable_timer(void);
void trap_handler(uint64_t mcause, uint64_t mie, uint64_t mip);
uint32_t nbr_secondes(void);

#endif