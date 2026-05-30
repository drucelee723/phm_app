
/*
gcc -Wall -DCPUTYPE_PC32=1 sha_256_test.c crypto_hash_stream_sha256.c crypto_hash_sha256.c crypto_hashblocks_sha256_ref.c -o test
gcc -Wall -DCPUTYPE_PC32=1 sha_256_test.c crypto_hash_stream_sha256.c crypto_hash_sha256.c crypto_hashblocks_sha256_inplace.c -o test
*/

#include <stdio.h>
#include <string.h>
#include "crypto_hash_sha256.h"
#include "crypto_hash_stream_sha256.h"

struct testVector
{
  char * input;
  U8 output[32];
};

#define TESTS 4
struct testVector vectors[TESTS] =
{
  {
    "abc", //  length 24 bits.
    {
      0xba, 0x78, 0x16, 0xbf, 0x8f, 0x01, 0xcf, 0xea,
      0x41, 0x41, 0x40, 0xde, 0x5d, 0xae, 0x22, 0x23,
      0xb0, 0x03, 0x61, 0xa3, 0x96, 0x17, 0x7a, 0x9c,
      0xb4, 0x10, 0xff, 0x61, 0xf2, 0x00, 0x15, 0xad
    }
  },
  {
    "", // length 0
    {
      0xe3, 0xb0, 0xc4, 0x42, 0x98, 0xfc, 0x1c, 0x14,
      0x9a, 0xfb, 0xf4, 0xc8, 0x99, 0x6f, 0xb9, 0x24,
      0x27, 0xae, 0x41, 0xe4, 0x64, 0x9b, 0x93, 0x4c,
      0xa4, 0x95, 0x99, 0x1b, 0x78, 0x52, 0xb8, 0x55
    }
  },
  {
    "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq", // length 448 bits.
    {
      0x24, 0x8d, 0x6a, 0x61, 0xd2, 0x06, 0x38, 0xb8,
      0xe5, 0xc0, 0x26, 0x93, 0x0c, 0x3e, 0x60, 0x39,
      0xa3, 0x3c, 0xe4, 0x59, 0x64, 0xff, 0x21, 0x67,
      0xf6, 0xec, 0xed, 0xd4, 0x19, 0xdb, 0x06, 0xc1
    }
  },
  {
    "abcdefghbcdefghicdefghijdefghijkefghijklfghijklmghijklmnhijklmnoijklmnopjklmnopqklmnopqrlmnopqrsmnopqrstnopqrstu", // length 896 bits.
    {
      0xcf, 0x5b, 0x16, 0xa7, 0x78, 0xaf, 0x83, 0x80,
      0x03, 0x6c, 0xe5, 0x9e, 0x7b, 0x04, 0x92, 0x37,
      0x0b, 0x24, 0x9b, 0x11, 0xe8, 0xf0, 0x7a, 0x51,
      0xaf, 0xac, 0x45, 0x03, 0x7a, 0xfe, 0xe9, 0xd1
    }
  }
};

void dumpHash (U8 *hash)
{
  U32 i;

  for (i = 0; i < 32; i++)
  {
    printf("%02x ", *(hash + i));
  }

  printf("\n");
}

int main( int argc, const char* argv[] )
{
  U32 i;
  U32 retVal = 0;


  for (i = 0; i < TESTS; i++)
  {
    U32 len;
    U32 len2;
    U8 hash1[32];
    U8 *hash2;
    U8 *ptr;
    SHA256_CONTEXT shaTest;

    ptr = (U8*)(vectors[i].input);
    len = strlen(vectors[i].input);
    len2 = len;

    crypto_hash_sha256(hash1, ptr, len);

    crypto_hash_sha256_init(&shaTest);

    while (len > 0)
    {
      crypto_hash_sha256_update(&shaTest, ptr, 1);
      len --;
      ptr ++;
    }

    hash2 = crypto_hash_sha256_finalize(&shaTest);

    if ((memcmp(hash1, vectors[i].output, 32) == 0) && (memcmp(hash2, vectors[i].output, 32) == 0))
    {
      printf("Test %d; len = %d; result OK\n", i, len2);
    }
    else
    {
      printf("\nTest %d; len = %d; result ERROR!\n", i, len2);
      printf("reference SHA ");
      dumpHash(vectors[i].output);
      printf("block SHA     ");
      dumpHash(hash1);
      printf("stream SHA    ");
      dumpHash(hash2);
      retVal = 1;
    }
  }

  return retVal;
}

