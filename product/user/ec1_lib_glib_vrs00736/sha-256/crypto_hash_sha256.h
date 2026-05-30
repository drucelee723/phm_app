#ifndef crypto_hash_sha256_H
#define crypto_hash_sha256_H
#include "ec1_lib_types_vrs00715.h"

#define crypto_hash_sha256_BYTES 32
extern void crypto_hash_sha256(U8 *out, const U8 *in, U32 inlen);

#endif // crypto_hash_sha256_H
