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
 *	System dependencies definition (ARMv6-M)
 *	Included also from assembler program.
 */

#ifndef _MTKBSP_SYS_SYSDEF_DEPEND_CORE_H_
#define _MTKBSP_SYS_SYSDEF_DEPEND_CORE_H_

/*
 * Program status register (PSR)
 */
#define PSR_N		0x80000000	/* Condition flag Negative */
#define PSR_Z		0x40000000	/* Zero */
#define PSR_C		0x20000000	/* Carry */
#define PSR_V		0x10000000	/* Overflow */

#define PSR_INT_MSK	0x0000003F	/* Interrupt status mask (6-bit IPSR) */

/* Exception model */
#define EXP_M(n)	(n)			/* Exception model */
#define EXP_USR		EXP_M(0)		/* User mode, No Exception */
#define EXP_RST		EXP_M(1)		/* Reset */
#define EXP_NMI		EXP_M(2)		/* Non Maskable Interrupt */
#define EXP_HDF		EXP_M(3)		/* HardFault */
#define EXP_SVC		EXP_M(11)		/* SVCall */
#define EXP_PSV		EXP_M(14)		/* PendSV */
#define EXP_STK		EXP_M(15)		/* SysTick */
#define EXP_EXT(n)	(EXP_M(16) + (n))	/* External interrupt */

/* ------------------------------------------------------------------------ */

/*
 * NVIC register - System Control Block (ARMv6-M)
 */
#define SCB_ICSR	0xE000ED04
#define SCB_VTOR	0xE000ED08
#define SCB_AIRCR	0xE000ED0C

#define SCB_SCR		0xE000ED10
#define SCB_CCR		0xE000ED14
#define SCB_SHPR2	0xE000ED1C
#define SCB_SHPR3	0xE000ED20

#define ICSR_PENDSVSET	0x10000000	/* Trigger PendSV exception. */
#define ICSR_PENDSVCLR	0x08000000	/* Remove the pending state from the PendSV exception. */
#define ICSR_PENDSTCLR	0x02000000	/* SysTick Clear pending */

#define AIRCR_VECTKEY	0x05FA0000	/* AIRCR bit.31~16 VECTKEY */

/*
 * The number of the implemented bit width for priority value fields.
 * The LSB of (8 - INTPRI_BITWIDTH) bits priority value is ignored,
 * because each priority field is INTPRI_BITWIDTH bits.
 */
#define INTPRI_VAL(x)	((x) << (8 - INTPRI_BITWIDTH))

/* SHPR: System Handler Priority Register (32-bit word access only in ARMv6-M)
 *   SHPR2    SVCall    (Rsv)     (Rsv)     (Rsv)
 *   SHPR3    SysTick   PendSV    (Rsv)     (Rsv)
 */
#define SCB_SHPR2_VAL	((INTPRI_VAL(INTPRI_SVC) << 24))
#define SCB_SHPR3_VAL	((INTPRI_VAL(INTPRI_SYSTICK) << 24) | (INTPRI_VAL(INTPRI_PENDSV) << 16))

/*
 * System Timer (SysTick)
 */
#define SYST_CSR	0xE000E010	/* SysTick Control and Status */
#define SYST_RVR	0xE000E014	/* SysTick Reload value */
#define SYST_CVR	0xE000E018	/* SysTick Current value */

/*
 * NVIC (Nested Vectored Interrupt Controller, 32-bit word access only in ARMv6-M)
 */
#define NVIC_ISER_BASE	0xE000E100
#define NVIC_ISER(x)	(NVIC_ISER_BASE + (((x) / 32) << 2))

#define NVIC_ICER_BASE	0xE000E180
#define NVIC_ICER(x)	(NVIC_ICER_BASE + (((x) / 32) << 2))

#define NVIC_ISPR_BASE	0xE000E200
#define NVIC_ISPR(x)	(NVIC_ISPR_BASE + (((x) / 32) << 2))

#define NVIC_ICPR_BASE	0xE000E280
#define NVIC_ICPR(x)	(NVIC_ICPR_BASE + (((x) / 32) << 2))

/* Interrupt Priority Registers (IPR) are 32-bit word-accessible only on ARMv6-M. */
#define NVIC_IPR_BASE	0xE000E400
#define NVIC_IPR(x)	(NVIC_IPR_BASE + (((x) >> 2) << 2))

/* ------------------------------------------------------------------------ */
/*
 * Definition of minimum system stack size
 *	Minimum system stack size when setting the system stack size
 *	per task by 'tk_cre_tsk().'
 *	This size must be larger than the size of SStackFrame.
 */
#define MIN_SYS_STACK_SIZE	128

/*
 * Default task system stack
 */
#define DEFAULT_SYS_STKSZ	MIN_SYS_STACK_SIZE

/* ------------------------------------------------------------------------ */

#endif /* _MTKBSP_SYS_SYSDEF_DEPEND_CORE_H_ */
