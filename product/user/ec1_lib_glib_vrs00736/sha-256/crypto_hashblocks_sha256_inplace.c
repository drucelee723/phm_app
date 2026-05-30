#include "crypto_hashblocks_sha256.h"

#if (BYTE_ORDER == BIG_ENDIAN)
static U32 load_bigendian(const U8 *x)
{
  return *(U32 *)x;
}

static void store_bigendian(U8 *x, U32 u)
{
  *(U32 *)x = u;
}
#else
static U32 load_bigendian(const U8 *x)
{
  return
    (U32) (x[3]) \
    | (((U32) (x[2])) <<  8u) \
    | (((U32) (x[1])) << 16u) \
    | (((U32) (x[0])) << 24u)
    ;
}

static void store_bigendian(U8 *x, U32 u)
{
  x[3] = (U8) u;
  u >>= 8u;
  x[2] = (U8) u;
  u >>= 8u;
  x[1] = (U8) u;
  u >>= 8u;
  x[0] = (U8) u;
}
#endif

#define SHR(x,c) ((x) >> (c))
#define ROTR(x,c) (((x) >> (c)) | ((x) << (32 - (c))))

#define Ch(x,y,z) ((x & y) ^ (~x & z))
#define Maj(x,y,z) ((x & y) ^ (x & z) ^ (y & z))
#define Sigma0(x) (ROTR(x, 2) ^ ROTR(x,13) ^ ROTR(x,22))
#define Sigma1(x) (ROTR(x, 6) ^ ROTR(x,11) ^ ROTR(x,25))
#define sigma0(x) (ROTR(x, 7) ^ ROTR(x,18) ^ SHR(x, 3))
#define sigma1(x) (ROTR(x,17) ^ ROTR(x,19) ^ SHR(x,10))

#define M(w0,w14,w9,w1) w0 += sigma1(w14) + w9 + sigma0(w1);

#define EXPAND \
  M(w0 ,w14,w9 ,w1 ) \
  M(w1 ,w15,w10,w2 ) \
  M(w2 ,w0 ,w11,w3 ) \
  M(w3 ,w1 ,w12,w4 ) \
  M(w4 ,w2 ,w13,w5 ) \
  M(w5 ,w3 ,w14,w6 ) \
  M(w6 ,w4 ,w15,w7 ) \
  M(w7 ,w5 ,w0 ,w8 ) \
  M(w8 ,w6 ,w1 ,w9 ) \
  M(w9 ,w7 ,w2 ,w10) \
  M(w10,w8 ,w3 ,w11) \
  M(w11,w9 ,w4 ,w12) \
  M(w12,w10,w5 ,w13) \
  M(w13,w11,w6 ,w14) \
  M(w14,w12,w7 ,w15) \
  M(w15,w13,w8 ,w0 )

#define F(r0,r1,r2,r3,r4,r5,r6,r7,w,k) \
  r7 += Sigma1(r4) + Ch(r4,r5,r6) + k + w; \
  r3 += r7; \
  r7 += Sigma0(r0) + Maj(r0,r1,r2);

#define G(r0,r1,r2,r3,r4,r5,r6,r7,i) \
  F(r0,r1,r2,r3,r4,r5,r6,r7,w0 ,round[i + 0]) \
  F(r7,r0,r1,r2,r3,r4,r5,r6,w1 ,round[i + 1]) \
  F(r6,r7,r0,r1,r2,r3,r4,r5,w2 ,round[i + 2]) \
  F(r5,r6,r7,r0,r1,r2,r3,r4,w3 ,round[i + 3]) \
  F(r4,r5,r6,r7,r0,r1,r2,r3,w4 ,round[i + 4]) \
  F(r3,r4,r5,r6,r7,r0,r1,r2,w5 ,round[i + 5]) \
  F(r2,r3,r4,r5,r6,r7,r0,r1,w6 ,round[i + 6]) \
  F(r1,r2,r3,r4,r5,r6,r7,r0,w7 ,round[i + 7]) \
  F(r0,r1,r2,r3,r4,r5,r6,r7,w8 ,round[i + 8]) \
  F(r7,r0,r1,r2,r3,r4,r5,r6,w9 ,round[i + 9]) \
  F(r6,r7,r0,r1,r2,r3,r4,r5,w10,round[i + 10]) \
  F(r5,r6,r7,r0,r1,r2,r3,r4,w11,round[i + 11]) \
  F(r4,r5,r6,r7,r0,r1,r2,r3,w12,round[i + 12]) \
  F(r3,r4,r5,r6,r7,r0,r1,r2,w13,round[i + 13]) \
  F(r2,r3,r4,r5,r6,r7,r0,r1,w14,round[i + 14]) \
  F(r1,r2,r3,r4,r5,r6,r7,r0,w15,round[i + 15])

static const U32 round[64] =
{
  0x428a2f98u
  , 0x71374491u
  , 0xb5c0fbcfu
  , 0xe9b5dba5u
  , 0x3956c25bu
  , 0x59f111f1u
  , 0x923f82a4u
  , 0xab1c5ed5u
  , 0xd807aa98u
  , 0x12835b01u
  , 0x243185beu
  , 0x550c7dc3u
  , 0x72be5d74u
  , 0x80deb1feu
  , 0x9bdc06a7u
  , 0xc19bf174u
  , 0xe49b69c1u
  , 0xefbe4786u
  , 0x0fc19dc6u
  , 0x240ca1ccu
  , 0x2de92c6fu
  , 0x4a7484aau
  , 0x5cb0a9dcu
  , 0x76f988dau
  , 0x983e5152u
  , 0xa831c66du
  , 0xb00327c8u
  , 0xbf597fc7u
  , 0xc6e00bf3u
  , 0xd5a79147u
  , 0x06ca6351u
  , 0x14292967u
  , 0x27b70a85u
  , 0x2e1b2138u
  , 0x4d2c6dfcu
  , 0x53380d13u
  , 0x650a7354u
  , 0x766a0abbu
  , 0x81c2c92eu
  , 0x92722c85u
  , 0xa2bfe8a1u
  , 0xa81a664bu
  , 0xc24b8b70u
  , 0xc76c51a3u
  , 0xd192e819u
  , 0xd6990624u
  , 0xf40e3585u
  , 0x106aa070u
  , 0x19a4c116u
  , 0x1e376c08u
  , 0x2748774cu
  , 0x34b0bcb5u
  , 0x391c0cb3u
  , 0x4ed8aa4au
  , 0x5b9cca4fu
  , 0x682e6ff3u
  , 0x748f82eeu
  , 0x78a5636fu
  , 0x84c87814u
  , 0x8cc70208u
  , 0x90befffau
  , 0xa4506cebu
  , 0xbef9a3f7u
  , 0xc67178f2u
} ;

void crypto_hashblocks_sha256(U8 *statebytes, const U8 *in, U32 inlen)
{
  U32 state[8];
  U32 r0;
  U32 r1;
  U32 r2;
  U32 r3;
  U32 r4;
  U32 r5;
  U32 r6;
  U32 r7;

  r0 = load_bigendian(statebytes +  0);
  state[0] = r0;
  r1 = load_bigendian(statebytes +  4);
  state[1] = r1;
  r2 = load_bigendian(statebytes +  8);
  state[2] = r2;
  r3 = load_bigendian(statebytes + 12);
  state[3] = r3;
  r4 = load_bigendian(statebytes + 16);
  state[4] = r4;
  r5 = load_bigendian(statebytes + 20);
  state[5] = r5;
  r6 = load_bigendian(statebytes + 24);
  state[6] = r6;
  r7 = load_bigendian(statebytes + 28);
  state[7] = r7;

  while (inlen >= 64)
  {
    U32 w0  = load_bigendian(in +  0);
    U32 w1  = load_bigendian(in +  4);
    U32 w2  = load_bigendian(in +  8);
    U32 w3  = load_bigendian(in + 12);
    U32 w4  = load_bigendian(in + 16);
    U32 w5  = load_bigendian(in + 20);
    U32 w6  = load_bigendian(in + 24);
    U32 w7  = load_bigendian(in + 28);
    U32 w8  = load_bigendian(in + 32);
    U32 w9  = load_bigendian(in + 36);
    U32 w10 = load_bigendian(in + 40);
    U32 w11 = load_bigendian(in + 44);
    U32 w12 = load_bigendian(in + 48);
    U32 w13 = load_bigendian(in + 52);
    U32 w14 = load_bigendian(in + 56);
    U32 w15 = load_bigendian(in + 60);

    G(r0, r1, r2, r3, r4, r5, r6, r7, 0)

    EXPAND

    G(r0, r1, r2, r3, r4, r5, r6, r7, 16)

    EXPAND

    G(r0, r1, r2, r3, r4, r5, r6, r7, 32)

    EXPAND

    G(r0, r1, r2, r3, r4, r5, r6, r7, 48)

    r0 += state[0];
    r1 += state[1];
    r2 += state[2];
    r3 += state[3];
    r4 += state[4];
    r5 += state[5];
    r6 += state[6];
    r7 += state[7];

    state[0] = r0;
    state[1] = r1;
    state[2] = r2;
    state[3] = r3;
    state[4] = r4;
    state[5] = r5;
    state[6] = r6;
    state[7] = r7;

    in += 64;
    inlen -= 64;
  }

  store_bigendian(statebytes +  0, state[0]);
  store_bigendian(statebytes +  4, state[1]);
  store_bigendian(statebytes +  8, state[2]);
  store_bigendian(statebytes + 12, state[3]);
  store_bigendian(statebytes + 16, state[4]);
  store_bigendian(statebytes + 20, state[5]);
  store_bigendian(statebytes + 24, state[6]);
  store_bigendian(statebytes + 28, state[7]);
}
