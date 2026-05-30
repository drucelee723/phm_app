/**
 * @file
 * @brief               Macros for accesing particular bits of save status words.
 * @par "Archive:"      EC1_LIB_DIS32_VRS00727
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              frantisek.kosta@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------

#ifndef DIS32_ERR_MEM_H
#define DIS32_ERR_MEM_H

#include "dis32_archive.h"

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------

/* Error flags: */
#define fErrF1Mem_0  ((T_DIS_STATUS_BITS *) &nErrF1Mem)->fBit0
#define fErrF1Mem_1  ((T_DIS_STATUS_BITS *) &nErrF1Mem)->fBit1
#define fErrF1Mem_2  ((T_DIS_STATUS_BITS *) &nErrF1Mem)->fBit2
#define fErrF1Mem_3  ((T_DIS_STATUS_BITS *) &nErrF1Mem)->fBit3
#define fErrF1Mem_4  ((T_DIS_STATUS_BITS *) &nErrF1Mem)->fBit4
#define fErrF1Mem_5  ((T_DIS_STATUS_BITS *) &nErrF1Mem)->fBit5
#define fErrF1Mem_6  ((T_DIS_STATUS_BITS *) &nErrF1Mem)->fBit6
#define fErrF1Mem_7  ((T_DIS_STATUS_BITS *) &nErrF1Mem)->fBit7
#define fErrF1Mem_8  ((T_DIS_STATUS_BITS *) &nErrF1Mem)->fBit8
#define fErrF1Mem_9  ((T_DIS_STATUS_BITS *) &nErrF1Mem)->fBit9
#define fErrF1Mem_10 ((T_DIS_STATUS_BITS *) &nErrF1Mem)->fBit10
#define fErrF1Mem_11 ((T_DIS_STATUS_BITS *) &nErrF1Mem)->fBit11
#define fErrF1Mem_12 ((T_DIS_STATUS_BITS *) &nErrF1Mem)->fBit12
#define fErrF1Mem_13 ((T_DIS_STATUS_BITS *) &nErrF1Mem)->fBit13
#define fErrF1Mem_14 ((T_DIS_STATUS_BITS *) &nErrF1Mem)->fBit14
#define fErrF1Mem_15 ((T_DIS_STATUS_BITS *) &nErrF1Mem)->fBit15

#define fErrF2Mem_0  ((T_DIS_STATUS_BITS *) &nErrF2Mem)->fBit0
#define fErrF2Mem_1  ((T_DIS_STATUS_BITS *) &nErrF2Mem)->fBit1
#define fErrF2Mem_2  ((T_DIS_STATUS_BITS *) &nErrF2Mem)->fBit2
#define fErrF2Mem_3  ((T_DIS_STATUS_BITS *) &nErrF2Mem)->fBit3
#define fErrF2Mem_4  ((T_DIS_STATUS_BITS *) &nErrF2Mem)->fBit4
#define fErrF2Mem_5  ((T_DIS_STATUS_BITS *) &nErrF2Mem)->fBit5
#define fErrF2Mem_6  ((T_DIS_STATUS_BITS *) &nErrF2Mem)->fBit6
#define fErrF2Mem_7  ((T_DIS_STATUS_BITS *) &nErrF2Mem)->fBit7
#define fErrF2Mem_8  ((T_DIS_STATUS_BITS *) &nErrF2Mem)->fBit8
#define fErrF2Mem_9  ((T_DIS_STATUS_BITS *) &nErrF2Mem)->fBit9
#define fErrF2Mem_10 ((T_DIS_STATUS_BITS *) &nErrF2Mem)->fBit10
#define fErrF2Mem_11 ((T_DIS_STATUS_BITS *) &nErrF2Mem)->fBit11
#define fErrF2Mem_12 ((T_DIS_STATUS_BITS *) &nErrF2Mem)->fBit12
#define fErrF2Mem_13 ((T_DIS_STATUS_BITS *) &nErrF2Mem)->fBit13
#define fErrF2Mem_14 ((T_DIS_STATUS_BITS *) &nErrF2Mem)->fBit14
#define fErrF2Mem_15 ((T_DIS_STATUS_BITS *) &nErrF2Mem)->fBit15

#define fErrF3Mem_0  ((T_DIS_STATUS_BITS *) &nErrF3Mem)->fBit0
#define fErrF3Mem_1  ((T_DIS_STATUS_BITS *) &nErrF3Mem)->fBit1
#define fErrF3Mem_2  ((T_DIS_STATUS_BITS *) &nErrF3Mem)->fBit2
#define fErrF3Mem_3  ((T_DIS_STATUS_BITS *) &nErrF3Mem)->fBit3
#define fErrF3Mem_4  ((T_DIS_STATUS_BITS *) &nErrF3Mem)->fBit4
#define fErrF3Mem_5  ((T_DIS_STATUS_BITS *) &nErrF3Mem)->fBit5
#define fErrF3Mem_6  ((T_DIS_STATUS_BITS *) &nErrF3Mem)->fBit6
#define fErrF3Mem_7  ((T_DIS_STATUS_BITS *) &nErrF3Mem)->fBit7
#define fErrF3Mem_8  ((T_DIS_STATUS_BITS *) &nErrF3Mem)->fBit8
#define fErrF3Mem_9  ((T_DIS_STATUS_BITS *) &nErrF3Mem)->fBit9
#define fErrF3Mem_10 ((T_DIS_STATUS_BITS *) &nErrF3Mem)->fBit10
#define fErrF3Mem_11 ((T_DIS_STATUS_BITS *) &nErrF3Mem)->fBit11
#define fErrF3Mem_12 ((T_DIS_STATUS_BITS *) &nErrF3Mem)->fBit12
#define fErrF3Mem_13 ((T_DIS_STATUS_BITS *) &nErrF3Mem)->fBit13
#define fErrF3Mem_14 ((T_DIS_STATUS_BITS *) &nErrF3Mem)->fBit14
#define fErrF3Mem_15 ((T_DIS_STATUS_BITS *) &nErrF3Mem)->fBit15

#define fErrF4Mem_0  ((T_DIS_STATUS_BITS *) &nErrF4Mem)->fBit0
#define fErrF4Mem_1  ((T_DIS_STATUS_BITS *) &nErrF4Mem)->fBit1
#define fErrF4Mem_2  ((T_DIS_STATUS_BITS *) &nErrF4Mem)->fBit2
#define fErrF4Mem_3  ((T_DIS_STATUS_BITS *) &nErrF4Mem)->fBit3
#define fErrF4Mem_4  ((T_DIS_STATUS_BITS *) &nErrF4Mem)->fBit4
#define fErrF4Mem_5  ((T_DIS_STATUS_BITS *) &nErrF4Mem)->fBit5
#define fErrF4Mem_6  ((T_DIS_STATUS_BITS *) &nErrF4Mem)->fBit6
#define fErrF4Mem_7  ((T_DIS_STATUS_BITS *) &nErrF4Mem)->fBit7
#define fErrF4Mem_8  ((T_DIS_STATUS_BITS *) &nErrF4Mem)->fBit8
#define fErrF4Mem_9  ((T_DIS_STATUS_BITS *) &nErrF4Mem)->fBit9
#define fErrF4Mem_10 ((T_DIS_STATUS_BITS *) &nErrF4Mem)->fBit10
#define fErrF4Mem_11 ((T_DIS_STATUS_BITS *) &nErrF4Mem)->fBit11
#define fErrF4Mem_12 ((T_DIS_STATUS_BITS *) &nErrF4Mem)->fBit12
#define fErrF4Mem_13 ((T_DIS_STATUS_BITS *) &nErrF4Mem)->fBit13
#define fErrF4Mem_14 ((T_DIS_STATUS_BITS *) &nErrF4Mem)->fBit14
#define fErrF4Mem_15 ((T_DIS_STATUS_BITS *) &nErrF4Mem)->fBit15

#define fErrF5Mem_0  ((T_DIS_STATUS_BITS *) &nErrF5Mem)->fBit0
#define fErrF5Mem_1  ((T_DIS_STATUS_BITS *) &nErrF5Mem)->fBit1
#define fErrF5Mem_2  ((T_DIS_STATUS_BITS *) &nErrF5Mem)->fBit2
#define fErrF5Mem_3  ((T_DIS_STATUS_BITS *) &nErrF5Mem)->fBit3
#define fErrF5Mem_4  ((T_DIS_STATUS_BITS *) &nErrF5Mem)->fBit4
#define fErrF5Mem_5  ((T_DIS_STATUS_BITS *) &nErrF5Mem)->fBit5
#define fErrF5Mem_6  ((T_DIS_STATUS_BITS *) &nErrF5Mem)->fBit6
#define fErrF5Mem_7  ((T_DIS_STATUS_BITS *) &nErrF5Mem)->fBit7
#define fErrF5Mem_8  ((T_DIS_STATUS_BITS *) &nErrF5Mem)->fBit8
#define fErrF5Mem_9  ((T_DIS_STATUS_BITS *) &nErrF5Mem)->fBit9
#define fErrF5Mem_10 ((T_DIS_STATUS_BITS *) &nErrF5Mem)->fBit10
#define fErrF5Mem_11 ((T_DIS_STATUS_BITS *) &nErrF5Mem)->fBit11
#define fErrF5Mem_12 ((T_DIS_STATUS_BITS *) &nErrF5Mem)->fBit12
#define fErrF5Mem_13 ((T_DIS_STATUS_BITS *) &nErrF5Mem)->fBit13
#define fErrF5Mem_14 ((T_DIS_STATUS_BITS *) &nErrF5Mem)->fBit14
#define fErrF5Mem_15 ((T_DIS_STATUS_BITS *) &nErrF5Mem)->fBit15

#define fErrF6Mem_0  ((T_DIS_STATUS_BITS *) &nErrF6Mem)->fBit0
#define fErrF6Mem_1  ((T_DIS_STATUS_BITS *) &nErrF6Mem)->fBit1
#define fErrF6Mem_2  ((T_DIS_STATUS_BITS *) &nErrF6Mem)->fBit2
#define fErrF6Mem_3  ((T_DIS_STATUS_BITS *) &nErrF6Mem)->fBit3
#define fErrF6Mem_4  ((T_DIS_STATUS_BITS *) &nErrF6Mem)->fBit4
#define fErrF6Mem_5  ((T_DIS_STATUS_BITS *) &nErrF6Mem)->fBit5
#define fErrF6Mem_6  ((T_DIS_STATUS_BITS *) &nErrF6Mem)->fBit6
#define fErrF6Mem_7  ((T_DIS_STATUS_BITS *) &nErrF6Mem)->fBit7
#define fErrF6Mem_8  ((T_DIS_STATUS_BITS *) &nErrF6Mem)->fBit8
#define fErrF6Mem_9  ((T_DIS_STATUS_BITS *) &nErrF6Mem)->fBit9
#define fErrF6Mem_10 ((T_DIS_STATUS_BITS *) &nErrF6Mem)->fBit10
#define fErrF6Mem_11 ((T_DIS_STATUS_BITS *) &nErrF6Mem)->fBit11
#define fErrF6Mem_12 ((T_DIS_STATUS_BITS *) &nErrF6Mem)->fBit12
#define fErrF6Mem_13 ((T_DIS_STATUS_BITS *) &nErrF6Mem)->fBit13
#define fErrF6Mem_14 ((T_DIS_STATUS_BITS *) &nErrF6Mem)->fBit14
#define fErrF6Mem_15 ((T_DIS_STATUS_BITS *) &nErrF6Mem)->fBit15

/* Warning flags: */
#define fWarF1Mem_0  ((T_DIS_STATUS_BITS *) &nWarF1Mem)->fBit0
#define fWarF1Mem_1  ((T_DIS_STATUS_BITS *) &nWarF1Mem)->fBit1
#define fWarF1Mem_2  ((T_DIS_STATUS_BITS *) &nWarF1Mem)->fBit2
#define fWarF1Mem_3  ((T_DIS_STATUS_BITS *) &nWarF1Mem)->fBit3
#define fWarF1Mem_4  ((T_DIS_STATUS_BITS *) &nWarF1Mem)->fBit4
#define fWarF1Mem_5  ((T_DIS_STATUS_BITS *) &nWarF1Mem)->fBit5
#define fWarF1Mem_6  ((T_DIS_STATUS_BITS *) &nWarF1Mem)->fBit6
#define fWarF1Mem_7  ((T_DIS_STATUS_BITS *) &nWarF1Mem)->fBit7
#define fWarF1Mem_8  ((T_DIS_STATUS_BITS *) &nWarF1Mem)->fBit8
#define fWarF1Mem_9  ((T_DIS_STATUS_BITS *) &nWarF1Mem)->fBit9
#define fWarF1Mem_10 ((T_DIS_STATUS_BITS *) &nWarF1Mem)->fBit10
#define fWarF1Mem_11 ((T_DIS_STATUS_BITS *) &nWarF1Mem)->fBit11
#define fWarF1Mem_12 ((T_DIS_STATUS_BITS *) &nWarF1Mem)->fBit12
#define fWarF1Mem_13 ((T_DIS_STATUS_BITS *) &nWarF1Mem)->fBit13
#define fWarF1Mem_14 ((T_DIS_STATUS_BITS *) &nWarF1Mem)->fBit14
#define fWarF1Mem_15 ((T_DIS_STATUS_BITS *) &nWarF1Mem)->fBit15

#define fWarF2Mem_0  ((T_DIS_STATUS_BITS *) &nWarF2Mem)->fBit0
#define fWarF2Mem_1  ((T_DIS_STATUS_BITS *) &nWarF2Mem)->fBit1
#define fWarF2Mem_2  ((T_DIS_STATUS_BITS *) &nWarF2Mem)->fBit2
#define fWarF2Mem_3  ((T_DIS_STATUS_BITS *) &nWarF2Mem)->fBit3
#define fWarF2Mem_4  ((T_DIS_STATUS_BITS *) &nWarF2Mem)->fBit4
#define fWarF2Mem_5  ((T_DIS_STATUS_BITS *) &nWarF2Mem)->fBit5
#define fWarF2Mem_6  ((T_DIS_STATUS_BITS *) &nWarF2Mem)->fBit6
#define fWarF2Mem_7  ((T_DIS_STATUS_BITS *) &nWarF2Mem)->fBit7
#define fWarF2Mem_8  ((T_DIS_STATUS_BITS *) &nWarF2Mem)->fBit8
#define fWarF2Mem_9  ((T_DIS_STATUS_BITS *) &nWarF2Mem)->fBit9
#define fWarF2Mem_10 ((T_DIS_STATUS_BITS *) &nWarF2Mem)->fBit10
#define fWarF2Mem_11 ((T_DIS_STATUS_BITS *) &nWarF2Mem)->fBit11
#define fWarF2Mem_12 ((T_DIS_STATUS_BITS *) &nWarF2Mem)->fBit12
#define fWarF2Mem_13 ((T_DIS_STATUS_BITS *) &nWarF2Mem)->fBit13
#define fWarF2Mem_14 ((T_DIS_STATUS_BITS *) &nWarF2Mem)->fBit14
#define fWarF2Mem_15 ((T_DIS_STATUS_BITS *) &nWarF2Mem)->fBit15

#define fWarF3Mem_0  ((T_DIS_STATUS_BITS *) &nWarF3Mem)->fBit0
#define fWarF3Mem_1  ((T_DIS_STATUS_BITS *) &nWarF3Mem)->fBit1
#define fWarF3Mem_2  ((T_DIS_STATUS_BITS *) &nWarF3Mem)->fBit2
#define fWarF3Mem_3  ((T_DIS_STATUS_BITS *) &nWarF3Mem)->fBit3
#define fWarF3Mem_4  ((T_DIS_STATUS_BITS *) &nWarF3Mem)->fBit4
#define fWarF3Mem_5  ((T_DIS_STATUS_BITS *) &nWarF3Mem)->fBit5
#define fWarF3Mem_6  ((T_DIS_STATUS_BITS *) &nWarF3Mem)->fBit6
#define fWarF3Mem_7  ((T_DIS_STATUS_BITS *) &nWarF3Mem)->fBit7
#define fWarF3Mem_8  ((T_DIS_STATUS_BITS *) &nWarF3Mem)->fBit8
#define fWarF3Mem_9  ((T_DIS_STATUS_BITS *) &nWarF3Mem)->fBit9
#define fWarF3Mem_10 ((T_DIS_STATUS_BITS *) &nWarF3Mem)->fBit10
#define fWarF3Mem_11 ((T_DIS_STATUS_BITS *) &nWarF3Mem)->fBit11
#define fWarF3Mem_12 ((T_DIS_STATUS_BITS *) &nWarF3Mem)->fBit12
#define fWarF3Mem_13 ((T_DIS_STATUS_BITS *) &nWarF3Mem)->fBit13
#define fWarF3Mem_14 ((T_DIS_STATUS_BITS *) &nWarF3Mem)->fBit14
#define fWarF3Mem_15 ((T_DIS_STATUS_BITS *) &nWarF3Mem)->fBit15

#define fWarF4Mem_0  ((T_DIS_STATUS_BITS *) &nWarF4Mem)->fBit0
#define fWarF4Mem_1  ((T_DIS_STATUS_BITS *) &nWarF4Mem)->fBit1
#define fWarF4Mem_2  ((T_DIS_STATUS_BITS *) &nWarF4Mem)->fBit2
#define fWarF4Mem_3  ((T_DIS_STATUS_BITS *) &nWarF4Mem)->fBit3
#define fWarF4Mem_4  ((T_DIS_STATUS_BITS *) &nWarF4Mem)->fBit4
#define fWarF4Mem_5  ((T_DIS_STATUS_BITS *) &nWarF4Mem)->fBit5
#define fWarF4Mem_6  ((T_DIS_STATUS_BITS *) &nWarF4Mem)->fBit6
#define fWarF4Mem_7  ((T_DIS_STATUS_BITS *) &nWarF4Mem)->fBit7
#define fWarF4Mem_8  ((T_DIS_STATUS_BITS *) &nWarF4Mem)->fBit8
#define fWarF4Mem_9  ((T_DIS_STATUS_BITS *) &nWarF4Mem)->fBit9
#define fWarF4Mem_10 ((T_DIS_STATUS_BITS *) &nWarF4Mem)->fBit10
#define fWarF4Mem_11 ((T_DIS_STATUS_BITS *) &nWarF4Mem)->fBit11
#define fWarF4Mem_12 ((T_DIS_STATUS_BITS *) &nWarF4Mem)->fBit12
#define fWarF4Mem_13 ((T_DIS_STATUS_BITS *) &nWarF4Mem)->fBit13
#define fWarF4Mem_14 ((T_DIS_STATUS_BITS *) &nWarF4Mem)->fBit14
#define fWarF4Mem_15 ((T_DIS_STATUS_BITS *) &nWarF4Mem)->fBit15

#define fWarF5Mem_0  ((T_DIS_STATUS_BITS *) &nWarF5Mem)->fBit0
#define fWarF5Mem_1  ((T_DIS_STATUS_BITS *) &nWarF5Mem)->fBit1
#define fWarF5Mem_2  ((T_DIS_STATUS_BITS *) &nWarF5Mem)->fBit2
#define fWarF5Mem_3  ((T_DIS_STATUS_BITS *) &nWarF5Mem)->fBit3
#define fWarF5Mem_4  ((T_DIS_STATUS_BITS *) &nWarF5Mem)->fBit4
#define fWarF5Mem_5  ((T_DIS_STATUS_BITS *) &nWarF5Mem)->fBit5
#define fWarF5Mem_6  ((T_DIS_STATUS_BITS *) &nWarF5Mem)->fBit6
#define fWarF5Mem_7  ((T_DIS_STATUS_BITS *) &nWarF5Mem)->fBit7
#define fWarF5Mem_8  ((T_DIS_STATUS_BITS *) &nWarF5Mem)->fBit8
#define fWarF5Mem_9  ((T_DIS_STATUS_BITS *) &nWarF5Mem)->fBit9
#define fWarF5Mem_10 ((T_DIS_STATUS_BITS *) &nWarF5Mem)->fBit10
#define fWarF5Mem_11 ((T_DIS_STATUS_BITS *) &nWarF5Mem)->fBit11
#define fWarF5Mem_12 ((T_DIS_STATUS_BITS *) &nWarF5Mem)->fBit12
#define fWarF5Mem_13 ((T_DIS_STATUS_BITS *) &nWarF5Mem)->fBit13
#define fWarF5Mem_14 ((T_DIS_STATUS_BITS *) &nWarF5Mem)->fBit14
#define fWarF5Mem_15 ((T_DIS_STATUS_BITS *) &nWarF5Mem)->fBit15

#define fWarF6Mem_0  ((T_DIS_STATUS_BITS *) &nWarF6Mem)->fBit0
#define fWarF6Mem_1  ((T_DIS_STATUS_BITS *) &nWarF6Mem)->fBit1
#define fWarF6Mem_2  ((T_DIS_STATUS_BITS *) &nWarF6Mem)->fBit2
#define fWarF6Mem_3  ((T_DIS_STATUS_BITS *) &nWarF6Mem)->fBit3
#define fWarF6Mem_4  ((T_DIS_STATUS_BITS *) &nWarF6Mem)->fBit4
#define fWarF6Mem_5  ((T_DIS_STATUS_BITS *) &nWarF6Mem)->fBit5
#define fWarF6Mem_6  ((T_DIS_STATUS_BITS *) &nWarF6Mem)->fBit6
#define fWarF6Mem_7  ((T_DIS_STATUS_BITS *) &nWarF6Mem)->fBit7
#define fWarF6Mem_8  ((T_DIS_STATUS_BITS *) &nWarF6Mem)->fBit8
#define fWarF6Mem_9  ((T_DIS_STATUS_BITS *) &nWarF6Mem)->fBit9
#define fWarF6Mem_10 ((T_DIS_STATUS_BITS *) &nWarF6Mem)->fBit10
#define fWarF6Mem_11 ((T_DIS_STATUS_BITS *) &nWarF6Mem)->fBit11
#define fWarF6Mem_12 ((T_DIS_STATUS_BITS *) &nWarF6Mem)->fBit12
#define fWarF6Mem_13 ((T_DIS_STATUS_BITS *) &nWarF6Mem)->fBit13
#define fWarF6Mem_14 ((T_DIS_STATUS_BITS *) &nWarF6Mem)->fBit14
#define fWarF6Mem_15 ((T_DIS_STATUS_BITS *) &nWarF6Mem)->fBit15

/* Info flags: */
#define fInfF1Mem_0  ((T_DIS_STATUS_BITS *) &nInfF1Mem)->fBit0
#define fInfF1Mem_1  ((T_DIS_STATUS_BITS *) &nInfF1Mem)->fBit1
#define fInfF1Mem_2  ((T_DIS_STATUS_BITS *) &nInfF1Mem)->fBit2
#define fInfF1Mem_3  ((T_DIS_STATUS_BITS *) &nInfF1Mem)->fBit3
#define fInfF1Mem_4  ((T_DIS_STATUS_BITS *) &nInfF1Mem)->fBit4
#define fInfF1Mem_5  ((T_DIS_STATUS_BITS *) &nInfF1Mem)->fBit5
#define fInfF1Mem_6  ((T_DIS_STATUS_BITS *) &nInfF1Mem)->fBit6
#define fInfF1Mem_7  ((T_DIS_STATUS_BITS *) &nInfF1Mem)->fBit7
#define fInfF1Mem_8  ((T_DIS_STATUS_BITS *) &nInfF1Mem)->fBit8
#define fInfF1Mem_9  ((T_DIS_STATUS_BITS *) &nInfF1Mem)->fBit9
#define fInfF1Mem_10 ((T_DIS_STATUS_BITS *) &nInfF1Mem)->fBit10
#define fInfF1Mem_11 ((T_DIS_STATUS_BITS *) &nInfF1Mem)->fBit11
#define fInfF1Mem_12 ((T_DIS_STATUS_BITS *) &nInfF1Mem)->fBit12
#define fInfF1Mem_13 ((T_DIS_STATUS_BITS *) &nInfF1Mem)->fBit13
#define fInfF1Mem_14 ((T_DIS_STATUS_BITS *) &nInfF1Mem)->fBit14
#define fInfF1Mem_15 ((T_DIS_STATUS_BITS *) &nInfF1Mem)->fBit15

#define fInfF2Mem_0  ((T_DIS_STATUS_BITS *) &nInfF2Mem)->fBit0
#define fInfF2Mem_1  ((T_DIS_STATUS_BITS *) &nInfF2Mem)->fBit1
#define fInfF2Mem_2  ((T_DIS_STATUS_BITS *) &nInfF2Mem)->fBit2
#define fInfF2Mem_3  ((T_DIS_STATUS_BITS *) &nInfF2Mem)->fBit3
#define fInfF2Mem_4  ((T_DIS_STATUS_BITS *) &nInfF2Mem)->fBit4
#define fInfF2Mem_5  ((T_DIS_STATUS_BITS *) &nInfF2Mem)->fBit5
#define fInfF2Mem_6  ((T_DIS_STATUS_BITS *) &nInfF2Mem)->fBit6
#define fInfF2Mem_7  ((T_DIS_STATUS_BITS *) &nInfF2Mem)->fBit7
#define fInfF2Mem_8  ((T_DIS_STATUS_BITS *) &nInfF2Mem)->fBit8
#define fInfF2Mem_9  ((T_DIS_STATUS_BITS *) &nInfF2Mem)->fBit9
#define fInfF2Mem_10 ((T_DIS_STATUS_BITS *) &nInfF2Mem)->fBit10
#define fInfF2Mem_11 ((T_DIS_STATUS_BITS *) &nInfF2Mem)->fBit11
#define fInfF2Mem_12 ((T_DIS_STATUS_BITS *) &nInfF2Mem)->fBit12
#define fInfF2Mem_13 ((T_DIS_STATUS_BITS *) &nInfF2Mem)->fBit13
#define fInfF2Mem_14 ((T_DIS_STATUS_BITS *) &nInfF2Mem)->fBit14
#define fInfF2Mem_15 ((T_DIS_STATUS_BITS *) &nInfF2Mem)->fBit15

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------

#endif // DIS32_ERR_MEM_H

