    .section .gbaheader, "ax"
    .arm
    .global _start
_start:
    b       rom_entry

    /* Space reserved for Nintendo logo + cartridge header (0x04..0xBF) */
    /* Patched accurately by tools/gba_fix.py */
    .fill   0xBC, 1, 0x00

    .text
    .arm
    .global rom_entry
rom_entry:
    /* Disable interrupts while setting up stacks */
    mov     r0, #0x4000000
    mov     r1, #0
    str     r1, [r0, #0x208]     /* REG_IME = 0 */

    /* Configure Wait State Control for fast Game Pak ROM + prefetch */
    ldr     r0, =0x04000204
    ldr     r1, =0x4317
    strh    r1, [r0]

    /* Set IRQ stack pointer */
    mov     r0, #0x12
    msr     cpsr_c, r0
    ldr     sp, =__sp_irq

    /* Set System (USR) stack pointer */
    mov     r0, #0x1F
    msr     cpsr_c, r0
    ldr     sp, =__sp_usr

    /* Copy .data from ROM (LMA) to IWRAM/EWRAM (VMA) */
    ldr     r0, =__data_lma
    ldr     r1, =__data_start
    ldr     r2, =__data_end
copy_data_loop:
    cmp     r1, r2
    bge     copy_data_done
    ldr     r3, [r0], #4
    str     r3, [r1], #4
    b       copy_data_loop
copy_data_done:

    /* Copy .iwram from ROM to IWRAM */
    ldr     r0, =__iwram_lma
    ldr     r1, =__iwram_start
    ldr     r2, =__iwram_end
copy_iwram_loop:
    cmp     r1, r2
    bge     copy_iwram_done
    ldr     r3, [r0], #4
    str     r3, [r1], #4
    b       copy_iwram_loop
copy_iwram_done:

    /* Zero .bss */
    ldr     r0, =__bss_start
    ldr     r1, =__bss_end
    mov     r2, #0
zero_bss_loop:
    cmp     r0, r1
    bge     zero_bss_done
    str     r2, [r0], #4
    b       zero_bss_loop
zero_bss_done:

    /* Zero .sbss / ewram bss */
    ldr     r0, =__ewram_bss_start
    ldr     r1, =__ewram_bss_end
    mov     r2, #0
zero_ebss_loop:
    cmp     r0, r1
    bge     zero_ebss_done
    str     r2, [r0], #4
    b       zero_ebss_loop
zero_ebss_done:

    /* Jump to main() (Thumb interwork safe) */
    ldr     r0, =main
    bx      r0

hang:
    b       hang
