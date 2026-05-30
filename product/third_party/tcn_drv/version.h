#ifndef VERSION_H
#define VERSION_H

/* ==========================================================================
 *
 *  File      : VERSION.H
 *
 *  Purpose   : Version Information
 *              - HOST: PC
 *              - OS  : - Windows 9x       (Microsoft Visual C++ V6.0)
 *                      - Windows NT/2K/XP (Microsoft Visual C++ V6.0)
 *              - UART: MVB UART Emulation 'MDFULL'
 *
 *  Project   : TCN Driver Software for D013
 *              - MVB UART Emulation Protocol (d-000206-nnnnnn)
 *              - TCN Software Architecture   (d-000487-nnnnnn)
 *
 *  Licence   : Duagon Software Licence (see file 'licence.txt')
 *
 * --------------------------------------------------------------------------
 *
 *  (C) COPYRIGHT, Duagon GmbH, CH-8953 Dietikon, Switzerland
 *  All Rights Reserved.
 *
 * ==========================================================================
 */


/* ==========================================================================
 *
 *  Version Information:
 *  --------------------
 *
 *  - VERSION_STR_NAME    - Name of software.
 *  - VERSION_STR_IDENTNR - Duagon Identification Number
 *                          (example: d-001234-005678).
 *                          NOTE:
 *                          Always 15 characters:
 *                          - prefix         : 2 characters ('d-')
 *                          - document number: 6 characters (6 digits)
 *                          - separator      : 1 character  ('-')
 *                          - filing number  : 6 characters (6 digits)
 *
 * --------------------------------------------------------------------------
 *
 *  Remarks:
 *  --------
 *  The Version Information of the TCN Driver Software is used
 *  for element 'mvb_software_name' (STRING32, null terminated;
 *  format: "<Name> <IdentNr>") of MVB_Status object.
 *  Note: See file 'tcn_sv_m.h' for structured type 'SV_MVB_STATUS'.
 *  The <IdentNr> (i.e. VERSION_STR_IDENTNR) has a fix size of
 *  15 characters. Therefore max. 15 characters can be used for
 *  <Name> (i.e. VERSION_STR_NAME).
 *
 * ==========================================================================
 */
#define VERSION_STR_NAME    "TCN Driver D013"
#define VERSION_STR_IDENTNR "d-001791-006088"


#endif /* #ifndef VERSION_H */
