#ifndef crypto_hashblocks_sha256_H
#define crypto_hashblocks_sha256_H
#include "ec1_lib_types_vrs00715.h"

#define CRYPTO_HASHBLOCKS_SHA256_STATEBYTES 32
#define CRYPTO_HASHBLOCKS_SHA256_BLOCKBYTES 64
extern void crypto_hashblocks_sha256(U8 *statebytes, const U8 *in, U32 inlen);

#endif // crypto_hashblocks_sha256_H
