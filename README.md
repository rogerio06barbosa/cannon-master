# Cannon Master

LCOM project (FEUP) — **GRUPO_2LEIC10_4**. A 2D arcade cannon shooter written in C for Minix 3, using the LCOM drivers and Low-Level Code Framework (LCF). Players aim a rotating cannon with the mouse and shoot moving targets before the 120-second timer expires; scores are saved to a persistent leaderboard. Supports solo play (3 difficulty levels) and local 1vs1 multiplayer over the serial port.

## Table of contents

- [Repository layout](#repository-layout)
- [Features](#features)
- [Screenshots](#screenshots)
- [Requirements](#requirements)
- [Building and running](#building-and-running)
- [Controls](#controls)
- [Game modes and scoring](#game-modes-and-scoring)
- [Multiplayer protocol](#multiplayer-protocol)
- [Architecture](#architecture)
- [Documentation](#documentation)
- [Assets](#assets)
- [Notes and known limitations](#notes-and-known-limitations)
- [License](#license)
- [Declaration of Responsible AI Use](#declaration-of-responsible-ai-use)
- [Authors and acknowledgment](#authors-and-acknowledgment)

## Repository layout

| Path | Contents |
| --- | --- |
| `lab1/` | Bitwise ops, RTC and `compile_run.sh` |
| `lab2/` | Programmable interval timer (i8254), interrupts, LCF helpers, `libtimer.a` |
| `lab3/` | i8042 / keyboard driver and interrupt handling |
| `lab4/` | Mouse driver and packet decoding |
| `lab5/` | VBE graphics mode, XPM drawing, double buffering, rotated sprites |
| `experiment/` | Early I/O port experiment (`io_experiment.c`) |
| `proj/code/` | Final game: `Makefile`, `source/`, `include/`, `serial_port/`, `libdrivers.a` |
| `proj/documentation/` | Doxygen `Doxyfile` and generated `html/` + `latex/` output |
| `README.md` | This document |

The lab directories contain the drivers reused by the final project; `proj/code/Makefile` includes their headers and links `libdrivers.a` directly from `proj/code/`.

## Features

- Interrupt-driven game loop at 60 Hz (timer, keyboard, mouse and COM1 serial port).
- VBE mode `0x11A` (1280x1024, 16-bit direct color, 5:6:5) with double buffering.
- Mouse-controlled crosshair and cannon rotation via `atan2` from the cannon pivot to the cursor.
- Three target types with animation, HP, damage flash, explosion frames and circular hit detection.
- Solo mode with 3 progressive difficulty levels; 1vs1 mode over COM1 with a null-modem cable.
- Menus, controls screen, pause screen, name entry and top-10 leaderboard persisted in `scores.txt`.
- XPM sprites compiled directly into the binary (`assets.c`); Doxygen API documentation.

## Screenshots

Captures of the running game in the Minix LCOM environment:

![Main menu](screenshots/main-menu.png)
Main menu — Start, Controls, Exit and Leaderboard.

![Game mode selection](screenshots/game-mode-menu.png)
Game mode selection — Solo or 1vs1 multiplayer.

![Solo gameplay](screenshots/solo-game.png)
Solo gameplay — score, level and timer HUD, cannon, crosshair and targets in flight.

![Controls screen](screenshots/controls-menu.png)
Controls screen.

![Game over and name entry](screenshots/game-over.png)
Game over — final score and name entry for the leaderboard.

## Requirements

- Minix 3 with the LCOM course environment (`minix.lcom.mk`, `liblcf`, `libdrivers.a`, VBE BIOS extensions).
- Display supporting VBE mode `0x11A` (1280x1024, 16 bpp).
- For 1vs1: two Minix machines linked by a null-modem serial cable on COM1 (`0x3F8`, IRQ 4).

## Building and running

```sh
cd proj/code
make
minix-service run "$(pwd)/proj"
```

`make` produces the `proj` Minix service using `minix.lcom.mk` (sources listed in `SRCS`, `-pedantic`, includes from `include/` and `lab1/`–`lab5/`, links `-llcf -lm -ldrivers`). Following the pattern in `lab1/compile_run.sh`, launch it with `minix-service run "$(pwd)/proj"` from `proj/code` (superuser may be required for `minix-service`, as noted in that script). `lab2/`–`lab5/` build the same way with `make` in each directory, while `lab1/` uses `compile_run.sh`.

Two hardcoded log paths in `proj/code/source/main.c` are used by LCF at startup:

- `/home/lcom/labs/shared/proj/code/trace.txt` (`lcf_trace_calls`)
- `/home/lcom/labs/shared/proj/code/output.txt` (`lcf_log_output`)

Comment out those calls or make sure the directory exists and is writable.

The leaderboard path is **relative to the working directory at launch**, not to the source tree: `SCORES_FILE "../../scores.txt"` (`include/model/leaderboard.h`) is passed straight to `fopen`. If the service is started from `proj/code`, it therefore resolves to `<repository root>/scores.txt` — not `proj/code/scores.txt`. The tracked, empty `proj/code/scores.txt` is a leftover artifact (see Known limitations), not necessarily the file read at runtime. Start the service from the expected directory, or adjust `SCORES_FILE`, so the leaderboard is loaded from the intended location.

## Controls

| Input | Action |
| --- | --- |
| `W` / `S` / `A` / `D` or arrow keys | Navigate menus and pause screen |
| `Enter` or `Space` | Select option in menus and in the pause screen |
| `Enter` or `Space` during a level | Open the pause screen |
| `W` / `S` or arrow keys in pause screen | Choose Continue or return to main menu |
| Mouse move | Move crosshair and aim the cannon |
| Mouse left button | Fire (0.4 s cooldown, max 5 simultaneous bullets) |
| Letters / digits, `Backspace`, `Enter` | Enter name at game over and save score |
| `Space` in multiplayer lobby | Cancel matchmaking / disconnect |
| `Enter` or `Space` on leaderboard | Return to main menu |
| Main menu, Exit option | Quit the game (there is no Esc-to-quit shortcut) |

## Game modes and scoring

A round lasts **120 seconds**. At timeout the game enters the name-entry screen, saves the score to the top-10 leaderboard and shows the ranking. Up to 10 targets can be active at once.

**Solo difficulty levels** (`menu_controller.c`):

| Level | Target types | Spawn interval | Lifespan | Speed |
| --- | --- | --- | --- | --- |
| 1 | Asteroids | 1.5 s | 5.0 s | 2.0 |
| 2 | Asteroids, lasers | 1.0 s | 4.0 s | 3.5 |
| 3 | Asteroids, lasers, moons | 0.6 s | 3.0 s | 5.5 |

**Target types** (`target.h`, `level_controller.c`):

| Type | Sprite | HP | Points | Behavior |
| --- | --- | --- | --- | --- |
| `TARGET_NORMAL` | Asteroid | 1 | 50 | Bounces inside the play area, random direction |
| `TARGET_WALKER` | Laser | 1 | 500 | Fast horizontal crossing (3x base speed) |
| `TARGET_HEAVY` | Moon | 3 | 300 | Slow, animated, flashes on non-lethal hits |

In 1vs1 both players share the same target pool; only bullets fired by the local player increase the local score (opponent hits increment the opponent's score).

## Multiplayer protocol

Configured in `serial_port/serial_port.h` and `serial_port/serial_port.c`: COM1 (`0x3F8`), IRQ 4, 115200 bps, 8 data bits, 1 stop bit, even parity (`setup_lcr` ORs `LCR_PARITY_EVEN`), FIFOs enabled, receive interrupts on. Incoming bytes go into a 256-byte circular buffer consumed by `process_serial_port_data()`.

To play a 1vs1 match:

1. Connect the two Minix machines with a null-modem serial cable on COM1 (`0x3F8`, IRQ 4) and start the game on both.
2. On both machines, choose Start on the main menu, then `1VS1` on the game-mode screen. Each side sends `SP_OP_READY` and waits in the multiplayer lobby ("YOU: READY (WAITING)").
3. When both players are ready, the match starts on both machines (see deterministic seed note below). Press `Space` in the lobby to cancel matchmaking and disconnect.

Packets start with sync byte `0xFA` followed by an opcode:

| Opcode | Value | Payload | Meaning |
| --- | --- | --- | --- |
| `SP_OP_MOUSE_MOVE` | `0x01` | `x_lo, x_hi, y_lo, y_hi` | Opponent cursor position / aim |
| `SP_OP_FIRE` | `0x02` | `x_lo, x_hi, y_lo, y_hi` | Opponent fired toward position |
| `SP_OP_SEED` | `0x03` | — | Defined, unused |
| `SP_OP_READY` | `0x04` | — | Player ready in lobby |
| `SP_OP_DISCONNECT` | `0x05` | — | Player left lobby / match |

When both players are ready, the match starts with `srand(12345)` on both machines so target spawning is deterministic. Player 1's cannon sits at `x = 320` and player 2's at `x = 720` (local player uses blue bullets, opponent red).

## Architecture

- **State machine** (`include/controller/state.h`): `EXIT`, `MENU`, `LEVEL`, `NAME_INPUT`, `LEADERBOARD`, `PAUSE`.
- **Main loop** (`source/main.c`): enables mouse data reporting, subscribes to timer/keyboard/mouse/serial interrupts, sets 60 Hz timer, loads XPM assets and leaderboard, then dispatches callbacks (`timer_cb`, `kbd_cb`, `mouse_cb`, `sp_ih`) and renders the active state into the double buffer before copying to VRAM.
- **Model / controller split**: `source/model/` holds state and drawing (`menu`, `level`, `target`, `bullet`, `font`, `leaderboard`, `name_input`, `pause`, `assets`); `source/controller/` holds input navigation and game logic (`state`, `menu_controller`, `level_controller`, `pause_controller`).
- **Simulation** (`timer_cb` at 60 Hz): updates targets and bullets, checks collisions, decrements the level timer once per `sys_hz()` ticks.
- **Drivers**: `lab2` (timer/interrupts/utils), `lab3` (KBC/keyboard), `lab4` (mouse), `lab5` (VBE graphics), plus `serial_port/` for UART.

## Documentation

API documentation is generated with Doxygen from `proj/documentation/Doxyfile` (`INPUT = ../code`, HTML + LaTeX). Pre-generated HTML is available at `proj/documentation/html/index.html`. To regenerate:

```sh
cd proj/documentation
doxygen Doxyfile
```

## Assets

`proj/code/include/assets/` contains the XPM sprites compiled into `source/assets.c` (fonts, menu background, buttons, cannons, crosshair, blue/red bullets, asteroids, moons, lasers, explosions). The same directory also holds the original PNG/Aseprite/PSD source packs and their license PDFs used to produce the XPMs.

## Notes and known limitations

- Build and runtime paths are specific to the Minix LCOM environment; only `lab1/compile_run.sh` is provided as a standalone script.
- Keyboard scancode tables in `source/controller/state.c` and `source/model/name_input.c` assume a standard US PS/2 layout; name input accepts uppercase letters and digits.
- Some generated artifacts (`*.o`, `lab2/lab2`, `lab3/lab3`, `output.txt`, `trace.txt`, `proj/code/scores.txt`) are tracked in git; `.gitignore` only covers part of them.
- `lab2/` and `lab3/` contain prebuilt binaries and `libtimer.a` committed for reproducibility.

## License

No license has been specified for this repository's source code. Art assets retain the licenses of their original authors — see the license PDFs included in the asset packs under `proj/code/include/assets/`.

## Declaration of Responsible AI Use

We declare that:

1. We are responsible for all code and documentation in this repository, and we understand that we must be able to explain and justify any part of it on request.  
2. We have used AI-based tools (e.g., code assistants, chatbots, or generators) only to support my learning, not to bypass the intended learning outcomes or any assessment rules.  
3. Wherever AI tools contributed to this work, we have:  
   - Used them within the limits set by the course policies and institutional regulations.  
   - Reviewed, tested, and, where necessary, edited the outputs, taking full responsibility for their correctness, originality, and legality.  
   - Ensured that no confidential, personal, or sensitive data were shared with AI tools.  
4. We have not used AI tools to generate complete solutions that we present as entirely our own unaided work, and we have avoided plagiarism, whether from AI outputs or other sources.  
5. If asked, we will provide details of which tools we used, for which files or parts of the project, and how we verified and adapted their outputs.

Signed: `Rogério Barbosa`, `João Mucha`, `Sheila Albino`, `Francisco Teixeira`  
Date: `27/04/26`

## Authors and acknowledgment

LCOM Project for group GRUPO_2LEIC10_4.
Group members:

Francisco Teixeira (up202006111@up.pt)
João Mucha (up202406502@up.pt)
Rogério Barbosa (up202406902@up.pt)
Sheila Albino (up202109258@up.pt)
