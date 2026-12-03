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

#ifndef	_DEV_HAL_ADC16_H_
#define	_DEV_HAL_ADC16_H_
/*
 *	hal_adc16.h
 *	A/DC (ADC16) device driver (NXP MCUXpresso)
 */

/*----------------------------------------------------------------------
 * A/DC Device
 */
#define DEV_HAL_ADC16_0		0

/*----------------------------------------------------------------------
 * Attribute data
 */
#ifndef TDN_HAL_ADC_MODE
#define TDN_HAL_ADC_MODE	(-100)	// A/DC Mode
#endif

/*----------------------------------------------------------------------
 * Device driver initialization and registration
 */
IMPORT ER dev_init_hal_adc16( UW unit, ADC_Type *base );

#endif	/* _DEV_HAL_ADC16_H_ */
