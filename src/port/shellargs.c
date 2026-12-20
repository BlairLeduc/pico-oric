/* shellargs.c — the shell's words into a tape and a disc (shellargs.h).
 *
 * This walks the words, not picocalc_shell_args_option, whose false means
 * alike that an option was not given, had no file, or made no path: the
 * shell refuses a program rather than drop a word (design.md §10.8), and a
 * word it hands over should not be dropped here either.
 */

#include "shellargs.h"

#include <stdio.h>
#include <string.h>

#include "picocalc_shell.h"

static void problem(shellargs_t *out, const char *word, const char *why) {
    if (out->what[0]) return;
    snprintf(out->what, sizeof out->what, "%s", word);
    out->why = why;
}

/* The option a word spells, in lower case, or 0 if it is not one: `-t`
 * exactly in UNIX's flavour, `/t` or `/T` in DOS's. */
static char option_letter(const picocalc_shell_args_t *a, const char *w) {
    if (w[0] != (a->dos ? '/' : '-') || !w[1] || w[2]) return 0;
    char c = w[1];
    if (a->dos && c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a');
    return c;
}

void shellargs_parse(char *text, size_t len, shellargs_t *out) {
    memset(out, 0, sizeof *out);
    picocalc_shell_args_t a;
    if (!picocalc_shell_args_parse(text, len, "pico-oric", &a)) return;

    char mark = a.dos ? '/' : '-';
    bool globbed = false;   /* past an option's file: `-t *.tap` gives each match */
    for (int i = 0; i < a.argc; i++) {
        const char *w = picocalc_shell_args_word(&a, i);
        if (w[0] != mark) {
            if (!globbed) problem(out, w, "no option for it");
            continue;
        }
        char c = option_letter(&a, w);
        if (c != 't' && c != 'd') {
            problem(out, w, "no such option");
            continue;
        }
        const char *file = picocalc_shell_args_word(&a, i + 1);
        if (!file || file[0] == mark) {
            problem(out, w, "no file given");
            continue;
        }
        i++;
        globbed = true;
        char *path = c == 't' ? out->tape : out->disc;
        if (path[0]) continue;   /* the first, as the header's option takes it */
        if (!picocalc_shell_args_path(&a, file, path, ORIC_PATH_MAX)) {
            path[0] = 0;
            problem(out, file, "path not usable");
        }
    }
}
