/*
 *----------------------------------------------------------------------
 *    micro T-Kernel 3.0 BSP 2.0
 *
 *    Copyright (C) 2024-2026 by Ken Sakamura.
 *    This software is distributed under the T-License 2.2.
 *----------------------------------------------------------------------
 *
 *    Released by TRON Forum(http://www.tron.org) at 2026/12.
 *
 *----------------------------------------------------------------------
 */

/*
 *	sysdef.h
 *
 *	System dependencies definition (MCX C444 depended)
 *	Included also from assembler program.
 */

#ifndef _MTKBSP_SYS_SYSDEF_DEPEND_CPU_H_
#define _MTKBSP_SYS_SYSDEF_DEPEND_CPU_H_

#include <sys/machine.h>

/* CPU Core-dependent definition */
#include <sys/sysdepend/nxp_mcux/cpu/core/armv6m/sysdef.h>

/* ------------------------------------------------------------------------ */
/*
 * Internal Memory (Main RAM)
 */

/* MCX C444 Internal SRAM 0x1FFFE000 - 0x20005FFF  (Size 32KB: 8KB SRAM_L + 24KB SRAM_U) */
#define INTERNAL_RAM_START      0x1FFFE000
#define INTERNAL_RAM_SIZE       0x00008000

#define INTERNAL_RAM_END        (INTERNAL_RAM_START+INTERNAL_RAM_SIZE)

/* ------------------------------------------------------------------------ */
/*
 * System Timer clock
 */

/* Settable interval range (millisecond) */
#define MIN_TIMER_PERIOD	1
#define MAX_TIMER_PERIOD	50

/* ------------------------------------------------------------------------ */
/*
 * Number of Interrupt vectors
 */
#define N_SYSVEC		16	/* Number of System Exceptions */
#define N_INTVEC		32	/* Number of Interrupt vectors */

/*
 * Exception vector table alignment
 *   48 vectors * 4 bytes = 192 bytes -> 256-byte aligned for Cortex-M0+ VTOR
 */
#define EXCTBL_ALIGN		256

/*
 * The number of the implemented bit width for priority value fields.
 *   MCXC444 (__NVIC_PRIO_BITS = 2)
 */
#define INTPRI_BITWIDTH		2

/* ------------------------------------------------------------------------ */
/*
 * Interrupt Priority Levels (0: highest .. 3: lowest)
 */
#define INTPRI_MAX_EXTINT_PRI	1	/* Highest Ext. interrupt level */
#define INTPRI_SVC		0	/* SVCall */
#define INTPRI_SYSTICK		1	/* SysTick */
#define INTPRI_PENDSV		3	/* PendSV */

/*
 * Time-event handler interrupt level
 */
#define TIMER_INTLEVEL		0

/* ------------------------------------------------------------------------ */
/*
 * Coprocessor (Cortex-M0+ has no FPU / DSP)
 */
#define CPU_HAS_FPU		0
#define CPU_HAS_DSP		0
#define NUM_COPROCESSOR		0

/* ------------------------------------------------------------------------ */
/*
 * GPIO
 */
#define MTK_GPIOA_BASE	0x400FF000
#define MTK_GPIOB_BASE	0x400FF040
#define MTK_GPIOC_BASE	0x400FF080
#define MTK_GPIOD_BASE	0x400FF0C0
#define MTK_GPIOE_BASE	0x400FF100

#define GPIO_PDOR(n)	(MTK_GPIO##n##_BASE + 0x00)
#define GPIO_PSOR(n)	(MTK_GPIO##n##_BASE + 0x04)
#define GPIO_PCOR(n)	(MTK_GPIO##n##_BASE + 0x08)
#define GPIO_PTOR(n)	(MTK_GPIO##n##_BASE + 0x0C)
#define GPIO_PDIR(n)	(MTK_GPIO##n##_BASE + 0x10)
#define GPIO_PDDR(n)	(MTK_GPIO##n##_BASE + 0x14)

/* ------------------------------------------------------------------------ */
/*
 * Physical timer (for MCX C444)
 */
#define CPU_HAS_PTMR	0

#endif /* _MTKBSP_SYS_SYSDEF_DEPEND_CPU_H_ */
