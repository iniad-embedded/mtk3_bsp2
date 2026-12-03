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

#ifndef	_DEV_HAL_I2C_H_
#define	_DEV_HAL_I2C_H_
/*
 *	hal_i2c.h
 *	I2C device driver (NXP MCUXpresso)
 */

/*----------------------------------------------------------------------
 * I2C Device
 */
#define DEV_HAL_I2C0		0
#define DEV_HAL_I2C1		1

/*----------------------------------------------------------------------
 * Attribute data
 */
#ifndef TDN_HAL_I2C_MODE
#define TDN_HAL_I2C_MODE	(-100)	// I2C Mode
#define TDN_HAL_I2C_TADR	(-101)	// Target Address
#define TDN_HAL_I2C_MAX		(-101)

#define HAL_I2C_MODE_CNT	(0)	// I2C Mode: Controller mode
#define HAL_I2C_MODE_TAR	(1)	// I2C Mode: Target mode
#endif

/*----------------------------------------------------------------------
 * Device driver initialization and registration
 */
IMPORT ER dev_init_hal_i2c( UW unit, I2C_Type *base );

/*----------------------------------------------------------------------
 * I2C register access support function
 */
IMPORT ER hal_i2c_read_reg( ID dd, UW sadr, UW radr, UB *data );
IMPORT ER hal_i2c_write_reg( ID dd, UW sadr, UW radr, UB data );

#endif	/* _DEV_HAL_I2C_H_ */
