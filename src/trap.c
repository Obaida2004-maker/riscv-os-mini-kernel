#include <stdint.h>
#include <string.h>
#include "platform.h"
#include "trap.h"

void ecrit_car(uint32_t lig, uint32_t col, char c);
int sprintf(char *str, const char *format, ...);

#define IT_FREQ 20u

static volatile uint64_t ticks = 0;

static uint64_t timer_read(void)
{
    volatile uint32_t *lo = (volatile uint32_t *)(uintptr_t)CLINT_TIMER_LOW;
    volatile uint32_t *hi = (volatile uint32_t *)(uintptr_t)CLINT_TIMER_HI;

    uint32_t h1, l, h2;
    do {
        h1 = *hi;
        l  = *lo;
        h2 = *hi;
    } while (h1 != h2);

    return ((uint64_t)h1 << 32) | l;
}

static void timer_write_cmp(uint64_t val)
{
    volatile uint32_t *lo = (volatile uint32_t *)(uintptr_t)CLINT_TIMER_CMP_LO;
    volatile uint32_t *hi = (volatile uint32_t *)(uintptr_t)CLINT_TIMER_CMP_HI;

    *hi = 0xFFFFFFFFu;
    *lo = (uint32_t)(val & 0xFFFFFFFFu);
    *hi = (uint32_t)(val >> 32);
}

static void timer_arm_next(void)
{
    uint64_t delta = (uint64_t)(TIMER_FREQ / IT_FREQ);
    timer_write_cmp(timer_read() + delta);
}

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

void init_traitant(void (*traitant)(void))
{
    __asm__ volatile("csrw mtvec, %0" :: "r"(traitant));
}

void enable_timer(void)
{
    timer_arm_next();
    __asm__ volatile("csrs mie, %0" :: "r"(1UL << IRQ_M_TMR));
}

uint32_t nbr_secondes(void)
{
    return (uint32_t)(ticks / IT_FREQ);
}

void trap_handler(uint64_t mcause, uint64_t mie, uint64_t mip)
{
    (void)mie;
    (void)mip;

    uint64_t cause = mcause & 0x7FFFFFFFFFFFFFFFULL;

    if (cause == IRQ_M_TMR) {
        timer_arm_next();
        ticks++;

        uint32_t s = nbr_secondes();
        uint32_t h = s / 3600;
        uint32_t m = (s % 3600) / 60;
        uint32_t sec = s % 60;

        char buf[16];
        sprintf(buf, "[%02u:%02u:%02u]", h, m, sec);
        affiche_haut_droite(buf);
    }
}