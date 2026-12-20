/* shellargs.h — what the shell's command line asks of this start
 * (design.md §10.8): `pico-oric -t game.tap -d game.dsk`, or
 * `PICO-ORIC /T GAME.TAP /D GAME.DSK` in its DOS flavour.
 *
 * The text only: card.c reads and removes the shell's file, and acts on
 * this. Needs no FatFs and no machine, so it runs on the host
 * (test_shellargs).
 */
#ifndef PICO_ORIC_SHELLARGS_H
#define PICO_ORIC_SHELLARGS_H

#include <stdbool.h>
#include <stddef.h>

#include "config.h"

typedef struct {
    char tape[ORIC_PATH_MAX];   /* full paths, from the user's directory; */
    char disc[ORIC_PATH_MAX];   /* "" when not asked for                  */
    /* The first word that could not be used, as typed and cut to fit, and
     * why; what[0] is 0 when there was none. */
    char        what[17];
    const char *why;
} shellargs_t;

/* The file's len bytes of text, split in place, into *out. A file that is
 * not whole, of a version not known here, or for another program, asks for
 * nothing. */
void shellargs_parse(char *text, size_t len, shellargs_t *out);

#endif /* PICO_ORIC_SHELLARGS_H */
