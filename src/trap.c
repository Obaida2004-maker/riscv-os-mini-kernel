#include <stdint.h>
#include <string.h>
#include "platform.h"
#include "trap.h"

/* fonctions écran (partie 1) */
void ecrit_car(uint32_t lig, uint32_t col, char c);

/* mini libc : sprintf */
int sprintf(char *str, const char *format, ...);

/* fréquence des interruptions (si ton TP donne une valeur, change ici) */
#define IT_FREQ 10u

static uint64_t ticks = 0;

/* lecture/écriture CLINT (sans volatile, simple) */
static uint64_t timer_read(void)
{
    uint64_t *t = (uint64_t *)(uintptr_t)CLINT_TIMER;
    return *t;
}

static void timer_write_cmp(uint64_t val)
{
    uint64_t *cmp = (uint64_t *)(uintptr_t)CLINT_TIMER_CMP;
    *cmp = val;
}

/* acquittement + prochaine interruption */
static void timer_arm_next(void)
{
    uint64_t delta = (uint64_t)(TIMER_FREQ / IT_FREQ);
    timer_write_cmp(timer_read() + delta);
}

/* affiche une chaine en haut à droite (ligne 0) */
static void affiche_haut_droite(const char *s)
{
    uint32_t nb_col = DISPLAY_WIDTH / 8;
    uint32_t len = (uint32_t)strlen(s);
    if (len > nb_col) len = nb_col;

    uint32_t start = nb_col - len;
    for (uint32_t i = 0; i < len; i++) {
        ecrit_car(0, start + i, s[i]);
    }
}

/* 1) init mtvec */
void init_traitant(void (*traitant)())
{
    __asm__("csrw mtvec, %0" :: "r"(traitant));
}

/* 2) enable timer interrupt (mie bit 7) + première IT */
void enable_timer(void)
{
    timer_arm_next();

    uint64_t mask = (1ULL << 7);
    __asm__("csrs mie, %0" :: "r"(mask));
}

/* 3) secondes depuis démarrage */
uint32_t nbr_secondes(void)
{
    return (uint32_t)(ticks / IT_FREQ);
}

/* 4) trap handler appelé par traitant.S */
void trap_handler(uint64_t mcause, uint64_t mie, uint64_t mip)
{
    (void)mie;
    (void)mip;

    /* bit 63 => interruption */
    uint64_t is_it = mcause >> 63;
    uint64_t cause = mcause & 0x7FFFFFFFFFFFFFFFULL;

    if (is_it && cause == 7) {
        /* acquitter au début */
        timer_arm_next();

        ticks++;
        char buf[16];
        uint32_t s = (uint32_t)(ticks / IT_FREQ);
        uint32_t h = s / 3600;
        uint32_t m = (s % 3600) / 60;
        uint32_t sec = s % 60;

        sprintf(buf, "[%02u:%02u:%02u]", h, m, sec);
        
        
        
        affiche_haut_droite(buf);
    }
}