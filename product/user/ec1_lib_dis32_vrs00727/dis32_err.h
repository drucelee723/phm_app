/**
 * @file
 * @brief               Macros for accesing particular bits of status words.
 * @par "Archive:"      EC1_LIB_DIS32_VRS00727
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         dis32_err.h
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              jan.narovec@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------

#ifndef DIS32_ERR_H
#define DIS32_ERR_H

#include "dis32_archive.h"

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------

/* Error flags: */
#define fErrF1_0  ((volatile T_DIS_STATUS_BITS *) &nErrF1)->fBit0
#define fErrF1_1  ((volatile T_DIS_STATUS_BITS *) &nErrF1)->fBit1
#define fErrF1_2  ((volatile T_DIS_STATUS_BITS *) &nErrF1)->fBit2
#define fErrF1_3  ((volatile T_DIS_STATUS_BITS *) &nErrF1)->fBit3
#define fErrF1_4  ((volatile T_DIS_STATUS_BITS *) &nErrF1)->fBit4
#define fErrF1_5  ((volatile T_DIS_STATUS_BITS *) &nErrF1)->fBit5
#define fErrF1_6  ((volatile T_DIS_STATUS_BITS *) &nErrF1)->fBit6
#define fErrF1_7  ((volatile T_DIS_STATUS_BITS *) &nErrF1)->fBit7
#define fErrF1_8  ((volatile T_DIS_STATUS_BITS *) &nErrF1)->fBit8
#define fErrF1_9  ((volatile T_DIS_STATUS_BITS *) &nErrF1)->fBit9
#define fErrF1_10 ((volatile T_DIS_STATUS_BITS *) &nErrF1)->fBit10
#define fErrF1_11 ((volatile T_DIS_STATUS_BITS *) &nErrF1)->fBit11
#define fErrF1_12 ((volatile T_DIS_STATUS_BITS *) &nErrF1)->fBit12
#define fErrF1_13 ((volatile T_DIS_STATUS_BITS *) &nErrF1)->fBit13
#define fErrF1_14 ((volatile T_DIS_STATUS_BITS *) &nErrF1)->fBit14
#define fErrF1_15 ((volatile T_DIS_STATUS_BITS *) &nErrF1)->fBit15

#define fErrF2_0  ((volatile T_DIS_STATUS_BITS *) &nErrF2)->fBit0
#define fErrF2_1  ((volatile T_DIS_STATUS_BITS *) &nErrF2)->fBit1
#define fErrF2_2  ((volatile T_DIS_STATUS_BITS *) &nErrF2)->fBit2
#define fErrF2_3  ((volatile T_DIS_STATUS_BITS *) &nErrF2)->fBit3
#define fErrF2_4  ((volatile T_DIS_STATUS_BITS *) &nErrF2)->fBit4
#define fErrF2_5  ((volatile T_DIS_STATUS_BITS *) &nErrF2)->fBit5
#define fErrF2_6  ((volatile T_DIS_STATUS_BITS *) &nErrF2)->fBit6
#define fErrF2_7  ((volatile T_DIS_STATUS_BITS *) &nErrF2)->fBit7
#define fErrF2_8  ((volatile T_DIS_STATUS_BITS *) &nErrF2)->fBit8
#define fErrF2_9  ((volatile T_DIS_STATUS_BITS *) &nErrF2)->fBit9
#define fErrF2_10 ((volatile T_DIS_STATUS_BITS *) &nErrF2)->fBit10
#define fErrF2_11 ((volatile T_DIS_STATUS_BITS *) &nErrF2)->fBit11
#define fErrF2_12 ((volatile T_DIS_STATUS_BITS *) &nErrF2)->fBit12
#define fErrF2_13 ((volatile T_DIS_STATUS_BITS *) &nErrF2)->fBit13
#define fErrF2_14 ((volatile T_DIS_STATUS_BITS *) &nErrF2)->fBit14
#define fErrF2_15 ((volatile T_DIS_STATUS_BITS *) &nErrF2)->fBit15

#define fErrF3_0  ((volatile T_DIS_STATUS_BITS *) &nErrF3)->fBit0
#define fErrF3_1  ((volatile T_DIS_STATUS_BITS *) &nErrF3)->fBit1
#define fErrF3_2  ((volatile T_DIS_STATUS_BITS *) &nErrF3)->fBit2
#define fErrF3_3  ((volatile T_DIS_STATUS_BITS *) &nErrF3)->fBit3
#define fErrF3_4  ((volatile T_DIS_STATUS_BITS *) &nErrF3)->fBit4
#define fErrF3_5  ((volatile T_DIS_STATUS_BITS *) &nErrF3)->fBit5
#define fErrF3_6  ((volatile T_DIS_STATUS_BITS *) &nErrF3)->fBit6
#define fErrF3_7  ((volatile T_DIS_STATUS_BITS *) &nErrF3)->fBit7
#define fErrF3_8  ((volatile T_DIS_STATUS_BITS *) &nErrF3)->fBit8
#define fErrF3_9  ((volatile T_DIS_STATUS_BITS *) &nErrF3)->fBit9
#define fErrF3_10 ((volatile T_DIS_STATUS_BITS *) &nErrF3)->fBit10
#define fErrF3_11 ((volatile T_DIS_STATUS_BITS *) &nErrF3)->fBit11
#define fErrF3_12 ((volatile T_DIS_STATUS_BITS *) &nErrF3)->fBit12
#define fErrF3_13 ((volatile T_DIS_STATUS_BITS *) &nErrF3)->fBit13
#define fErrF3_14 ((volatile T_DIS_STATUS_BITS *) &nErrF3)->fBit14
#define fErrF3_15 ((volatile T_DIS_STATUS_BITS *) &nErrF3)->fBit15

#define fErrF4_0  ((volatile T_DIS_STATUS_BITS *) &nErrF4)->fBit0
#define fErrF4_1  ((volatile T_DIS_STATUS_BITS *) &nErrF4)->fBit1
#define fErrF4_2  ((volatile T_DIS_STATUS_BITS *) &nErrF4)->fBit2
#define fErrF4_3  ((volatile T_DIS_STATUS_BITS *) &nErrF4)->fBit3
#define fErrF4_4  ((volatile T_DIS_STATUS_BITS *) &nErrF4)->fBit4
#define fErrF4_5  ((volatile T_DIS_STATUS_BITS *) &nErrF4)->fBit5
#define fErrF4_6  ((volatile T_DIS_STATUS_BITS *) &nErrF4)->fBit6
#define fErrF4_7  ((volatile T_DIS_STATUS_BITS *) &nErrF4)->fBit7
#define fErrF4_8  ((volatile T_DIS_STATUS_BITS *) &nErrF4)->fBit8
#define fErrF4_9  ((volatile T_DIS_STATUS_BITS *) &nErrF4)->fBit9
#define fErrF4_10 ((volatile T_DIS_STATUS_BITS *) &nErrF4)->fBit10
#define fErrF4_11 ((volatile T_DIS_STATUS_BITS *) &nErrF4)->fBit11
#define fErrF4_12 ((volatile T_DIS_STATUS_BITS *) &nErrF4)->fBit12
#define fErrF4_13 ((volatile T_DIS_STATUS_BITS *) &nErrF4)->fBit13
#define fErrF4_14 ((volatile T_DIS_STATUS_BITS *) &nErrF4)->fBit14
#define fErrF4_15 ((volatile T_DIS_STATUS_BITS *) &nErrF4)->fBit15

#define fErrF5_0  ((volatile T_DIS_STATUS_BITS *) &nErrF5)->fBit0
#define fErrF5_1  ((volatile T_DIS_STATUS_BITS *) &nErrF5)->fBit1
#define fErrF5_2  ((volatile T_DIS_STATUS_BITS *) &nErrF5)->fBit2
#define fErrF5_3  ((volatile T_DIS_STATUS_BITS *) &nErrF5)->fBit3
#define fErrF5_4  ((volatile T_DIS_STATUS_BITS *) &nErrF5)->fBit4
#define fErrF5_5  ((volatile T_DIS_STATUS_BITS *) &nErrF5)->fBit5
#define fErrF5_6  ((volatile T_DIS_STATUS_BITS *) &nErrF5)->fBit6
#define fErrF5_7  ((volatile T_DIS_STATUS_BITS *) &nErrF5)->fBit7
#define fErrF5_8  ((volatile T_DIS_STATUS_BITS *) &nErrF5)->fBit8
#define fErrF5_9  ((volatile T_DIS_STATUS_BITS *) &nErrF5)->fBit9
#define fErrF5_10 ((volatile T_DIS_STATUS_BITS *) &nErrF5)->fBit10
#define fErrF5_11 ((volatile T_DIS_STATUS_BITS *) &nErrF5)->fBit11
#define fErrF5_12 ((volatile T_DIS_STATUS_BITS *) &nErrF5)->fBit12
#define fErrF5_13 ((volatile T_DIS_STATUS_BITS *) &nErrF5)->fBit13
#define fErrF5_14 ((volatile T_DIS_STATUS_BITS *) &nErrF5)->fBit14
#define fErrF5_15 ((volatile T_DIS_STATUS_BITS *) &nErrF5)->fBit15

#define fErrF6_0  ((volatile T_DIS_STATUS_BITS *) &nErrF6)->fBit0
#define fErrF6_1  ((volatile T_DIS_STATUS_BITS *) &nErrF6)->fBit1
#define fErrF6_2  ((volatile T_DIS_STATUS_BITS *) &nErrF6)->fBit2
#define fErrF6_3  ((volatile T_DIS_STATUS_BITS *) &nErrF6)->fBit3
#define fErrF6_4  ((volatile T_DIS_STATUS_BITS *) &nErrF6)->fBit4
#define fErrF6_5  ((volatile T_DIS_STATUS_BITS *) &nErrF6)->fBit5
#define fErrF6_6  ((volatile T_DIS_STATUS_BITS *) &nErrF6)->fBit6
#define fErrF6_7  ((volatile T_DIS_STATUS_BITS *) &nErrF6)->fBit7
#define fErrF6_8  ((volatile T_DIS_STATUS_BITS *) &nErrF6)->fBit8
#define fErrF6_9  ((volatile T_DIS_STATUS_BITS *) &nErrF6)->fBit9
#define fErrF6_10 ((volatile T_DIS_STATUS_BITS *) &nErrF6)->fBit10
#define fErrF6_11 ((volatile T_DIS_STATUS_BITS *) &nErrF6)->fBit11
#define fErrF6_12 ((volatile T_DIS_STATUS_BITS *) &nErrF6)->fBit12
#define fErrF6_13 ((volatile T_DIS_STATUS_BITS *) &nErrF6)->fBit13
#define fErrF6_14 ((volatile T_DIS_STATUS_BITS *) &nErrF6)->fBit14
#define fErrF6_15 ((volatile T_DIS_STATUS_BITS *) &nErrF6)->fBit15

/* Warning flags: */
#define fWarF1_0  ((volatile T_DIS_STATUS_BITS *) &nWarF1)->fBit0
#define fWarF1_1  ((volatile T_DIS_STATUS_BITS *) &nWarF1)->fBit1
#define fWarF1_2  ((volatile T_DIS_STATUS_BITS *) &nWarF1)->fBit2
#define fWarF1_3  ((volatile T_DIS_STATUS_BITS *) &nWarF1)->fBit3
#define fWarF1_4  ((volatile T_DIS_STATUS_BITS *) &nWarF1)->fBit4
#define fWarF1_5  ((volatile T_DIS_STATUS_BITS *) &nWarF1)->fBit5
#define fWarF1_6  ((volatile T_DIS_STATUS_BITS *) &nWarF1)->fBit6
#define fWarF1_7  ((volatile T_DIS_STATUS_BITS *) &nWarF1)->fBit7
#define fWarF1_8  ((volatile T_DIS_STATUS_BITS *) &nWarF1)->fBit8
#define fWarF1_9  ((volatile T_DIS_STATUS_BITS *) &nWarF1)->fBit9
#define fWarF1_10 ((volatile T_DIS_STATUS_BITS *) &nWarF1)->fBit10
#define fWarF1_11 ((volatile T_DIS_STATUS_BITS *) &nWarF1)->fBit11
#define fWarF1_12 ((volatile T_DIS_STATUS_BITS *) &nWarF1)->fBit12
#define fWarF1_13 ((volatile T_DIS_STATUS_BITS *) &nWarF1)->fBit13
#define fWarF1_14 ((volatile T_DIS_STATUS_BITS *) &nWarF1)->fBit14
#define fWarF1_15 ((volatile T_DIS_STATUS_BITS *) &nWarF1)->fBit15

#define fWarF2_0  ((volatile T_DIS_STATUS_BITS *) &nWarF2)->fBit0
#define fWarF2_1  ((volatile T_DIS_STATUS_BITS *) &nWarF2)->fBit1
#define fWarF2_2  ((volatile T_DIS_STATUS_BITS *) &nWarF2)->fBit2
#define fWarF2_3  ((volatile T_DIS_STATUS_BITS *) &nWarF2)->fBit3
#define fWarF2_4  ((volatile T_DIS_STATUS_BITS *) &nWarF2)->fBit4
#define fWarF2_5  ((volatile T_DIS_STATUS_BITS *) &nWarF2)->fBit5
#define fWarF2_6  ((volatile T_DIS_STATUS_BITS *) &nWarF2)->fBit6
#define fWarF2_7  ((volatile T_DIS_STATUS_BITS *) &nWarF2)->fBit7
#define fWarF2_8  ((volatile T_DIS_STATUS_BITS *) &nWarF2)->fBit8
#define fWarF2_9  ((volatile T_DIS_STATUS_BITS *) &nWarF2)->fBit9
#define fWarF2_10 ((volatile T_DIS_STATUS_BITS *) &nWarF2)->fBit10
#define fWarF2_11 ((volatile T_DIS_STATUS_BITS *) &nWarF2)->fBit11
#define fWarF2_12 ((volatile T_DIS_STATUS_BITS *) &nWarF2)->fBit12
#define fWarF2_13 ((volatile T_DIS_STATUS_BITS *) &nWarF2)->fBit13
#define fWarF2_14 ((volatile T_DIS_STATUS_BITS *) &nWarF2)->fBit14
#define fWarF2_15 ((volatile T_DIS_STATUS_BITS *) &nWarF2)->fBit15

#define fWarF3_0  ((volatile T_DIS_STATUS_BITS *) &nWarF3)->fBit0
#define fWarF3_1  ((volatile T_DIS_STATUS_BITS *) &nWarF3)->fBit1
#define fWarF3_2  ((volatile T_DIS_STATUS_BITS *) &nWarF3)->fBit2
#define fWarF3_3  ((volatile T_DIS_STATUS_BITS *) &nWarF3)->fBit3
#define fWarF3_4  ((volatile T_DIS_STATUS_BITS *) &nWarF3)->fBit4
#define fWarF3_5  ((volatile T_DIS_STATUS_BITS *) &nWarF3)->fBit5
#define fWarF3_6  ((volatile T_DIS_STATUS_BITS *) &nWarF3)->fBit6
#define fWarF3_7  ((volatile T_DIS_STATUS_BITS *) &nWarF3)->fBit7
#define fWarF3_8  ((volatile T_DIS_STATUS_BITS *) &nWarF3)->fBit8
#define fWarF3_9  ((volatile T_DIS_STATUS_BITS *) &nWarF3)->fBit9
#define fWarF3_10 ((volatile T_DIS_STATUS_BITS *) &nWarF3)->fBit10
#define fWarF3_11 ((volatile T_DIS_STATUS_BITS *) &nWarF3)->fBit11
#define fWarF3_12 ((volatile T_DIS_STATUS_BITS *) &nWarF3)->fBit12
#define fWarF3_13 ((volatile T_DIS_STATUS_BITS *) &nWarF3)->fBit13
#define fWarF3_14 ((volatile T_DIS_STATUS_BITS *) &nWarF3)->fBit14
#define fWarF3_15 ((volatile T_DIS_STATUS_BITS *) &nWarF3)->fBit15

#define fWarF4_0  ((volatile T_DIS_STATUS_BITS *) &nWarF4)->fBit0
#define fWarF4_1  ((volatile T_DIS_STATUS_BITS *) &nWarF4)->fBit1
#define fWarF4_2  ((volatile T_DIS_STATUS_BITS *) &nWarF4)->fBit2
#define fWarF4_3  ((volatile T_DIS_STATUS_BITS *) &nWarF4)->fBit3
#define fWarF4_4  ((volatile T_DIS_STATUS_BITS *) &nWarF4)->fBit4
#define fWarF4_5  ((volatile T_DIS_STATUS_BITS *) &nWarF4)->fBit5
#define fWarF4_6  ((volatile T_DIS_STATUS_BITS *) &nWarF4)->fBit6
#define fWarF4_7  ((volatile T_DIS_STATUS_BITS *) &nWarF4)->fBit7
#define fWarF4_8  ((volatile T_DIS_STATUS_BITS *) &nWarF4)->fBit8
#define fWarF4_9  ((volatile T_DIS_STATUS_BITS *) &nWarF4)->fBit9
#define fWarF4_10 ((volatile T_DIS_STATUS_BITS *) &nWarF4)->fBit10
#define fWarF4_11 ((volatile T_DIS_STATUS_BITS *) &nWarF4)->fBit11
#define fWarF4_12 ((volatile T_DIS_STATUS_BITS *) &nWarF4)->fBit12
#define fWarF4_13 ((volatile T_DIS_STATUS_BITS *) &nWarF4)->fBit13
#define fWarF4_14 ((volatile T_DIS_STATUS_BITS *) &nWarF4)->fBit14
#define fWarF4_15 ((volatile T_DIS_STATUS_BITS *) &nWarF4)->fBit15

#define fWarF5_0  ((volatile T_DIS_STATUS_BITS *) &nWarF5)->fBit0
#define fWarF5_1  ((volatile T_DIS_STATUS_BITS *) &nWarF5)->fBit1
#define fWarF5_2  ((volatile T_DIS_STATUS_BITS *) &nWarF5)->fBit2
#define fWarF5_3  ((volatile T_DIS_STATUS_BITS *) &nWarF5)->fBit3
#define fWarF5_4  ((volatile T_DIS_STATUS_BITS *) &nWarF5)->fBit4
#define fWarF5_5  ((volatile T_DIS_STATUS_BITS *) &nWarF5)->fBit5
#define fWarF5_6  ((volatile T_DIS_STATUS_BITS *) &nWarF5)->fBit6
#define fWarF5_7  ((volatile T_DIS_STATUS_BITS *) &nWarF5)->fBit7
#define fWarF5_8  ((volatile T_DIS_STATUS_BITS *) &nWarF5)->fBit8
#define fWarF5_9  ((volatile T_DIS_STATUS_BITS *) &nWarF5)->fBit9
#define fWarF5_10 ((volatile T_DIS_STATUS_BITS *) &nWarF5)->fBit10
#define fWarF5_11 ((volatile T_DIS_STATUS_BITS *) &nWarF5)->fBit11
#define fWarF5_12 ((volatile T_DIS_STATUS_BITS *) &nWarF5)->fBit12
#define fWarF5_13 ((volatile T_DIS_STATUS_BITS *) &nWarF5)->fBit13
#define fWarF5_14 ((volatile T_DIS_STATUS_BITS *) &nWarF5)->fBit14
#define fWarF5_15 ((volatile T_DIS_STATUS_BITS *) &nWarF5)->fBit15

#define fWarF6_0  ((volatile T_DIS_STATUS_BITS *) &nWarF6)->fBit0
#define fWarF6_1  ((volatile T_DIS_STATUS_BITS *) &nWarF6)->fBit1
#define fWarF6_2  ((volatile T_DIS_STATUS_BITS *) &nWarF6)->fBit2
#define fWarF6_3  ((volatile T_DIS_STATUS_BITS *) &nWarF6)->fBit3
#define fWarF6_4  ((volatile T_DIS_STATUS_BITS *) &nWarF6)->fBit4
#define fWarF6_5  ((volatile T_DIS_STATUS_BITS *) &nWarF6)->fBit5
#define fWarF6_6  ((volatile T_DIS_STATUS_BITS *) &nWarF6)->fBit6
#define fWarF6_7  ((volatile T_DIS_STATUS_BITS *) &nWarF6)->fBit7
#define fWarF6_8  ((volatile T_DIS_STATUS_BITS *) &nWarF6)->fBit8
#define fWarF6_9  ((volatile T_DIS_STATUS_BITS *) &nWarF6)->fBit9
#define fWarF6_10 ((volatile T_DIS_STATUS_BITS *) &nWarF6)->fBit10
#define fWarF6_11 ((volatile T_DIS_STATUS_BITS *) &nWarF6)->fBit11
#define fWarF6_12 ((volatile T_DIS_STATUS_BITS *) &nWarF6)->fBit12
#define fWarF6_13 ((volatile T_DIS_STATUS_BITS *) &nWarF6)->fBit13
#define fWarF6_14 ((volatile T_DIS_STATUS_BITS *) &nWarF6)->fBit14
#define fWarF6_15 ((volatile T_DIS_STATUS_BITS *) &nWarF6)->fBit15

/* Info flags: */
#define fInfF1_0  ((volatile T_DIS_STATUS_BITS *) &nInfF1)->fBit0
#define fInfF1_1  ((volatile T_DIS_STATUS_BITS *) &nInfF1)->fBit1
#define fInfF1_2  ((volatile T_DIS_STATUS_BITS *) &nInfF1)->fBit2
#define fInfF1_3  ((volatile T_DIS_STATUS_BITS *) &nInfF1)->fBit3
#define fInfF1_4  ((volatile T_DIS_STATUS_BITS *) &nInfF1)->fBit4
#define fInfF1_5  ((volatile T_DIS_STATUS_BITS *) &nInfF1)->fBit5
#define fInfF1_6  ((volatile T_DIS_STATUS_BITS *) &nInfF1)->fBit6
#define fInfF1_7  ((volatile T_DIS_STATUS_BITS *) &nInfF1)->fBit7
#define fInfF1_8  ((volatile T_DIS_STATUS_BITS *) &nInfF1)->fBit8
#define fInfF1_9  ((volatile T_DIS_STATUS_BITS *) &nInfF1)->fBit9
#define fInfF1_10 ((volatile T_DIS_STATUS_BITS *) &nInfF1)->fBit10
#define fInfF1_11 ((volatile T_DIS_STATUS_BITS *) &nInfF1)->fBit11
#define fInfF1_12 ((volatile T_DIS_STATUS_BITS *) &nInfF1)->fBit12
#define fInfF1_13 ((volatile T_DIS_STATUS_BITS *) &nInfF1)->fBit13
#define fInfF1_14 ((volatile T_DIS_STATUS_BITS *) &nInfF1)->fBit14
#define fInfF1_15 ((volatile T_DIS_STATUS_BITS *) &nInfF1)->fBit15

#define fInfF2_0  ((volatile T_DIS_STATUS_BITS *) &nInfF2)->fBit0
#define fInfF2_1  ((volatile T_DIS_STATUS_BITS *) &nInfF2)->fBit1
#define fInfF2_2  ((volatile T_DIS_STATUS_BITS *) &nInfF2)->fBit2
#define fInfF2_3  ((volatile T_DIS_STATUS_BITS *) &nInfF2)->fBit3
#define fInfF2_4  ((volatile T_DIS_STATUS_BITS *) &nInfF2)->fBit4
#define fInfF2_5  ((volatile T_DIS_STATUS_BITS *) &nInfF2)->fBit5
#define fInfF2_6  ((volatile T_DIS_STATUS_BITS *) &nInfF2)->fBit6
#define fInfF2_7  ((volatile T_DIS_STATUS_BITS *) &nInfF2)->fBit7
#define fInfF2_8  ((volatile T_DIS_STATUS_BITS *) &nInfF2)->fBit8
#define fInfF2_9  ((volatile T_DIS_STATUS_BITS *) &nInfF2)->fBit9
#define fInfF2_10 ((volatile T_DIS_STATUS_BITS *) &nInfF2)->fBit10
#define fInfF2_11 ((volatile T_DIS_STATUS_BITS *) &nInfF2)->fBit11
#define fInfF2_12 ((volatile T_DIS_STATUS_BITS *) &nInfF2)->fBit12
#define fInfF2_13 ((volatile T_DIS_STATUS_BITS *) &nInfF2)->fBit13
#define fInfF2_14 ((volatile T_DIS_STATUS_BITS *) &nInfF2)->fBit14
#define fInfF2_15 ((volatile T_DIS_STATUS_BITS *) &nInfF2)->fBit15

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

#endif

