/* test_shellargs.c — the shell's words into a tape and a disc (shellargs.h,
 * design.md §10.8), on files as the shell writes them
 * (picocalc-shell's design.md §3.5). Needs no ROM.
 */

#include <stdio.h>
#include <string.h>

#include "shellargs.h"
#include "test_util.h"

static shellargs_t got;

/* The file for these words (each ended by \n), in `flavour`, from `dir`,
 * declared as `name`. */
static void parse_as(const char *name, const char *flavour, const char *dir, const char *words) {
    static char text[4700];
    int n = snprintf(text, sizeof text, "picocalc-args 1\n%s\n%s\n/pico2-apps/PICO-ORIC.UF2\n%s\n%s",
                     flavour, dir, name, words);
    shellargs_parse(text, (size_t)n, &got);
}

static void unix_(const char *words) { parse_as("pico-oric", "unix", "/home", words); }
static void dos(const char *words)   { parse_as("pico-oric", "dos", "/HOME/DOCS", words); }

static bool nothing(void) { return !got.tape[0] && !got.disc[0] && !got.what[0]; }

int main(void) {
    /* The shell writes a file at every start, with or without words. */
    unix_("");
    CHECK(nothing(), "no words: nothing asked");

    /* Each option, found from the user's directory. */
    unix_("-t\ngame.tap\n");
    CHECK(strcmp(got.tape, "/home/game.tap") == 0 && !got.disc[0] && !got.what[0], "-t: %s", got.tape);
    unix_("-d\n../discs/s.dsk\n");
    CHECK(strcmp(got.disc, "/discs/s.dsk") == 0 && !got.tape[0] && !got.what[0], "-d: %s", got.disc);
    unix_("-t\n/oric/tapes/a.tap\n-d\nb.dsk\n");
    CHECK(strcmp(got.tape, "/oric/tapes/a.tap") == 0 && strcmp(got.disc, "/home/b.dsk") == 0 &&
          !got.what[0], "both: %s %s", got.tape, got.disc);

    /* DOS's spelling: either case, its separator, and C:. */
    dos("/T\nGAME.TAP\n/d\nC:\\OTHER\\B.DSK\n");
    CHECK(strcmp(got.tape, "/HOME/DOCS/GAME.TAP") == 0 && strcmp(got.disc, "/OTHER/B.DSK") == 0 &&
          !got.what[0], "DOS: %s %s", got.tape, got.disc);

    /* The other flavour's spelling is not an option in this one. */
    unix_("-T\ngame.tap\n");
    CHECK(!got.tape[0] && strcmp(got.what, "-T") == 0 && strcmp(got.why, "no such option") == 0,
          "UNIX's -T: %s", got.what);
    dos("-T\nGAME.TAP\n");
    CHECK(!got.tape[0] && strcmp(got.what, "-T") == 0 && strcmp(got.why, "no option for it") == 0,
          "DOS's -T: %s", got.what);

    /* `-t *.tap` gives each match as a word, and the first is taken. */
    unix_("-t\na.tap\nb.tap\nc.tap\n");
    CHECK(strcmp(got.tape, "/home/a.tap") == 0 && !got.what[0], "a glob: %s %s", got.tape, got.what);
    unix_("-t\na.tap\n-t\nb.tap\n");
    CHECK(strcmp(got.tape, "/home/a.tap") == 0 && !got.what[0], "twice: %s", got.tape);

    /* A word that would otherwise be lost is named. */
    unix_("game.tap\n");
    CHECK(!got.tape[0] && strcmp(got.what, "game.tap") == 0 &&
          strcmp(got.why, "no option for it") == 0, "a bare name: %s", got.what);
    unix_("-x\n-t\na.tap\n");
    CHECK(strcmp(got.tape, "/home/a.tap") == 0 && strcmp(got.what, "-x") == 0 &&
          strcmp(got.why, "no such option") == 0, "an unknown option leaves the rest: %s", got.what);
    unix_("-t\n");
    CHECK(!got.tape[0] && strcmp(got.what, "-t") == 0 && strcmp(got.why, "no file given") == 0,
          "-t last: %s", got.what);
    unix_("-t\n-d\nb.dsk\n");
    CHECK(!got.tape[0] && strcmp(got.disc, "/home/b.dsk") == 0 && strcmp(got.what, "-t") == 0 &&
          strcmp(got.why, "no file given") == 0, "-t with no file before -d: %s", got.what);
    dos("/T\n/A/B\n");
    CHECK(!got.tape[0] && strcmp(got.what, "/T") == 0, "DOS's / is no separator: %s", got.what);
    dos("/T\nD:\\A.TAP\n");
    CHECK(!got.tape[0] && strcmp(got.why, "path not usable") == 0, "another drive: %s", got.what);

    /* The longest path that fits, and the next. */
    static char words[512], name[256];
    size_t room = ORIC_PATH_MAX - 1u - strlen("/home/");
    memset(name, 'n', room);
    name[room] = 0;
    snprintf(words, sizeof words, "-t\n%s\n", name);
    unix_(words);
    CHECK(strlen(got.tape) == ORIC_PATH_MAX - 1u && !got.what[0], "the longest: %zu", strlen(got.tape));
    name[room] = 'n';
    name[room + 1] = 0;
    snprintf(words, sizeof words, "-t\n%s\n", name);
    unix_(words);
    CHECK(!got.tape[0] && strcmp(got.why, "path not usable") == 0, "one more: %s", got.tape);

    /* A word longer than the row holds is cut, and ended. */
    memset(name, 'n', 40);
    name[40] = 0;
    snprintf(words, sizeof words, "%s\n", name);
    unix_(words);
    CHECK(strlen(got.what) == sizeof got.what - 1u, "the word cut: %s", got.what);

    /* Files that ask for nothing. */
    parse_as("pico-atom", "unix", "/home", "-t\ngame.tap\n");
    CHECK(nothing(), "another program's file");
    parse_as("pico-oric", "plan9", "/home", "-t\ngame.tap\n");
    CHECK(nothing(), "an unknown flavour");
    {
        char cut[] = "picocalc-args 1\nunix\n/home\n/P.UF2\npico-oric\n-t\ngame.tap";
        shellargs_parse(cut, strlen(cut), &got);
        CHECK(nothing(), "a file cut short");
        char later[] = "picocalc-args 2\nunix\n/home\n/P.UF2\npico-oric\n-t\ngame.tap\n";
        shellargs_parse(later, strlen(later), &got);
        CHECK(nothing(), "a later version");
        char none[] = "";
        shellargs_parse(none, 0, &got);
        CHECK(nothing(), "an empty file");
    }

    TEST_DONE();
}
