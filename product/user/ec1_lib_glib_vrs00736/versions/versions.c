/**
 * @file
 * @brief               Functions related to SW version information
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         versions.c
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              jan.narovec@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 C0 System headers inclusions
//---------------------------------------------------------------------------

#ifndef VCAST_GCC
#include <ctype.h>
#include <stdio.h>
#endif

//---------------------------------------------------------------------------
// EC1 C1 User headers inclusions
//---------------------------------------------------------------------------
#if defined(CPUTYPE_ARM_R) // ARM Cortex-R4, R5, R7
#include "../../ec2_lib_fw_carmen_iface_vrs01017/carmen.h"
#endif
#include "../glib_global.h"
#include "versions.h"

//---------------------------------------------------------------------------
// EC1 C2 Private symbolic constants definitions
//---------------------------------------------------------------------------

#define VERSION_OFFSET_BITS     (27u)   /**< Offset of version number in version bit-array */
#define SUBVERSION_OFFSET_BITS  (20u)   /**< Offset of sub-version number in version bit-array */
#define BUILD_OFFSET_BITS       (10u)   /**< Offset of build number in version bit-array */
#define LOCVERSION_OFFSET_BITS  (0u)    /**< Offset of local version number in version bit-array */

#define VERSION_MASK            (0xF8000000u)   /**< Mask of version number in version bit-array */
#define SUBVERSION_MASK         (0x07F00000u)   /**< Mask of sub-version number in version bit-array */
#define BUILD_MASK              (0x000FFC00u)   /**< Mask of build number in version bit-array */
#define LOCVERSION_MASK         (0x000003FFu)   /**< Mask of local version number in version bit-array */

#define YEAR_OFFSET_BITS        (9u)    /**< Offset of the year in packed date bit-array */
#define MONTH_OFFSET_BITS       (5u)    /**< Offset of the month in packed date bit-array */
#define DAY_OFFSET_BITS         (0u)    /**< Offset of the month in packed date bit-array */

#define YEAR_MASK               (0xFE00u)       /**< Mask of the year in date bit-array */
#define MONTH_MASK              (0x01E0u)       /**< Mask of the month in date bit-array */
#define DAY_MASK                (0x001Fu)       /**< Mask of the day in date bit-array */

#define MAX_U16_DIGITS          (5u)

#define ALPHABET_LEN            (U16)((U16)('z' - 'a') + 1u)

/**
 * @brief Version string containing '-' at the end will be encoded using this value in the least significant byte
 */
#define VERSION_MINUS_IDENT     (0xFEu)
/**
 * @brief Version string containing '+' at the end will be encoded using this value in the least significant byte
 */
#define VERSION_PLUS_IDENT      (0xFFu)

#if defined(CPUTYPE_ARM_R) // ARM Cortex-R4, R5, R7
#define INT_RETYPE I32
#else
#define INT_RETYPE I16
#endif

//---------------------------------------------------------------------------
// EC1 C3 Private parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C4 Private types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C5A Global variables definitions
//---------------------------------------------------------------------------

const U32 N_GLIB_VERSIONS_VERSION = Q_GLIB_GLOBAL_VERSION;

//---------------------------------------------------------------------------
// EC1 C5B Private variables definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C6 Private inline functions definitions
//---------------------------------------------------------------------------

static inline void sprintf_local(char *str, const char *format, U32 number)
{
#if defined(CPUTYPE_ARM_R) // ARM Cortex-R4, R5, R7
  (void) rtos_sprintf(str, format, number);
#else
  (void) sprintf(str, format, number);
#endif
}

//---------------------------------------------------------------------------
// EC1 C7 Private functions prototypes
//---------------------------------------------------------------------------

/**
 * @brief Converts a string containing a decimal number to a corresponding number.
 * @param[in] strNumber Pointer to a string containing a number.
 * @return Number corresponding to the content of the string.
 */
static U16 str2num(const char *strNumber)
{
  U16 limit = MAX_U16_DIGITS;   // 16-bit number has 5 digits at most.
  U16 returnValue = 0;

  while ((isdigit((INT_RETYPE) *strNumber) != 0) && (limit > 0u))
  {
    I16 number = (I16) * strNumber - (I16) '0';

    if ((limit < MAX_U16_DIGITS) || (number != 0))
    {
      returnValue = (U16)((I32)returnValue * 10 + (I16)(*strNumber) - (I16)'0');
      limit--;
    }

    strNumber++;
  }

  return returnValue;
}

//---------------------------------------------------------------------------
// EC1 C8A Global functions definitions
//---------------------------------------------------------------------------

/**
 * @brief This function takes an argument - string in the following format:
 *        "[[:digit:]]\{1,3\}\.[[:digit:]]\{1,3\}\.[[:digit:]]\{1,3\}\.\([[:alpha:]]\{1,2\}\|+\|-\)"
 *        i.e. 1.2.3.aa" and creates a packed version.
 * @param[in] sVersion Pointer to a string in described format.
 * @return Number in following format:
 *         <pre>
 *         +-------+-------+-------+-------+
 *         | 31:24 | 23:16 | 15:8  |  7:0  |
 *         +-------+-------+-------+-------+
 *         | major | minor | revis |  step |
 *         +-------+-------+-------+-------+
 *         </pre>
 */
U32 versionPack2(const char *sVersion)
{
  U16 major;
  U16 minor = 0;
  U16 revision = 0;
  U16 step = 0;
  U32 returnValue;

  major = str2num(sVersion);

  while (isdigit((INT_RETYPE) *sVersion) != 0)
  {
    sVersion++;
  }

  if (*sVersion == '.')
  {
    sVersion++;
    minor = str2num(sVersion);

    while (isdigit((INT_RETYPE) *sVersion) != 0)
    {
      sVersion++;
    }

    if (*sVersion == '.')
    {
      sVersion++;
      revision = str2num(sVersion);

      while (isdigit((INT_RETYPE) *sVersion) != 0)
      {
        sVersion++;
      }

      if (*sVersion == '+')
      {
        if ((isalpha((INT_RETYPE) sVersion[1]) != 0)
            &&
            (isalpha((INT_RETYPE) sVersion[2]) != 0))  /*lint !e960 Check OK*/
        {
          //step = (2u * ((U16) tolower((INT_RETYPE) sVersion[2]) - (U16) 'a')) + 2u + (((((U16) tolower((INT_RETYPE) sVersion[1]) - (U16) 'a') + 1u) * 2u) * (ALPHABET_LEN));
          step = (U16)(2 * (tolower((INT_RETYPE) sVersion[2]) - 'a') + 2);
          step = step + (U16)(((tolower((INT_RETYPE) sVersion[1]) -  'a' + 1) * 2) * (ALPHABET_LEN));

          if (step >= VERSION_MINUS_IDENT)
          {
            step = VERSION_PLUS_IDENT - 2u;
          }
        }
        else if (isalpha((INT_RETYPE) sVersion[1]) != 0)
        {
          step = (U16)(2 * ( tolower((INT_RETYPE) sVersion[1]) - (I16) 'a')) + 2u;
        }
        else
        {
          step = VERSION_PLUS_IDENT;
        }
      }
      else if (*sVersion == '-')
      {
        if ((isalpha((INT_RETYPE) sVersion[1]) != 0) && (isalpha((INT_RETYPE) sVersion[2]) != 0))  /*lint !e960 Check OK*/
        {
          //step = ((2u * ((U16) tolower((INT_RETYPE) sVersion[2]) - (U16) 'a')) + 1u) + (((((U16) tolower((INT_RETYPE) sVersion[1]) - (U16) 'a') + 1u) * 2u) * (ALPHABET_LEN));
          step = (U16)(2 * (tolower((INT_RETYPE) sVersion[2]) - 'a') + 1);
          step = step + (U16)(((tolower((INT_RETYPE) sVersion[1]) - 'a' + 1) * 2) * (ALPHABET_LEN));

          if (step >= VERSION_MINUS_IDENT)
          {
            step = VERSION_MINUS_IDENT - 2u;
          }
        }
        else if (isalpha((INT_RETYPE) sVersion[1]) != 0)
        {
          step = (U16)(2 * (tolower((INT_RETYPE) sVersion[1]) - (I16) 'a')) + 1u;
        }
        else
        {
          step = VERSION_MINUS_IDENT;
        }
      }
      else
      { /* intentionally do nothing */ }

#if 0

      if (*sVersion == '.')
      {
        sVersion++;

        if (isalpha((INT_RETYPE) *sVersion))
        {
          step += tolower((INT_RETYPE) * sVersion) - 'a' + 1;
        }

        sVersion++;

        if (isalpha((INT_RETYPE) *sVersion))
        {
          step = step * ('z' - 'a' + 1) + tolower((INT_RETYPE) * sVersion) - 'a' + 1;
        }

        if (step >= VERSION_MINUS_IDENT)
        {
          step = 0;
        }
      }
      else if (*sVersion == '+')
      {
        step = VERSION_PLUS_IDENT;
      }
      else if (*sVersion == '-')
      {
        step = VERSION_MINUS_IDENT;
      }
      else
      { /* intentionally do nothing */ }

#endif
    }
  }

  returnValue = (U32)((U32) major    << 24u) |
                (U32)((U32) minor    << 16u) |
                (U32)((U32) revision <<  8u) |
                ((U32) step);

  return returnValue;
}

/**
 * @brief The function converts packed version into a string in following format:
 *        "[[:digit:]]\{1,3\}\.[[:digit:]]\{1,3\}\.[[:digit:]]\{1,3\}\.\([[:alpha:]]\{1,2\}\|+\|-\)"
 * @param[in] packedVersion Packed version information
 * @param[in] sVersion      Pointer to a string where the data should be placed. The string
 *                          has to be at least 15 characters long (including the terminating
 *                          null character) - "255.255.255.is" is the longest possible
 *                          string contained in packed version.
 * @param[in] includeSuffix The generated string will contain character suffix (when applicable).
 * @return Pointer to the string.
 */
char *versionUnpack2(U32 packedVersion, char *sVersion, Bool includeSuffix)
{
  U16 major = (U16)(packedVersion >> 24u);
  U16 minor = (U16)((packedVersion >> 16u) & 0xFFu);
  U16 revision = (U16)((packedVersion >> 8u) & 0xFFu);
  U16 step = (U16)(packedVersion & 0xFFu);
  char *sTemp = sVersion;

  sprintf_local(sTemp, "%u", major);

  while (isdigit((INT_RETYPE) *sTemp) != 0)
  {
    sTemp++;
  }

  *sTemp = '.';
  sTemp++;                        // add separator

  sprintf_local(sTemp, "%u", minor);

  while (isdigit((INT_RETYPE) *sTemp) != 0)
  {
    sTemp++;
  }

  *sTemp = '.';
  sTemp++;                        // add separator
  sprintf_local(sTemp, "%u", revision);

  while (isdigit((INT_RETYPE) *sTemp) != 0)
  {
    sTemp++;
  }

  if ((includeSuffix == True) && (step != 0u))
  {
    if (step == VERSION_PLUS_IDENT)
    {
      *sTemp = '+';
      sTemp++;
    }
    else if (step == VERSION_MINUS_IDENT)
    {
      *sTemp = '-';
      sTemp++;
    }
    else
    {
      char Character;

      if ((step & 1u) != 0u)                    // minus
      {
        *sTemp = '-';
        sTemp++;
        Character = (char)((U16)((step - 1u) / 2u / (ALPHABET_LEN)));

        if (Character != '\0')
        {
          *sTemp = (char)(((I16) Character + 'a' - 1));
          sTemp++;
        }

        *sTemp = (char)((((step - 1u) / 2u) % (ALPHABET_LEN)) + 'a');
        sTemp++;
      }
      else                                      // plus
      {
        *sTemp = '+';
        sTemp++;

        Character = (char)((U16)((step - 2u) / 2u / (ALPHABET_LEN)));

        if (Character != '\0')
        {
          *sTemp = (char)((I16) Character + 'a' - 1);
          sTemp++;
        }

        *sTemp = (char)((((step - 2u) / 2u) % (ALPHABET_LEN)) + 'a');
        sTemp++;
      }
    }

#if 0

    if (step == VERSION_PLUS_IDENT)
    {
      *sTemp++ = '+';
    }
    else if (step == VERSION_MINUS_IDENT)
    {
      *sTemp++ = '-';
    }
    else
    {
      *sTemp = '.';
      sTemp++;                    // add separator

      if (step > 'z' - 'a' + 1)
      {
        *sTemp++ = 'a' + step / ('z' - 'a' + 1) - 1;
        step = step % ('z' - 'a' + 1);
      }

      *sTemp++ = 'a' + step - 1;
    }

#endif
  }

  *sTemp = '\0';                                // finish the string

  return sVersion;
}

/**
 * @brief This function takes an argument - string in following format:
 *        "[[:digit:]]\{1,2\}\.[[:digit:]]\{1,3\}\.[[:digit:]]\{1,3\}\.[[:digit:]]\{1,3\}",
 *        i.e. "1.23.456.789", and creates a packed version.
 * @param[in] sVersion Pointer to a string in described format.
 * @return Number in following format:
 *         <pre>
 *         +-------+-------+-------+-------+
 *         | 31:27 | 26:20 | 19:10 |  9:0  |
 *         +-------+-------+-------+-------+
 *         | versi | subve | build | locve |
 *         +-------+-------+-------+-------+
 *         </pre>
 */
U32 versionPack(const char *sVersion)
{
  U16 version;
  U16 subversion = 0;
  U16 build = 0;
  U16 localVersion = 0;
  U32 returnValue;

  version = str2num(sVersion);

  while (isdigit((INT_RETYPE) *sVersion) != 0)
  {
    sVersion++;
  }

  if (*sVersion == '.')
  {
    sVersion++;
    subversion = str2num(sVersion);

    while (isdigit((INT_RETYPE) *sVersion) != 0)
    {
      sVersion++;
    }

    if (*sVersion == '.')
    {
      sVersion++;
      build = str2num(sVersion);

      while (isdigit((INT_RETYPE) *sVersion) != 0)
      {
        sVersion++;
      }

      if (*sVersion == '.')
      {
        sVersion++;
        localVersion = str2num(sVersion);
      }
    }
  }

  returnValue = (U32)((U32) version << VERSION_OFFSET_BITS) |
                (U32)((U32) subversion << SUBVERSION_OFFSET_BITS) |
                (U32)((U32) build << BUILD_OFFSET_BITS) |
                ((U32) localVersion);

  return returnValue;
}

/**
 * @brief The function converts packed version into a string in following format:
 *        "[[:digit:]]\{1,2\}\.[[:digit:]]\{1,3\}\.[[:digit:]]\{1,3\}\.[[:digit:]]\{1,3\}".
 * @param[in] packedVersion Packed version information
 * @param[in] sVersion      Pointer to a string where should be placed the data. The string
 *                          has to be at least 14 characters long (including the terminating
 *                          null character) - "31.127.1023.1023" is the longest possible
 *                          string contained in packed version, but this function limits the
 *                          output to "31.99.999.999".
 * @param[in] size          Size of final string (e.g. size = 4 -> "1.02.003.004",
 *                          size = 3 -> "1.02.003", size = 2 -> "1.02")
 * @return Pointer to the string.
 */
char *versionUnpack(U32 packedVersion, char *sVersion, U16 size)
{
  U16 version = (U16)(packedVersion >> VERSION_OFFSET_BITS);
  U16 subversion = (U16)((packedVersion & SUBVERSION_MASK) >> SUBVERSION_OFFSET_BITS);
  U16 build = (U16)((packedVersion & BUILD_MASK) >> BUILD_OFFSET_BITS);
  U16 localVersion = (U16)(packedVersion & LOCVERSION_MASK);
  char *sTemp = sVersion;

  // limiting the ranges:
  if (subversion > 99u)                         // subversion
  {
    subversion = 99u;
  }

  if (build > 999u)                             // build
  {
    build = 999u;
  }

  if (localVersion > 999u)                      // local version
  {
    localVersion = 999u;
  }

  sprintf_local(sTemp, "%u", version);

  while (isdigit((INT_RETYPE) *sTemp) != 0)
  {
    sTemp++;
  }

  *sTemp = '.';
  sTemp++;

  sprintf_local(sTemp, "%02u", subversion);

  while (isdigit((INT_RETYPE) *sTemp) != 0)
  {
    sTemp++;
  }

  if (size > 2u)
  {
    *sTemp = '.';
    sTemp++;                      // add separator
    sprintf_local(sTemp, "%03u", build);

    while (isdigit((INT_RETYPE) *sTemp) != 0)
    {
      sTemp++;
    }

    if (size > 3u)
    {
      *sTemp = '.';
      sTemp++;                    // add separator
      sprintf_local(sTemp, "%03u", localVersion);

      while (isdigit((INT_RETYPE) *sTemp) != 0)
      {
        sTemp++;
      }
    }
  }

  *sTemp = '\0';                                // finish the string

  return sVersion;
}

/**
 * @brief Takes an ASCII string in a format "CA[[:digit:]]\{6\}" and extracts the number it contains.
 * @param[in] sCA String in a format "CA[[:digit:]]\{6\}"
 * @return Number contained in previous string or FFFFh when an error is detected.
 */
U32 versionCAPack(const char *sCA)
{
  U32 returnValue = 0xFFFFu;
  U16 ii;

  if ((sCA[0] == 'C') &&
      (sCA[1] == 'A') &&
      (isdigit((INT_RETYPE) sCA[2]) != 0) &&  /*lint !e960 Check OK*/
      (isdigit((INT_RETYPE) sCA[3]) != 0) &&  /*lint !e960 Check OK*/
      (isdigit((INT_RETYPE) sCA[4]) != 0) &&  /*lint !e960 Check OK*/
      (isdigit((INT_RETYPE) sCA[5]) != 0) &&  /*lint !e960 Check OK*/
      (isdigit((INT_RETYPE) sCA[6]) != 0) &&  /*lint !e960 Check OK*/
      (isdigit((INT_RETYPE) sCA[7]) != 0) &&  /*lint !e960 Check OK*/
      (sCA[8] == '\0'))
  {
    returnValue = 0u;

    for (ii = 2u; ii < 8u; ii++)
    {
      returnValue = ((returnValue * 10u) + (U32)sCA[ii]) - (U32) '0';
    }
  }

  return returnValue;
}

/**
 * @brief Takes a number and creates identification string in a format "CA[[:digit:]]\{6\}".
 *        When the number is greater than 999999, the string "CA999999" is created.
 * @param[in] ident Packed CA number.
 * @param[in] sCA   Pointer to an array of (at least) 9 characters.
 * @return Pointer to newly created string.
 */
char *versionCAUnpack(U32 ident, char *sCA)
{
  U16 ii;

  if (ident > 999999u)
  {
    ident = 999999u;
  }

  sCA[0] = 'C';
  sCA[1] = 'A';

  for (ii = 7u; ii > 1u; ii--)
  {
    sCA[ii] = (char)((U16)((ident % 10u) + '0'));
    ident /= 10u;
  }

  sCA[8] = '\0';

  return sCA;
}

void swVersionUnPack(U32 An, char *As)
{
  U16 nTens;
  U16 nUnits;
  U16 nHundreds;
  U16 nVer;
  U16 nSubVer;
  U16 nBuild;

  nVer = (U16)((An >> 27) & 0xf);
  nSubVer = (U16)((An >> 20) & 0x7f);
  nBuild = (U16)((An >> 10) & 0x3ff);

  //calculate version
  As[0] = (char)(nVer + 48u);
  As[1] = '.';
  //calculate subversion
  nTens = nSubVer / 10;
  nUnits = (U16)(nSubVer - 10 * nTens);
  As[2] = (char)(nTens + 48);
  As[3] = (char)(nUnits + 48);
  As[4] = '.';
  //translation calculation
  nHundreds = nBuild / 100;
  nTens = (U16)((nBuild - 100 * nHundreds) / 10);
  nUnits = (U16)(nBuild - 100 * nHundreds - 10 * nTens);
  As[5] = (char)(nHundreds + 48);
  As[6] = (char)(nTens + 48);
  As[7] = (char)(nUnits + 48);
  As[8] = '\0';

}

/**
 * @brief Converts a string in the following format "1.03.2010" (March the 1st, 2010) and
 *        converts it into a 16-bit number.
 * @param[in] sDate Pointer to a string containing a date.
 * @return Number in the following format:
 *         <pre>
 *         +-------------+-------------+-------------+
 *         |    15:9     |     8:5     |     4:0     |
 *         +-------------+-------------+-------------+
 *         | year - 1980 |  month - 1  |   day - 1   |
 *         +-------------+-------------+-------------+
 *         </pre>
 */
U16 datePack(const char *sDate)
{
  U16 day;
  U16 month;
  U16 year;
  U16 pckDate = 0u;

  day = str2num(sDate);

  while (isdigit((INT_RETYPE) *sDate) != 0)
  {
    sDate++;
  }

  if (*sDate == '.')
  {
    sDate++;
    month = str2num(sDate);

    while (isdigit((INT_RETYPE) *sDate) != 0)
    {
      sDate++;
    }

    if (*sDate == '.')
    {
      sDate++;
      year = str2num(sDate);

      pckDate = (U16)(((U32)(year - 1980) << YEAR_OFFSET_BITS) + ((U32)(month - 1) << MONTH_OFFSET_BITS) + day - 1u);
    }
  }

  return pckDate;
}

/**
 * @brief Converts packed date to a string in format "[[:digit:]]\{4\}.[[:digit:]]\{2\}.[[:digit:]]{4}".
 * @param[in]  pckDate Packed date.
 * @param[out] sDate   Pointer to an array of (at least) 11 characters.
 * @return Pointer to sDate.
 */
char *dateUnpack(U16 pckDate, char *sDate)
{
  char *sTemp = sDate;
  U16 year = 1980u + ((pckDate & YEAR_MASK) >> YEAR_OFFSET_BITS);
  U16 month = 1u + ((pckDate & MONTH_MASK) >> MONTH_OFFSET_BITS);
  U16 day = 1u + (pckDate & DAY_MASK);

  sprintf_local(sTemp, "%02u", day);

  while (isdigit((INT_RETYPE) *sTemp) != 0)
  {
    sTemp++;
  }

  *sTemp = '.';
  sTemp++;

  sprintf_local(sTemp, "%02u", month);

  while (isdigit((INT_RETYPE) *sTemp) != 0)
  {
    sTemp++;
  }

  *sTemp = '.';
  sTemp++;

  sprintf_local(sTemp, "%04u", year);

  while (isdigit((INT_RETYPE) *sTemp) != 0)
  {
    sTemp++;
  }

  *sTemp = '\0';

  return sDate;
}

//---------------------------------------------------------------------------
// EC1 C8B Private functions definitions
//---------------------------------------------------------------------------

