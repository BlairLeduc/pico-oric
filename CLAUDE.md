# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## What this repository is

An **Oric-1 and Oric Atmos emulator for the ClockworkPi PicoCalc**, in C
against the Raspberry Pi Pico SDK, on RP2350 boards only. The guest is a 6502A
at 1 MHz with a 16 KiB BASIC ROM (1.0 or 1.1), 16 or 48 KiB of RAM, a 6522
VIA, an AY-3-8912 reached through the VIA, and a ULA drawing 240×224 in
colour with serial attributes.

**Status: M0–M8 are done** (`docs/design.md` §15): the skeleton, its
banner checked on a Plus 2 W; pico-atom's 6502 and VIA passing their tests
here, with Dormann's and Clark's suites; the gate, the 6502 at ~30 % of
core 0 on the board (§3.2: 150 MHz is enough); the Oric on the host, both
ROMs booting on 16K and 48K, typed into, and agreeing with Oricutron line
for line (§13.4); video on the host, the goldens drawn identically by
Oricutron's ULA (§7.7); the keyboard on the host, the matrix settled by
sweeping both ROMs (§2.4) and the replay's pacing by executing them
(§9.3); and the board brought up, the panel's pattern, every key and the
card's ROMs checked on a Plus 2 W; and the Oric on the device, all four
machines booting from the card's ROMs in real time, presenting with no
dropped snapshots, at 27–31 % of core 0 with the hot code in SRAM (tier 2,
the default since M7). **M8 (AY audio) is done**: checked on the host
against a cycle-stepped model, on the board (paced on the audio queue,
ten minutes without an underrun, the late path forced), and by the
owner's ear. **M9 (menu and settings) is done**: run on the board over
the UART, and every page checked by the owner on a Pico 2 W in M15.
**M10 (tape by trap) is done**: checked on the host against both ROMs'
own routines, CSAVEd files loaded by Oricutron, archive games loaded
and run on the board, and tapes loaded by the owner. **M11 (snapshots) is
done**: checked on the host against both ROMs and our own, saved, loaded
and refused by name on the board over the UART, and a game saved, the
PicoCalc power-cycled and the game played on by the owner. **M12
(performance, corpus and soak) is done**: TOSEC's 1,061 tapes run on the host, the undocumented opcodes
decided against (`docs/design.md` §5.1), two tape rules from the corpus
in `tapeio`, the workloads measured against two controls, and the
30-minute soak passed, and archive tapes loaded with the release build
by the owner. **M13 (signal-level tape) is built** and run on the board:
the player matches both ROMs' CSAVE edge for edge on the host, CLOAD
reads it, the recorder's files load in Oricutron (one made on the
board among them), and turbo runs a load at 2.03×; an archive title
that loads only by the signal (L'Immonde Dr Kokus) loads on the board;
the owner's check is outstanding. **M14 (the Microdisc) is built**: the
WD1793 with a turning disc, the latch's memory map, `discio`, the Discs page
and the Machine row; Sedoric 3 boots, saves, loads, deletes and formats in
both ROMs on the host, a saved file loads in Oricutron, and 193 of TOSEC's
206 loadable images leave Oricutron's screen after 30 s (the other 13
explained); on the board Sedoric boots off the card, saves and loads, and
Oricutron reads the disc it wrote; the owner checked its pages in M15.
**M16 (the vertical-sync modification) is done**: the first
active line settled from Brown's measured timing (sync on lines 256–259),
the pulse on CB1 as two run-loop events a field, a Machine-page row, and
a test program tracing line for line against Oricutron with its VSync
hack on all four machines; on the way, a VIA read in an instruction's
last cycle no longer sees the next instruction's first tick (`design.md`
§5.3); the owner played Oricium, which wants the vsync cable, with the
hack on a Pico 2 W. **M15 (finish) is done**: game layouts, three built
in from a survey of the corpus's keys and any on the card; states that
carry their discs and tape (format version 2); the SWD counters and the
release soak over them, passed; the README; the owner's check of the
menus, a layout and the settings on a Pico 2 W.
The record of each milestone (what was verified, on
which board, on what date, and what was not checked) is in
`docs/milestones.md`. Add to it there.

**Settled decisions** (`docs/design.md` §18, 2026-10-07): **ROMs come from the
SD card, identified by SHA-1**, and none ships in the repository or the
firmware; the Microdisc is in scope as M14; ROM and RAM are independent
Machine-page rows, power-on default **Atmos 48K**; the licence is
**GPL-3.0**; one design document. Do not reopen these without the owner.
§18's P1–P4 are proposals the owner has not yet confirmed, and O1 is open.

## The documents

| File | Authority on |
|---|---|
| `docs/design.md` | the **guest** and the shape of this project's code: the Oric's hardware model, architecture, budgets, milestones, unverified constants |
| `docs/hardware-notes.md` | the **host**: PicoCalc wiring, protocols, timing, measured costs, quirks |
| `docs/emulator-lessons.md` | what pico-atom and pico-ace taught about writing any emulator on the PicoCalc |
| `docs/milestones.md` | what each milestone verified, on which board and date, and what it did not check |

Read `docs/design.md` before writing emulator code. Its §4.6 says which
sibling files to reuse, §15 says what each milestone builds and when it is
done, and §16 lists every guest fact that is not yet confirmed.

**Cross-references are load-bearing.** `design.md` writes `HW §N` for
hardware-notes, `EL §N` for emulator-lessons and plain `§N` for itself. Keep
the section numbers accurate when editing. `hardware-notes.md` and
`emulator-lessons.md` are **portable**: they travel between projects, so they
may cite each other but never `design.md`, this file or a source file. New
facts about the PicoCalc belong in `hardware-notes.md`, written so that they
stand alone.

**Notation:** `#XXXX` is a guest (Oric) address or value, in documents and
comments, as Oric BASIC writes hex. `0x` is a host value, and is what C code
uses. A *cycle* is a 6502 cycle at 1 MHz.

Documents are written in British spelling and in the plain, measured style of
the existing three: say what was checked, on what, and when.

## The siblings

`../pico-atom` (Acorn Atom) and `../pico-jupiter-ace` (Jupiter Ace) are
emulators for the same hardware, by the same author, under the same licence.
`design.md` §4.6 says which files to **copy and rename**, which to
**adapt**, and which are not used: the **6502 and the VIA from pico-atom**,
and the **port layer, tools and build from pico-ace**, the newer of the two.

- **Read the siblings, never edit them** from this project.
- Rename `PICO_ATOM_`/`PICO_ACE_` → `PICO_ORIC_`, `ATOM_`/`ACE_` → `ORIC_` and
  `atom_`/`ace_` → `oric_`. Change the `design.md §N` references in comments
  to this project's sections.
- **Bring the tests with it.** A copied module counts as reused only once its
  sibling's tests pass here under the new names.
- A copied file brings its `THIRD-PARTY.md` entry.

## Build and test

```sh
# host: src/core/ with the system compiler, no Pico SDK, under CTest
cmake -S . -B build/host -DPICO_ORIC_HOST=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build/host -j
tools/fetch-test-suites.sh           # Dormann's binary, and Clark's built with ca65
ctest --test-dir build/host --output-on-failure

# firmware: the newest SDK and toolchain under ~/.pico-sdk, unless
# PICO_SDK_PATH names one that exists
tools/build.sh                                          # build/pico/pico-oric.uf2
tools/build.sh -DPICO_ORIC_UART=OFF build/pico-release  # the build that ships
tools/build.sh -DPICO_ORIC_RAM_TIER=2 build/bench-t2    # one directory per tier
tools/build.sh -DPICO_ORIC_BOOT_ROM=10 -DPICO_ORIC_BOOT_RAM=16 build/boot-10-16  # another machine
tools/build.sh -DPICO_ORIC_AUDIO=OFF build/timer          # paced on the timer: audio's control
tools/build.sh -DPICO_ORIC_TURBO=OFF build/m13-noturbo    # a tape paced: turbo's control
tools/build.sh -DPICO_ORIC_DECK=OFF build/m13-nodeck      # the signal's checks out: their control
tools/build.sh -DPICO_ORIC_BOOT_MICRODISC=ON -DPICO_ORIC_BOOT_DISC=sedoric3.dsk build/m14-md  # boots a disc
tools/build.sh -DPICO_ORIC_BOOT_VSYNC=ON build/m16-vsync   # the VSync hack on, over the file

# hardware, with the Debug Probe's SWD and UART both connected, and the
# Mac's display kept awake (caffeinate -d): a sleeping display wedges the
# probe until it is replugged (hardware-notes.md §2.7)
tools/uart-log.sh 30 out/run.log &   # capture UART1 first, so the banner is in it
tools/flash.sh                       # reset halt + resume, never reset run (HW §2.7)
tools/flash.sh build/bench-t2/pico-oric-bench.elf   # M2's bench; its counts must say "= host"
tools/uart-type.sh 'PRINT 2+2\r'      # type at the guest
tools/uart-screen.sh                 # the guest's text screen into the capture
tools/uart-hold.sh                   # park for a card check; again to resume
tools/uart-type.sh $'\x1e'           # RS opens the menu, US pauses; ^P ^N ^B ^F its arrows
tools/perf-run.sh build/pico/pico-oric.elf out/m7/t0   # §14's workloads, one boot each
tools/perf-summary.sh out/m7/t0                         # one line per workload

# the trace diff against Oricutron (design.md §13.4), checkout in out/
git clone https://github.com/pete-gordon/oricutron.git out/oricutron
git -C out/oricutron checkout 002279fce9fa756d1d63cdc40ae97939eb7de7ed
tools/trace/build-oricutron.sh out/oricutron     # corrects its errata, by name
cmake --build build/host --target oric-trace
tools/trace-diff.py run --rom 1.0 --ram 16 --keys 'PRINT 2+2\n'
tools/trace-diff.py run --rom 1.1 --ram 48 --vsync   # CB1's test program, the hack on in both (M16)
tools/trace-diff.py run --rom 1.1 --ram 48 --test --keys 'CALL#480\n'  # T1 polled; #4A0 writes the VIA
tools/render-diff.sh                             # the goldens, drawn by Oricutron's ULA (§7.7)
build/host/test/host/test_tape --write out/m10/host-taps  # the trap's saves as .tap files
tools/trace-diff.py tape out/m10/host-taps/atmos-48k.tap  # CLOADed by Oricutron, off the signal
tools/build.sh -DPICO_ORIC_TAPE=OFF build/notape         # the trap's check out: its control
build/host/test/host/test_cassette --write out/m13/rec    # the recorder's files, for trace-diff tape
build/host/test/host/test_disc --write out/m14/host       # Sedoric's saves as .dsk files
tools/trace-diff.py disc out/m14/host/saved-1.1.dsk --then 'LOAD"M14"\nRUN\n'  # read by Oricutron
tools/trace-diff.py disc roms/sedoric3.dsk --drive1 out/m14/host/init.dsk --then 'DIR B\n'  # a data disc in drive 1
tools/disc-corpus.sh                                      # every .dsk, ours against Oricutron's screen

# M12's corpus (TOSEC, fetched into out/corpus, not committed) and soak
tools/fetch-corpus.sh                                # out/corpus/tap, out/corpus/dsk
tools/corpus-run.sh                                  # out/m12/corpus/report.txt
build/corpus/oric-corpus -r 11 -f 20000 -t TAPE...   # by the signal (fast tape off), M13
tools/soak.sh build/pico/pico-oric.elf 30 out/m12/soak   # tools/soak.bas; test_soak first

# M15: the release build's soak over SWD, and the layouts' survey
build/host/test/host/test_soak --write out/m15/soak      # SOAK.tap, for /oric/tapes/
tools/swd-counters.py read --screen                      # build/pico-release's block, live
tools/swd-counters.py soak                               # CLOAD"SOAK" first; hold H, then J
tools/layout-survey.sh                                   # out/m15/layouts/report.txt
```

Both targets build under `-Wall -Wextra -Werror`, and CI builds both on every
push. Run the host build as well as the firmware one: the core building clean
without the SDK is what keeps SDK headers out of `src/core/`.

- **No ROM is committed.** `roms/` is a gitignored staging area (only its
  README is in git). Host tests find `basic10.rom`, `basic11b.rom` and
  `microdis.rom` there by SHA-1 and **skip** without them; CI has none, and
  runs a test ROM of our own instead (design.md §13.3). `test_disc` also
  wants the Sedoric 3.006 disc and Oric DOS V1.13's there, any name ending
  `.dsk`, by SHA-1 (`roms/README.md`); its controller tests run without
  them. A skip is not a pass.
- **Our own test ROM** (`test/asm/oric_test_rom.s`) is assembled by CMake
  when ca65 is on the path at configure time; it is what proves the wiring
  in CI. `test/host/guest.c` types as the firmware will, PicoCalc
  events through `keymatrix`'s held set (design.md §9.1); a test that wants
  the ROM's own map sets cells with `oric_key_set` and runs
  `oric_run_field` itself.
- **Test suites are fetched, not committed** (design.md §5.4). A missing
  suite makes its test exit 77, reported as skipped. **A skipped functional
  test is an unverified CPU.**
- **Tests use no framework**: `test/host/test_util.h` with `CHECK` and
  `TEST_DONE`, one binary per area. Assert behaviour by executing it rather
  than by comparing two tables in the repository, and give a timing test a
  control that must fail.
- **A golden image proves nothing until someone has looked at it.** View
  every changed image before committing it, and run `tools/render-diff.sh`:
  Oricutron must draw the same frame identically. `test_golden --write DIR`
  rewrites them.

## Architecture: the parts that are easy to break

- **`src/core/` never includes an SDK header and never allocates.** State
  lives in `oric_t` or in buffers sized in `src/core/config.h`, where every
  fixed capacity lives. `src/port/` is the only place SDK headers belong.
- **`oric_run` is the seam.** It runs whole instructions until at least the
  requested cycles have passed and returns the true count. The caller
  carries the overshoot as debt. Never add a "run exactly N" variant. The
  field's length is the ULA's 50 or 60 Hz choice, never assumed.
- **Copy a machine with `oric_copy`, never `=`.** The page table points into
  the struct.
- **Load the ROM, then power on or reset.** `oric_init` powers on with the
  socket empty, and the CPU takes its reset vector then: without a second
  power-on it starts at `#FFFF`, the open bus's vector (found in M7).
- **`page_t` is exactly two pointers** (`read`, `write`, NULL for the slow
  path). Per-page flags go in a separate array. Page `#03` is I/O and always
  takes the slow path; decode there by mask, not equality.
- **Every AY access is a VIA sequence, and every keyboard scan is an AY
  write** (design.md §2.3). The AY is wired to the VIA's port A and CA2/CB2,
  not to the CPU's bus: CA2 = BC1, CB2 = BDIR, PB3 high is a key down.
- **The VIA's timing is cycle-exact against Oricutron** (design.md §5.3): an
  access to page `#03` brings the VIA to the access's cycle
  (`bus_read_at`/`m6502_t.io_at`, slow path only), a read k ticks on and a
  write k + 1, and the VIA runs two cycles behind the CPU at boundaries so
  the IRQ poll is the 6502's; a write's tick past the boundary is ticked
  back and its flags wait (`via_late`). Run the trace diff, with `--vsync`
  and `--test`'s loops, after touching any of it.
- **With the VSync hack, CB1 is the ULA's sync, not the tape** (`vsync.h`):
  two edges a field, events the slice ends at, placed from the field's
  start, which begins at the first instruction. The player stops driving
  CB1. Run `test_vsync` after touching `vsync.c`, `oric_run` or `bus.c`.
- **The AY is brought up to date lazily, stamped at the writing
  instruction's start** (design.md §8.2): a write to a sound register
  advances it first, and so does the field's end. A write to port A, which
  every keyboard scan makes, must not. Run `test_audio` and
  `test_audio_rom` after touching `ay8912.c` or `pcm.c`: both hold every
  sample to the cycle-stepped model in `ay_model.h`.
- **The signal is the ROM's own CSAVE, edge for edge** (design.md §10.4,
  `cassette.h`): halves of 210 or 418 cycles, T1's periods. Run
  `test_cassette` after touching `cassette.c`, the run slice in
  `oric_run`, or `bus.c`'s VIA path; the run loop must stay free of a
  per-instruction deck check (the slice ends at the deck's `due`).
- **The tape trap resumes inside the ROM's own loops** (design.md §10.3,
  `tape.h`): a served step leaves the machine where the ROM is after its
  last byte, and the ROM finishes. It sets only what the ROM goes on to
  read; `test_tape` holds the rest to the ROM's own routines on all four
  machines. Run it after touching `tape.c`, and plant a bug in anything
  you add: one that passes marks dead code (EL §8.2).
- **The Microdisc remaps `#C000–#FFFF` on every latch write**
  (`microdisc_map`, design.md §10.5): the BASIC ROM's pages are `PAGE_ROM`,
  the EPROM's `PAGE_EPROM`, and only those two flags tell `oric_copy` which
  array a page points into. The tape trap fires only on `PAGE_ROM`.
- **The disc turns in guest cycles** (`wd1793.h`): every timed step is an
  event the run loop's slice ends at (`m->cut` when one moves earlier, as
  the cassette's do). Run `test_disc` after touching `wd1793.c`,
  `microdisc.c`, `oric_run` or `bus.c`'s page `#03`; its timings are exact
  to the cycle, each with a control.
- **A drive is its mechanism, and refuses nothing** (design.md §10.5): its
  type (sides, tracks) is the port's, apart from the disc's geometry; the
  head stops at its last track while the track register counts on, and a
  one-sided drive ignores the side. A format larger than the drive must
  complete, as on a real Oric; do not add an error the hardware lacks.
- **There is no framebuffer, and no VRAM-byte diff.** A serial attribute
  changes every cell to its right without changing their bytes; the
  presenter's shadow holds **decoded cells** (design.md §7.3).

## Hardware invariants

From `hardware-notes.md` §10. Each one cost real debugging time on a sibling:

- `spi_set_format()` and the `D/CX` write go **before** CS low (the 40 ns
  CS-high rule).
- Never touch the LCD from an interrupt handler, and never mask interrupts
  around a blit. Audio has a ~3.5 ms refill deadline.
- **Core 1 never calls `sleep_us`/`sleep_ms`**: their alarm IRQ runs on
  core 0, in the middle of the guest. Use `busy_wait_us_32` (HW §9.7).
- **The PicoCalc shell** (`third_party/picocalc-shell/picocalc_shell.h`,
  verbatim, `THIRD-PARTY.md`): the menu's *Exit to shell* reboots into it
  through UF2 Loader's stage3, and `get_fattime()` stamps files with the
  time it keeps (design.md §10.1, §12). Never stop or set that timer, or
  write POWMAN scratch 0–2: the shell owns them. Verified on a Plus 2 on
  2026-10-28: settings saved, *Exit to shell*, and the file's time correct
  in the shell; with no card, *Exit to shell* refused.
- **The files' time** (`rtc.c`, design.md §10.1): the shell's clock first,
  then a DS3231 on GP4/GP5 in the settings file's `timezone` (a POSIX TZ
  string, `tz.c`; UTC by default), then 2026-01-01 00:00. The chip is read
  once, at boot, and only with `PICO_ORIC_UART=OFF`: the development build
  has UART1 on its pins. Neither clock is ever set. Verified by the
  owner on a Plus 2 on 2026-12-19: a file dated from the DS3231 in
  `timezone`, and one from the shell's clock.
- **The `.uf2` describes itself** (`info.c`, design.md §4.1): name, version,
  description and build date as binary info, for `picotool info` and the
  shell's `uf2info`. The version and date come from `cmake/version.cmake` at
  build time. Keep a description in `CMakeLists.txt` to 30 characters, and
  give one to any new image. `uf2info` checked in the shell by the owner,
  2026-12-19.
- **The shell's command line** (design.md §10.8): `card_boot` reads and
  removes `/.shell/args`, and `-t` and `-d` win over the file and the build
  for that one start. Never write them into the `settings_t` the menu saves
  from. `-t` and `-d` checked by the owner on a Plus 2, 2026-11-06;
  the refusals on the menu's row not yet.
- **Core 0 never calls `printf` once the guest runs.** It logs into a ring
  that core 1 drains.
- No flash writes: settings go to a text file on the card, written through
  `.new` and a rename.
- `main()` sets the core rail explicitly, because it survives a reset
  (HW §3).
- Build each SRAM tier in its own build directory and check its symbols with
  `arm-none-eabi-nm` (HW §9.8).

## Unverified constants

`docs/design.md` §16 lists every Oric fact written from secondary knowledge,
with a confidence for each. **Do not treat the design as authoritative for a
low or medium row.** Settle the row from a primary source, preferably by
**executing the real ROMs** on the host harness. Record in §16 how and when
it was settled, then make it a `#define`. A timing constant stays runtime
configuration until it is settled.

## Measurement discipline

Every performance figure in `design.md` is an estimate until a measurement
replaces it. Keep the estimate next to the measurement. Measure each feature
against a control build in the same sitting, and write results to a file.
"Built" and "done" are different words: a milestone with a device step is
done only once it has been checked on the device.

## Comments

Comments cite the document next to any decision that looks arbitrary, e.g.
`(design.md §7.3)` or `(hardware-notes.md §4.3)`, rather than restating the
reasoning. A device hook that does not exist yet is marked where its call
belongs, with a comment naming the milestone (`/* M13: ... */`).
