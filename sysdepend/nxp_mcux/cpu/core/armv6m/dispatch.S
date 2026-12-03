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
 *	dispatch.S (ARMv6-M)
 *	Dispatcher
 */

#define	_in_asm_source_

#include <sys/machine.h>
#include <config.h>
#include <config_bsp.h>
#include <tk/errno.h>
#include <sys/sysdef.h>
#include <sys/knldef.h>

/*----------------------------------------------------------------------*/
/*
 *	offset data in TCB & CTXB
 */
#define TCB_tskatr	16
#define TCB_tskctxb	24
#define CTXB_ssp	0

	.code 16
	.syntax unified
	.thumb

/* ------------------------------------------------------------------------ */
/*
 * Dispatcher
 *
 *	Contexts to save
 *	Save registers except for ssp to a stack. Save 'ssp' to TCB.
 *
 *	   High Address +---------------+
 *			| xpsr		|
 *			| pc		| Return address
 *			| lr		|
 *			| R12		|
 *			| R0-R3		|
 *			+---------------+ Save by Exception entry process.
 *			| R8 - R11	|
 *			| R4 - R7	|
 *		ssp ->	| exp_ret (lr)	|
 *	    Low Address +---------------+
 */

	.text
	.align 2
	.thumb
	.thumb_func
	.globl Csym(knl_dispatch_entry)

Csym(knl_dispatch_entry):
/*----------------- Start dispatch processing. -----------------*/
	ldr	r0, =Csym(knl_dispatch_disabled)
	movs	r1, #1
	str	r1, [r0]			// Dispatch disable

	ldr	r0, =Csym(knl_ctxtsk)
	ldr	r1, [r0]			// R1 = ctxtsk
	cmp	r1, #0
	bne	l_dispatch_000

	// Set temporal stack
	ldr	r2, =(Csym(knl_tmp_stack) + TMP_STACK_SIZE)
	mov	sp, r2

	b	l_dispatch_100

/*----------------- Save "ctxtsk" context. -----------------*/
l_dispatch_000:
	mov	r2, r10
	mov	r3, r11
	push	{r2, r3}			// Push R10, R11
	mov	r2, r8
	mov	r3, r9
	push	{r2, r3}			// Push R8, R9
	push	{r4-r7}				// Push R4-R7
	push	{lr}				// Push EXC_RETURN

	mov	r2, sp
	str	r2, [r1, #TCB_tskctxb + CTXB_ssp]	// Save 'ssp' to TCB

	movs	r2, #0
	str	r2, [r0]			// ctxtsk = NULL

/*----------------- Dispatch from "ctxtsk" to "schedtsk" -----------------*/
l_dispatch_100:
	ldr	r4, =Csym(knl_ctxtsk)		// R4 = &ctxtsk
	ldr	r5, =Csym(knl_schedtsk)		// R5 = &schedtsk
	ldr	r6, =Csym(knl_lowpow_discnt)	// R6 = &lowpow_discnt

l_dispatch_110:
	cpsid	i				// Disable interrupt

	ldr	r1, [r5]			// R1 = schedtsk
	cmp	r1, #0				// Is there 'schedtsk'?
	bne	l_dispatch_120

	/* Moves to power saving mode because there are no tasks that can be run. */
	ldr	r0, [r6]			// Is 'low_pow' disabled?
	cmp	r0, #0
	bne	l_dispatch_115
	bl	Csym(low_pow)			// call low_pow()

l_dispatch_115:
	cpsie	i				// Enable interrupt
	isb

	b	l_dispatch_110

l_dispatch_120:					// Switch to 'schedtsk'
	str	r1, [r4]			// ctxtsk = schedtsk

	ldr	r0, [r1, #TCB_tskctxb + CTXB_ssp]	// Restore 'ssp' from TCB
	mov	sp, r0

/*----------------- Restore "schedtsk" context. -----------------*/
	pop	{r0}				// Pop EXC_RETURN
	mov	lr, r0
	pop	{r4-r7}				// Restore R4-R7
	pop	{r0-r3}				// Pop R8-R11 into R0-R3
	mov	r8, r0
	mov	r9, r1
	mov	r10, r2
	mov	r11, r3

	ldr	r0, =Csym(knl_dispatch_disabled)
	movs	r1, #0
	str	r1, [r0]			// Dispatch enable

	cpsie	i				// Enable interrupt

	bx	lr

#endif	/* defined(MTKBSP_MPCXPRESSO) && defined(MTKBSP_CPU_CORE_ARMV6M) */
