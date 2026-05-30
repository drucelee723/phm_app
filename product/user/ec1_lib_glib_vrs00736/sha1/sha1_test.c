#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "ec1_lib_types_vrs00715.h"
#include "sha1.h"

int main(int argc, char *argv[])
{
  SHA1_CONTEXT tSHA1Context;
  FILE *file;
  unsigned char *p_buffer;
  long flen;
  long todo;

  if (argc != 2)
  {
    fprintf(stderr, "Improper number of arguments!\n");
    return -1;
  }

  if ((file = fopen(argv[1], "r")) == NULL)
  {
    fprintf(stderr, "Cannot open file %s: %s\n", argv[1], strerror(errno));
    return -1;
  }

  fseek(file, 0, SEEK_END);
  flen = ftell(file);
  fseek(file, 0, SEEK_SET);

  if ((p_buffer = (unsigned char *) malloc(flen)) == NULL)
  {
    fclose(file);
    fprintf(stderr, "Cannot allocate memory (%s)!\n", strerror(errno));
    return -1;
  }

  fread(p_buffer, flen, 1, file);

  // whole file at once:
  SHA1_init(&tSHA1Context);
  SHA1_update(&tSHA1Context, p_buffer, flen);
  SHA1_finalize(&tSHA1Context);

  printf("%08x%08x%08x%08x%08x\n",
         (unsigned int) tSHA1Context.hash[0], \
         (unsigned int) tSHA1Context.hash[1], \
         (unsigned int) tSHA1Context.hash[2], \
         (unsigned int) tSHA1Context.hash[3], \
         (unsigned int) tSHA1Context.hash[4]);

  // byte-per-byte:
  SHA1_init(&tSHA1Context);
  todo = flen;

  while (todo)
  {
    SHA1_update(&tSHA1Context, &p_buffer[flen - todo], 1);
    todo--;
  }

  SHA1_finalize(&tSHA1Context);

  printf("%08x%08x%08x%08x%08x\n",
         (unsigned int) tSHA1Context.hash[0], \
         (unsigned int) tSHA1Context.hash[1], \
         (unsigned int) tSHA1Context.hash[2], \
         (unsigned int) tSHA1Context.hash[3], \
         (unsigned int) tSHA1Context.hash[4]);

  // 5 byte long chunks:
#define CHUNK_LEN       (5)
  SHA1_init(&tSHA1Context);
  todo = flen;

  while (todo)
  {
    if (todo >= CHUNK_LEN)
    {
      SHA1_update(&tSHA1Context, &p_buffer[flen - todo], CHUNK_LEN);
      todo -= CHUNK_LEN;
    }
    else
    {
      SHA1_update(&tSHA1Context, &p_buffer[flen - todo], todo);
      todo = 0;
    }
  }

  SHA1_finalize(&tSHA1Context);

  printf("%08x%08x%08x%08x%08x\n",
         (unsigned int) tSHA1Context.hash[0], \
         (unsigned int) tSHA1Context.hash[1], \
         (unsigned int) tSHA1Context.hash[2], \
         (unsigned int) tSHA1Context.hash[3], \
         (unsigned int) tSHA1Context.hash[4]);

  fclose(file);
  free(p_buffer);

  return 0;
}

