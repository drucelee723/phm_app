/**
 * @file
 * @brief               Pseudo-random number generator - implemented using
 *                      16-bit linear feedback shift register (LFSR). Produces
 *                      2^16 - 1 states before repeating.
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         prng.c
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              jan.narovec@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 C0 System headers inclusions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C1 User headers inclusions
//---------------------------------------------------------------------------
#include "../glib_global.h"
#include "prng.h"

//---------------------------------------------------------------------------
// EC1 C2 Private symbolic constants definitions
//---------------------------------------------------------------------------

static const U16 huge POLYNOMIAL = 0xB400u;          /**< Polynomial x^16 + x^14 + x^13 + x^11 + 1 */

//---------------------------------------------------------------------------
// EC1 C3 Private parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C4 Private types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C5A Global variables definitions
//---------------------------------------------------------------------------

const U32 huge N_GLIB_PRNG_VERSION = Q_GLIB_GLOBAL_VERSION;

//---------------------------------------------------------------------------
// EC1 C5B Private variables definitions
//---------------------------------------------------------------------------

static U16 seed16;                              /**< 16-bit seed */

//---------------------------------------------------------------------------
// EC1 C6 Private inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C7 Private functions prototypes
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C8A Global functions definitions
//---------------------------------------------------------------------------

/**
 * @brief Initializes the seed of PRNG.
 * @param[in] seed Seed - any 16-bit number (including zero)
 */
void rand16Init(U16 seed)
{
  if (seed == 0u)
  {
    seed16 = 1u;
  }
  else
  {
    seed16 = seed;
  }
}

/**
 * @brief Returns 16-bit pseudo-random number.
 * @return Pseudo random number in a range from 1 to U16_MAX.
 */
U16 rand16(void)
{
  seed16 = (seed16 >> 1u) ^ ((U16)(-(I16)((U16)(seed16 & 1u))) & POLYNOMIAL);

  return (seed16);
}

//---------------------------------------------------------------------------
// EC1 C8B Private functions definitions
//---------------------------------------------------------------------------

