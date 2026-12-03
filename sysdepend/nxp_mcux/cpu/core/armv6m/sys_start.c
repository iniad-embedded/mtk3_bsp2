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
 *	sys_start.c (NXP MCUXpresso & ARMv6-M)
 *	Kernel start routine
 */
#include <tk/tkernel.h>
#include <kernel.h>
#include "sysdepend.h"

#include <cmsis_gcc.h>

/* Exception handler table (RAM) */
EXPORT UW knl_exctbl[N_SYSVEC + N_INTVEC]
	__attribute__((section(".mtk_exctbl"))) __attribute__((aligned(EXCTBL_ALIGN)));

EXPORT UW *knl_exctbl_o;	// Exception handler table (Origin)

EXPORT void		*knl_lowmem_top;	// Head of area (Low address)
EXPORT void		*knl_lowmem_limit;	// End of area (High address)
IMPORT const void	*__end_noinit_RAM;	// End Address of No init section

#if USE_STATIC_SYS_MEM
EXPORT UW knl_system_mem[SYSTEM_MEM_SIZE/sizeof(UW)] __attribute__((section(".mtk_sysmem")));
#endif

#if USE_DEBUG_SYSMEMINFO
EXPORT void		*knl_sysmem_top	= 0;
EXPORT void		*knl_sysmem_end	= 0;
#endif

EXPORT void knl_start_mtkernel(void)
{
	UW	*src, *top;
	INT	i;

	disint();		// Disable Interrupt

	knl_startup_hw();

	/* Copy exception handler table (ROM -> RAM) */
	src = knl_exctbl_o = (UW*)in_w(SCB_VTOR);
	top = (UW*)knl_exctbl;
	for(i = 0; i < (N_SYSVEC + N_INTVEC); i++) {
		*top++ = *src++;
	}
	out_w(SCB_VTOR, (UW)knl_exctbl);
	Asm("dsb");
	Asm("isb");

	/* Configure exception priorities (ARMv6-M: SHPR2=SVCall, SHPR3=SysTick/PendSV) */
	out_w(SCB_SHPR2, SCB_SHPR2_VAL);		// SVC pri = 0
	out_w(SCB_SHPR3, SCB_SHPR3_VAL);		// SysTick = 1, PendSV = 3

#if USE_IMALLOC
#if USE_STATIC_SYS_MEM
	knl_lowmem_top = knl_system_mem;
	knl_lowmem_limit = &knl_system_mem[SYSTEM_MEM_SIZE/sizeof(UW)];
#else
	/* Set System memory area */
	if(INTERNAL_RAM_START > SYSTEMAREA_TOP) {
		knl_lowmem_top = (UW*)INTERNAL_RAM_START;
	} else {
		knl_lowmem_top = (UW*)SYSTEMAREA_TOP;
	}
	if((UW)knl_lowmem_top < (UW)&__end_noinit_RAM) {
		knl_lowmem_top = (UW*)&__end_noinit_RAM;
	}

	if((SYSTEMAREA_END != 0) && (INTERNAL_RAM_END > CNF_SYSTEMAREA_END)) {
		knl_lowmem_limit = (UW*)(SYSTEMAREA_END - EXC_STACK_SIZE);
	} else {
		knl_lowmem_limit = (UW*)(INTERNAL_RAM_END - EXC_STACK_SIZE);
	}
#endif

#if USE_DEBUG_SYSMEMINFO
	knl_sysmem_top	= knl_lowmem_top;
	knl_sysmem_end	= knl_lowmem_limit;
#endif	// USE_DEBUG_SYSMEMINFO
#endif	// USE_IMALLOC

	/* Startup Kernel */
	knl_main();		// *** No return ***
	while(1);		// guard - infinite loops
}

#endif	/* defined(MTKBSP_MPCXPRESSO) && defined(MTKBSP_CPU_CORE_ARMV6M) */
