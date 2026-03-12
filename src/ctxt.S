.section .text
.globl ctx_sw
.align 2

# registre[0]  = ra
# registre[1]  = sp
# registre[2]  = gp
# registre[3]  = tp
# registre[4]  = s0
# registre[5]  = s1
# registre[6]  = s2
# registre[7]  = s3
# registre[8]  = s4
# registre[9]  = s5
# registre[10] = s6
# registre[11] = s7
# registre[12] = s8
# registre[13] = s9
# registre[14] = s10
# registre[15] = s11
# registre[16] = mepc
# registre[17] = mstatus

ctx_sw:
    # sauvegarde ancien contexte dans a0
    sd ra, 0(a0)
    sd sp, 8(a0)
    sd gp, 16(a0)
    sd tp, 24(a0)
    sd s0, 32(a0)
    sd s1, 40(a0)
    sd s2, 48(a0)
    sd s3, 56(a0)
    sd s4, 64(a0)
    sd s5, 72(a0)
    sd s6, 80(a0)
    sd s7, 88(a0)
    sd s8, 96(a0)
    sd s9, 104(a0)
    sd s10, 112(a0)
    sd s11, 120(a0)

    csrr t0, mepc
    sd t0, 128(a0)

    csrr t0, mstatus
    sd t0, 136(a0)

    # restauration nouveau contexte depuis a1
    ld ra, 0(a1)
    ld sp, 8(a1)
    ld gp, 16(a1)
    ld tp, 24(a1)
    ld s0, 32(a1)
    ld s1, 40(a1)
    ld s2, 48(a1)
    ld s3, 56(a1)
    ld s4, 64(a1)
    ld s5, 72(a1)
    ld s6, 80(a1)
    ld s7, 88(a1)
    ld s8, 96(a1)
    ld s9, 104(a1)
    ld s10, 112(a1)
    ld s11, 120(a1)

    ld t0, 128(a1)
    csrw mepc, t0

    ld t0, 136(a1)
    csrw mstatus, t0

    ret