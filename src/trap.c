#include <stdint.h>
#include <string.h>
#include "platform.h"
#include "trap.h"

/* fonctions écran (partie 1) */
void ecrit_car(uint32_t lig, uint32_t col, char c);

/* mini libc : sprintf */
int sprintf(char *str, const char *format, ...);

/* fréquence des interruptions */
#define IT_FREQ 10u

static volatile uint64_t ticks = 0;

/* lecture de mtime */
static uint64_t timer_read(void)
{
    volatile uint64_t *t = (volatile uint64_t *)(uintptr_t)CLINT_TIMER;
    return *t;
}

/* écriture de mtimecmp */
static void timer_write_cmp(uint64_t val)
{
    volatile uint64_t *cmp = (volatile uint64_t *)(uintptr_t)CLINT_TIMER_CMP;
    *cmp = val;
}

/* programme la prochaine interruption */
static void timer_arm_next(void)
{
    uint64_t delta = (uint64_t)(TIMER_FREQ / IT_FREQ);
    timer_write_cmp(timer_read() + delta);
}

/* affiche une chaîne en haut à droite */
static void affiche_haut_droite(const char *s)
{
    uint32_t nb_col = DISPLAY_WIDTH / 8;
    uint32_t len = (uint32_t)strlen(s);

    if (len > nb_col) {
        len = nb_col;
    }

    uint32_t start = nb_col - len;

    for (uint32_t i = 0; i < len; i++) {
        ecrit_car(0, start + i, s[i]);
    }
}

/* initialise mtvec avec l'adresse du traitant assembleur */
void init_traitant(void (*traitant)(void))
{
    __asm__ volatile("csrw mtvec, %0" :: "r"(traitant));
}

/* active les interruptions timer et programme la première échéance */
void enable_timer(void)
{
    uint64_t mask = (1ULL << 7);   /* bit MTIE dans mie */

    timer_arm_next();
    __asm__ volatile("csrs mie, %0" :: "r"(mask));
}

/* nombre de secondes écoulées depuis le démarrage */
uint32_t nbr_secondes(void)
{
    return (uint32_t)(ticks / IT_FREQ);
}

/* handler C appelé depuis traitant.S */
void trap_handler(uint64_t mcause, uint64_t mie, uint64_t mip)
{
    (void)mie;
    (void)mip;

    uint64_t cause = mcause & 0x7FFFFFFFFFFFFFFFULL;

    /* interruption timer machine = cause 7 */
    if (cause == 7) {
        timer_arm_next();
        ticks++;

        uint32_t s = (uint32_t)(ticks / IT_FREQ);
        uint32_t h = s / 3600;
        uint32_t m = (s % 3600) / 60;
        uint32_t sec = s % 60;

        char buf[16];
        sprintf(buf, "[%02u:%02u:%02u]", h, m, sec);
        affiche_haut_droite(buf);
    }
}