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
 *    tm_com.c
 *    T-Monitor Communication low-level device driver (FRDM-MCXC444)
 */
#include <tk/tkernel.h>

#if USE_TMONITOR
#include <mtkernel/lib/libtm/libtm.h>

#ifdef MTKBSP_FRDM_MCXC444
#if TM_COM_SERIAL_DEV

#include "fsl_debug_console.h"

/*
 *	Use MCUXpresso Debug function
 */

EXPORT void tm_snd_dat( const UB* buf, INT size )
{
	while(size--) {
		PRINTF("%c", *buf++);
	}
}

EXPORT void tm_rcv_dat( UB* buf, INT size )
{
	(void)buf;
	(void)size;
}

EXPORT void tm_com_init(void)
{
}

#endif /* TM_COM_SERIAL_DEV */
#endif /* MTKBSP_FRDM_MCXC444 */
#endif /* USE_TMONITOR */
