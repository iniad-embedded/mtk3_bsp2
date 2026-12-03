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

#include <sys/machine.h>
#if defined(MTKBSP_MPCXPRESSO) && defined(MTKBSP_CPU_CORE_ARMV6M)

/*
 *	int_armv6m.c
 *
 *	Interrupt controller (ARMv6-M)
 */

#include <tk/tkernel.h>

#include "int_armv6m.h"

/*----------------------------------------------------------------------*/
/*
 * CPU Interrupt Control for ARM Cortex-M0+.
 */

/*
 * Set PRIMASK register
 */
EXPORT void set_primask(UW intsts)
{
	Asm("msr primask, %0":: "r"(intsts));
	Asm("isb");
}

/*
 * Get PRIMASK register
 */
EXPORT UW get_primask(void)
{
	UW	primask;

	Asm("mrs %0, primask": "=r"(primask));
	return primask;
}

/*
 * Disable interrupt
 */
EXPORT UW disint(void)
{
	UW	intsts;

	Asm("mrs %0, primask\n\t"
	    "cpsid i": "=r"(intsts));
	return intsts;
}

/*----------------------------------------------------------------------*/
/*
 * Interrupt controller (NVIC) Control
 */

/*
 * Enable interrupt for NVIC
 */
EXPORT void EnableInt_nvic( UINT intno, INT level )
{
	UINT	imask;
	UW	shift, reg;

	DI(imask);
	/* Set interrupt priority level (ARMv6-M NVIC IPR requires 32-bit word access). */
	shift = (intno & 0x03U) * 8U;
	reg = *(_UW*)(NVIC_IPR(intno));
	reg &= ~(0xFFUL << shift);
	reg |= ((UW)INTPRI_GROUP(level, 0) & 0xFFUL) << shift;
	*(_UW*)(NVIC_IPR(intno)) = reg;

	/* Enables the specified interrupt. */
	*(_UW*)(NVIC_ISER(intno)) = (0x01U << (intno % 32));

	EI(imask);
}

/*----------------------------------------------------------------------*/
/*
 * Interrupt control API
 */

/*
 * Enable interrupt
 */
EXPORT void EnableInt( UINT intno, INT level )
{
	if( intno <= MAX_NVIC_INTNO ) {
		EnableInt_nvic( intno, level );
	}
}

/*
 * Disable interrupt
 */
EXPORT void DisableInt( UINT intno )
{
	if( intno <= MAX_NVIC_INTNO ) {
		DisableInt_nvic( intno );
	}
}

/*
 * Clear interrupt
 */
EXPORT void ClearInt( UINT intno )
{
	if( intno <= MAX_NVIC_INTNO ) {
		ClearInt_nvic( intno );
	}
}

/*
 * Issue EOI to interrupt controller
 */
EXPORT void EndOfInt( UINT intno )
{
	(void)intno;
	/* No operation. */
}

/*
 * Check active state
 */
EXPORT BOOL CheckInt( UINT intno )
{
	BOOL rtncd;

	if( intno <= MAX_NVIC_INTNO ) {
		rtncd = CheckInt_nvic( intno );
	} else {
		rtncd = FALSE;
	}
	return rtncd;
}

/*
 * Set interrupt mode
 */
EXPORT void SetIntMode( UINT intno, UINT mode )
{
	(void)intno;
	(void)mode;
	/* No operation */
}

#endif /* defined(MTKBSP_MPCXPRESSO) && defined(MTKBSP_CPU_CORE_ARMV6M) */
