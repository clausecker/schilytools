/* @(#)scsi_cmds.h	1.19 15/10/19 Copyright 1998,1999,2015 Heiko Eissfeldt, Copyright 2004-2013 J. Schilling */
/*
 * header file for scsi_cmds.c
 */
/*
 * The contents of this file are subject to the terms of the
 * Common Development and Distribution License, Version 1.0 only
 * (the "License").  You may not use this file except in compliance
 * with the License.
 *
 * See the file CDDL.Schily.txt in this distribution for details.
 * A copy of the CDDL is also available via the Internet at
 * http://www.opensource.org/licenses/cddl1.txt
 *
 * When distributing Covered Code, include this CDDL HEADER in each
 * file and include the License file CDDL.Schily.txt from this distribution.
 */

#ifndef	_SCSI_CMDS_H
#define	_SCSI_CMDS_H

extern	int		accepts_fua_bit;
extern	unsigned char	density;
extern	unsigned char	orgmode4;
extern	unsigned char	orgmode10;
extern	unsigned char	orgmode11;

extern	int	SCSI_emulated_ATAPI_on(SCSI *scgp);
extern	unsigned char *ScsiInquiry(SCSI *scgp);
extern	int	TestForMedium(SCSI *scgp);
extern	void	SpeedSelectSCSIMMC(SCSI *scgp, unsigned speed);
extern	void	SpeedSelectSCSIYamaha(SCSI *scgp, unsigned speed);
extern	void	SpeedSelectSCSISony(SCSI *scgp, unsigned speed);
extern	void	SpeedSelectSCSIPhilipsCDD2600(SCSI *scgp, unsigned speed);
extern	void	SpeedSelectSCSINEC(SCSI *scgp, unsigned speed);
extern	void	SpeedSelectSCSIToshiba(SCSI *scgp, unsigned speed);
extern	subq_chnl *ReadSubQSCSI(SCSI *scgp, unsigned char sq_format,
			unsigned char ltrack);
extern	subq_chnl *ReadSubChannelsSony(SCSI *scgp, unsigned lSector);
extern	subq_chnl *ReadSubChannelsFallbackMMC(SCSI *scgp, unsigned lSector);
extern	subq_chnl *ReadStandardSub(SCSI *scgp, unsigned lSector);
extern	int	ReadCddaMMC12(SCSI *scgp, UINT4 *p, unsigned lSector,
			unsigned SectorBurstVal);
extern	int	ReadCddaMMC12_C2(SCSI *scgp, UINT4 *p, unsigned lSector,
			unsigned SectorBurstVal);
extern	int	ReadCdda12Matsushita(SCSI *scgp, UINT4 *p, unsigned lSector,
			unsigned SectorBurstVal);
extern	int	ReadCdda12(SCSI *scgp, UINT4 *p, unsigned lSector,
			unsigned SecorBurstVal);
extern	int	ReadCdda12_C2(SCSI *scgp, UINT4 *p, unsigned lSector,
			unsigned SecorBurstVal);
extern	int	ReadCdda10(SCSI *scgp, UINT4 *p, unsigned lSector,
			unsigned SecorBurstVal);
extern	int	ReadStandard(SCSI *scgp, UINT4 *p, unsigned lSector,
			unsigned SctorBurstVal);
extern	int	ReadStandardData(SCSI *scgp, UINT4 *p, unsigned lSector,
			unsigned SctorBurstVal);
extern	int	ReadCddaFallbackMMC(SCSI *scgp, UINT4 *p, unsigned lSector,
			unsigned SctorBurstVal);
extern	int	ReadCddaFallbackMMC_C2(SCSI *scgp, UINT4 *p, unsigned lSector,
			unsigned SctorBurstVal);
extern	int	ReadCddaNoFallback_C2(SCSI *scgp, UINT4 *p, unsigned lSector,
			unsigned SctorBurstVal);
extern	int	ReadCddaSubSony(SCSI *scgp, UINT4 *p, unsigned lSector,
			unsigned SectorBurstVal);
extern	int	ReadCddaSub96Sony(SCSI *scgp, UINT4 *p, unsigned lSector,
			unsigned SectorBurstVal);
extern	int	ReadCddaSubMMC12(SCSI *scgp, UINT4 *p, unsigned lSector,
			unsigned SectorBurstVal);
extern	unsigned ReadTocSony(SCSI *scgp);
extern	unsigned ReadTocMMC(SCSI *scgp);
extern	unsigned ReadTocSCSI(SCSI *scgp);
extern	unsigned ReadFirstSessionTOCSony(SCSI *scgp);
extern	unsigned ReadFirstSessionTOCMMC(SCSI *scgp);
extern	void	ReadTocTextSCSIMMC(SCSI *scgp);
extern	int	Play_atSCSI(SCSI *scgp, unsigned int from_sector,
			unsigned int sectors);
extern	int	StopPlaySCSI(SCSI *scgp);
extern	void	EnableCddaModeSelect(SCSI *scgp, int fAudioMode,
			unsigned uSectorsize);
extern	int	set_sectorsize(SCSI *scgp, unsigned int secsize);
extern	unsigned int get_orig_sectorsize(SCSI *scgp, unsigned char *m4,
			unsigned char *m10, unsigned char *m11);
extern	int	heiko_mmc(SCSI *scgp);
extern	void	init_scsibuf(SCSI *scgp, long amt);
extern	int	myscsierr(SCSI *scgp);

#endif	/* _SCSI_CMDS_H */
