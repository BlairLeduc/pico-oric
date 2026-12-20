/* See ../../README.md. */
#include <stdint.h>
typedef struct { uint32_t atrans[8]; } qmi_hw_t;
extern qmi_hw_t fake_qmi;
#define qmi_hw (&fake_qmi)
#define QMI_ATRANS0_BASE_BITS 0x00000fffu
