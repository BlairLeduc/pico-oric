/* See ../README.md. */
#include <stdint.h>
void busy_wait_us(uint64_t us);
#define tight_loop_contents() ((void)0)
