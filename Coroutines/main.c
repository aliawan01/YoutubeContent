#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define true 1
#define false 0

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef float f32;
typedef double f64;

typedef u32 b32;

#define CR_BEGIN switch ((ctx)->state) { case 0:
#define CR_RETURN(val) do { (ctx)->state = __LINE__; return (val); case __LINE__:; } while (0);
#define CR_END }

typedef struct {
  i32 state;
  i32 counter;
} CoroutineCtx;

u32 range(CoroutineCtx* ctx, u32 start, u32 end) {
  CR_BEGIN;

  for (ctx->counter = start; ctx->counter < end; ctx->counter++) {
    CR_RETURN(ctx->counter);
  }

  CR_END;

  return 0;
}

int main(void) {
  CoroutineCtx ctx = { 0 };

  u32 i = 0;
  for (; (i = range(&ctx, 1, 100));) {
    printf("i: %d\n", i);
  }

  return 0;
}
