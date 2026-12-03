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
#include <config_bsp/nxp_mcux/config_bsp.h>

#ifdef MTKBSP_MPCXPRESSO
#if DEVCNF_USE_HAL_ADC16

#include "peripherals.h"
#include "fsl_adc16.h"

#include <tk/tkernel.h>
#include <tk/device.h>

#include <sysdepend/nxp_mcux/cpu_status.h>
#include <mtkernel/kernel/knlinc/tstdlib.h>
#include <mtkernel/device/common/drvif/msdrvif.h>
#include "hal_adc16_cnf.h"

/*
 *	hal_adc16.c
 *	A/DC (ADC16) device driver (NXP MCUXpresso)
 */

/*---------------------------------------------------------------------*/
/* A/DC Device driver Control block
 */
typedef struct {
	ADC_Type		*base;		// ADC16 peripheral base address

	ID			devid;		// Device ID
	UW			unit;		// Unit no
	UINT			omode;		// Open mode
	ER			err;		// Error code that occurred during interrupt processing
	ID			evtmbfid;	// MBF ID for event notification
	UW			val;		// A/DC converted data
} T_HAL_ADC16_DCB;

/* Interrupt detection flag */
LOCAL ID	id_flgid = 0;
LOCAL T_CFLG	id_flg	= {
			.flgatr		= TA_TFIFO | TA_WMUL,
			.iflgptn	= 0,
};

#if TK_SUPPORT_MEMLIB
LOCAL T_HAL_ADC16_DCB	*dev_adc16_cb[DEV_HAL_ADC16_UNITNM];
#define		get_dcb_ptr(unit)	(dev_adc16_cb[unit])
#else
LOCAL T_HAL_ADC16_DCB	dev_adc16_cb[DEV_HAL_ADC16_UNITNM];
#define		get_dcb_ptr(unit)	(&dev_adc16_cb[unit])
#endif

/*---------------------------------------------------------------------*/
/* Attribute data control
 */
LOCAL ER read_atr(T_HAL_ADC16_DCB *p_dcb, T_DEVREQ *req)
{
	(void)p_dcb;
	(void)req;
	return E_PAR;
}

LOCAL ER write_atr(T_HAL_ADC16_DCB *p_dcb, T_DEVREQ *req)
{
	(void)p_dcb;
	(void)req;
	return E_PAR;
}

/*---------------------------------------------------------------------*/
/* Device-specific data control
 */

/* ADC16 IRQ Callback function */
LOCAL void HAL_ADC16_Callback(UW unit)
{
	T_HAL_ADC16_DCB	*p_dcb;

	ENTER_TASK_INDEPENDENT

	p_dcb = get_dcb_ptr(unit);
	if(p_dcb != NULL && p_dcb->base != NULL) {
		/* Reading the result register also clears the COCO flag */
		p_dcb->val = ADC16_GetChannelConversionValue(p_dcb->base, 0U);
		p_dcb->err = E_OK;
		tk_set_flg(id_flgid, 1U << unit);
	}

	LEAVE_TASK_INDEPENDENT
}

/* HAL ADC16 IRQ Handler */
void ADC0_IRQHandler(void)
{
	HAL_ADC16_Callback(0);
}

LOCAL ER read_data(T_HAL_ADC16_DCB *p_dcb, T_DEVREQ *req)
{
	adc16_channel_config_t	ch_cfg;
	UINT			wflgptn, rflgptn;
	ER			err;

	if(req->size == 0) {
		req->asize = 1;
		return E_OK;
	}
	if(req->start > 31) {
		return E_PAR;
	}

	wflgptn = 1U << p_dcb->unit;
	tk_clr_flg(id_flgid, ~wflgptn);

	ch_cfg.channelNumber = (uint32_t)req->start;
	ch_cfg.enableInterruptOnConversionCompleted = true;
#if defined(FSL_FEATURE_ADC16_HAS_DIFF_MODE) && FSL_FEATURE_ADC16_HAS_DIFF_MODE
	ch_cfg.enableDifferentialConversion = false;
#endif

	/* Writing SC1[0] starts a software-triggered single conversion */
	ADC16_SetChannelConfig(p_dcb->base, 0U, &ch_cfg);

	err = tk_wai_flg(id_flgid, wflgptn, TWF_ANDW | TWF_BITCLR, &rflgptn, DEV_HAL_ADC16_TMOUT);
	if(err >= E_OK) {
		err = p_dcb->err;
		if(err >= E_OK) {
			*(UW*)(req->buf) = p_dcb->val;
			req->asize = 1;
		}
	}
	return err;
}

LOCAL ER write_data(T_HAL_ADC16_DCB *p_dcb, T_DEVREQ *req)
{
	(void)p_dcb;
	(void)req;
	return E_RONLY;
}

/*----------------------------------------------------------------------
 * mSDI I/F function
 */
/*
 * Open device
 */
LOCAL ER dev_adc16_openfn( ID devid, UINT omode, T_MSDI *p_msdi )
{
	T_HAL_ADC16_DCB	*p_dcb;

	(void)devid;
	p_dcb = (T_HAL_ADC16_DCB*)(p_msdi->dmsdi.exinf);
	if(p_dcb->base == NULL) return E_IO;

	p_dcb->omode = omode;

	return E_OK;
}

/*
 * Close Device
 */
LOCAL ER dev_adc16_closefn( ID devid, UINT option, T_MSDI *p_msdi )
{
	(void)devid;
	(void)option;
	(void)p_msdi;
	return E_OK;
}

/*
 * Read Device
 */
LOCAL ER dev_adc16_readfn( T_DEVREQ *req, T_MSDI *p_msdi )
{
	T_HAL_ADC16_DCB	*p_dcb;
	ER		err;

	p_dcb = (T_HAL_ADC16_DCB*)(p_msdi->dmsdi.exinf);
	if(p_dcb->base == NULL) return E_IO;

	if(req->start >= 0) {
		err = read_data(p_dcb, req);	// Device specific data
	} else {
		err = read_atr(p_dcb, req);	// Device attribute data
	}
	return err;
}

/*
 * Write Device
 */
LOCAL ER dev_adc16_writefn( T_DEVREQ *req, T_MSDI *p_msdi )
{
	T_HAL_ADC16_DCB	*p_dcb;
	ER		rtn;

	p_dcb = (T_HAL_ADC16_DCB*)(p_msdi->dmsdi.exinf);
	if(p_dcb->base == NULL) return E_IO;

	if(req->start >= 0) {
		rtn = write_data(p_dcb, req);	// Device specific data
	} else {
		rtn = write_atr(p_dcb, req);	// Device attribute data
	}
	return rtn;
}

/*
 * Event Device
 */
LOCAL ER dev_adc16_eventfn( INT evttyp, void *evtinf, T_MSDI *p_msdi )
{
	(void)evttyp;
	(void)evtinf;
	(void)p_msdi;
	return E_NOSPT;
}

/*----------------------------------------------------------------------
 * Device driver initialization and registration
 */
EXPORT ER dev_init_hal_adc16( UW unit, ADC_Type *base )
{
	T_HAL_ADC16_DCB	*p_dcb;
	T_IDEV		idev;
	T_MSDI		*p_msdi;
	T_DMSDI		dmsdi;
	ER		err;
	INT		i;

	if( unit >= DEV_HAL_ADC16_UNITNM ) return E_PAR;

#if TK_SUPPORT_MEMLIB
	p_dcb = (T_HAL_ADC16_DCB*)Kmalloc(sizeof(T_HAL_ADC16_DCB));
	if( p_dcb == NULL ) return E_NOMEM;
	dev_adc16_cb[unit] = p_dcb;
#else
	p_dcb = &dev_adc16_cb[unit];
#endif

	if( id_flgid <= 0 ) {
		id_flgid = tk_cre_flg(&id_flg);
		if( id_flgid <= E_OK ) {
			err = (ER)id_flgid;
			goto err_1;
		}
	}

	/* Device registration information */
	dmsdi.exinf	= p_dcb;
	dmsdi.drvatr	= 0;			/* Driver attributes */
	dmsdi.devatr	= TDK_UNDEF;		/* Device attributes */
	dmsdi.nsub	= 0;			/* Number of sub units */
	dmsdi.blksz	= 1;			/* Unique data block size (-1 = unknown) */
	dmsdi.openfn	= dev_adc16_openfn;
	dmsdi.closefn	= dev_adc16_closefn;
	dmsdi.readfn	= dev_adc16_readfn;
	dmsdi.writefn	= dev_adc16_writefn;
	dmsdi.eventfn	= dev_adc16_eventfn;

	knl_strcpy((char*)dmsdi.devnm, DEVNAME_HAL_ADC16);
	i = knl_strlen(DEVNAME_HAL_ADC16);
	dmsdi.devnm[i]   = (UB)('a' + unit);
	dmsdi.devnm[i+1] = 0;

	err = msdi_def_dev(&dmsdi, &idev, &p_msdi);
	if( err != E_OK ) goto err_1;

	p_dcb->base	= base;
	p_dcb->devid	= p_msdi->devid;
	p_dcb->unit	= unit;
	p_dcb->evtmbfid	= idev.evtmbfid;

	return E_OK;

err_1:
#if TK_SUPPORT_MEMLIB
	Kfree(p_dcb);
#endif
	return err;
}

#endif	/* DEVCNF_USE_HAL_ADC16 */
#endif	/* MTKBSP_MPCXPRESSO */
