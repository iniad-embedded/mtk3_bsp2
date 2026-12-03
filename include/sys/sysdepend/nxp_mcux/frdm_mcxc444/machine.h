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
 *	machine.h
 *
 *	Machine type definition (FRDM-MCXC444)
 */

#ifndef _MTKBSP_SYS_SYSDEPEND_MACHINE_H_
#define _MTKBSP_SYS_SYSDEPEND_MACHINE_H_

/*
 * [TYPE]_[CPU]		TARGET SYSTEM
 * CPU_xxxx		CPU type
 * CPU_CORE_xxx		CPU core type
 */

/* ----- FRDM-MCXC444 (CPU: MCXC444VLH) definition ----- */
#define MTKBSP_MPCXPRESSO		1	/* Target system   : MPCXpresso */
#define MTKBSP_FRDM_MCXC444		1	/* Target Board    : FRDM-MCXC444 */

#define MTKBSP_CPU_MCXC4xx		1	/* Target CPU type : MCX C4xx group */
#define MTKBSP_CPU_MCXC444		1	/* Target CPU      : MCX C444 */

#define MTKBSP_CPU_CORE_ARMV6M		1	/* Target CPU-Core type : ARMv6-M */
#define MTKBSP_CPU_CORE_ACM0P		1	/* Target CPU-Core      : ARM Cortex-M0+ */

#define KNL_SYSDEP_PATH	sysdepend/nxp_mcux		/* Kernel sysdepend path */

#define TARGET_DIR	nxp_mcux/frdm_mcxc444		/* Sysdepend-Directory name */
#define TARGET_GRP_DIR	nxp_mcux			/* Sysdepend-Group-Directory name */
#define TARGET_CPU_DIR	mcxc444				/* Sysdepend-CPU-Directory name */

/*
 **** CPU Core depended profile (ARMv6-M)
 */
#include <sys/sysdepend/nxp_mcux/cpu/core/armv6m/machine.h>

#endif /* _MTKBSP_SYS_SYSDEPEND_MACHINE_H_ */
