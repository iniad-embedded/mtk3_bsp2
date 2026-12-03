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
 *	syslib.h
 *
 *	micro T-Kernel System Library (ARMv6-M core)
 */

#ifndef _MTKBSP_TK_SYSLIB_DEPEND_CORE_H_
#define _MTKBSP_TK_SYSLIB_DEPEND_CORE_H_

#include <tk/errno.h>
#include <sys/sysdef.h>

/*----------------------------------------------------------------------*/
/*
 * CPU interrupt control for ARMv6-M.
 *	ARMv6-M does not have a BASEPRI register, so interrupt disable/enable
 *	is controlled via the PRIMASK register.
 */

IMPORT void set_primask(UW intsts);	/* Set PRIMASK register */
IMPORT UW get_primask(void);		/* Get PRIMASK register */
IMPORT UW disint(void);			/* Disable interrupt */

#define DI(intsts)		( (intsts) = disint() )
#define EI(intsts)		( set_primask(intsts) )
#define isDI(intsts)		( ((intsts) & 1U) != 0 )

#define INTLEVEL_DI		(0)
#define INTLEVEL_EI		(255)

/*
 * Interrupt priority value conversion (ARMv6-M has no subpriority)
 */
#define INTPRI_GROUP(pri, subpri)	((pri) << (8 - INTPRI_BITWIDTH))

/* ------------------------------------------------------------------------ */
/*
 * Convert to interrupt definition number
 *
 * For backward compatibility.
 *	INTVEC has been obsoleted since micro T-Kernel 2.0.
 */
#define DINTNO(intvec)	(intvec)

/* ------------------------------------------------------------------------ */
/*
 * I/O port access
 *	for memory mapped I/O
 */
Inline void out_d( UW port, UD data )
{
	*(_UD*)port = data;
}
Inline void out_w( UW port, UW data )
{
	*(_UW*)port = data;
}
Inline void out_h( UW port, UH data )
{
	*(_UH*)port = data;
}
Inline void out_b( UW port, UB data )
{
	*(_UB*)port = data;
}

Inline UD in_d( UW port )
{
	return *(_UD*)port;
}
Inline UW in_w( UW port )
{
	return *(_UW*)port;
}
Inline UH in_h( UW port )
{
	return *(_UH*)port;
}
Inline UB in_b( UW port )
{
	return *(_UB*)port;
}

#endif /* _MTKBSP_TK_SYSLIB_DEPEND_CORE_H_ */
