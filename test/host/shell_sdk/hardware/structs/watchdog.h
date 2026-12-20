/* See ../../README.md. */
#include <stdint.h>
typedef struct { uint32_t scratch[8]; } watchdog_hw_t;
extern watchdog_hw_t fake_watchdog;
#define watchdog_hw (&fake_watchdog)
