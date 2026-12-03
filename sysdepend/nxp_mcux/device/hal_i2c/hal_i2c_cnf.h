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
 *	hal_i2c_cnf.h
 *	I2C device driver (NXP MCUXpresso)
 *		Device configuration file
 */
#ifndef	_DEV_HAL_I2C_CNF_H_
#define	_DEV_HAL_I2C_CNF_H_

#define DEVNAME_HAL_I2C		"hiic"
#define DEV_HAL_I2C_TMOUT	(500)

#define DEV_HAL_I2C_UNITNM	(2)	// Number of I2C units (max 26)

#endif	/* _DEV_HAL_I2C_CNF_H_ */
