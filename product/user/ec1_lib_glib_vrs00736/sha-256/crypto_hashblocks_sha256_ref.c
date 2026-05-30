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

#define M(w0,w14,w9,w1) w0 = sigma1(w14) + w9 + sigma0(w1) + w0;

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

#define F(w,k) \
  T1 = h + Sigma1(e) + Ch(e,f,g) + k + w; \
  T2 = Sigma0(a) + Maj(a,b,c); \
  h = g; \
  g = f; \
  f = e; \
  e = d + T1; \
  d = c; \
  c = b; \
  b = a; \
  a = T1 + T2;

void crypto_hashblocks_sha256(U8 *statebytes, const U8 *in, U32 inlen)
{
  U32 state[8];
  U32 a;
  U32 b;
  U32 c;
  U32 d;
  U32 e;
  U32 f;
  U32 g;
  U32 h;
  U32 T1;
  U32 T2;

  a = load_bigendian(statebytes +  0);
  state[0] = a;
  b = load_bigendian(statebytes +  4);
  state[1] = b;
  c = load_bigendian(statebytes +  8);
  state[2] = c;
  d = load_bigendian(statebytes + 12);
  state[3] = d;
  e = load_bigendian(statebytes + 16);
  state[4] = e;
  f = load_bigendian(statebytes + 20);
  state[5] = f;
  g = load_bigendian(statebytes + 24);
  state[6] = g;
  h = load_bigendian(statebytes + 28);
  state[7] = h;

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

    F(w0, 0x428a2f98u)
    F(w1, 0x71374491u)
    F(w2, 0xb5c0fbcfu)
    F(w3, 0xe9b5dba5u)
    F(w4, 0x3956c25bu)
    F(w5, 0x59f111f1u)
    F(w6, 0x923f82a4u)
    F(w7, 0xab1c5ed5u)
    F(w8, 0xd807aa98u)
    F(w9, 0x12835b01u)
    F(w10, 0x243185beu)
    F(w11, 0x550c7dc3u)
    F(w12, 0x72be5d74u)
    F(w13, 0x80deb1feu)
    F(w14, 0x9bdc06a7u)
    F(w15, 0xc19bf174u)

    EXPAND

    F(w0, 0xe49b69c1u)
    F(w1, 0xefbe4786u)
    F(w2, 0x0fc19dc6u)
    F(w3, 0x240ca1ccu)
    F(w4, 0x2de92c6fu)
    F(w5, 0x4a7484aau)
    F(w6, 0x5cb0a9dcu)
    F(w7, 0x76f988dau)
    F(w8, 0x983e5152u)
    F(w9, 0xa831c66du)
    F(w10, 0xb00327c8u)
    F(w11, 0xbf597fc7u)
    F(w12, 0xc6e00bf3u)
    F(w13, 0xd5a79147u)
    F(w14, 0x06ca6351u)
    F(w15, 0x14292967u)

    EXPAND

    F(w0, 0x27b70a85u)
    F(w1, 0x2e1b2138u)
    F(w2, 0x4d2c6dfcu)
    F(w3, 0x53380d13u)
    F(w4, 0x650a7354u)
    F(w5, 0x766a0abbu)
    F(w6, 0x81c2c92eu)
    F(w7, 0x92722c85u)
    F(w8, 0xa2bfe8a1u)
    F(w9, 0xa81a664bu)
    F(w10, 0xc24b8b70u)
    F(w11, 0xc76c51a3u)
    F(w12, 0xd192e819u)
    F(w13, 0xd6990624u)
    F(w14, 0xf40e3585u)
    F(w15, 0x106aa070u)

    EXPAND

    F(w0, 0x19a4c116u)
    F(w1, 0x1e376c08u)
    F(w2, 0x2748774cu)
    F(w3, 0x34b0bcb5u)
    F(w4, 0x391c0cb3u)
    F(w5, 0x4ed8aa4au)
    F(w6, 0x5b9cca4fu)
    F(w7, 0x682e6ff3u)
    F(w8, 0x748f82eeu)
    F(w9, 0x78a5636fu)
    F(w10, 0x84c87814u)
    F(w11, 0x8cc70208u)
    F(w12, 0x90befffau)
    F(w13, 0xa4506cebu)
    F(w14, 0xbef9a3f7u)
    F(w15, 0xc67178f2u)

    a += state[0];
    b += state[1];
    c += state[2];
    d += state[3];
    e += state[4];
    f += state[5];
    g += state[6];
    h += state[7];

    state[0] = a;
    state[1] = b;
    state[2] = c;
    state[3] = d;
    state[4] = e;
    state[5] = f;
    state[6] = g;
    state[7] = h;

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
