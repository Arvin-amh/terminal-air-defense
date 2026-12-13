# Air Defense

A terminal arcade game written in C and displayed with ncurses. Move an aircraft through the playfield, fire at incoming enemies, collect supplies, and keep track of health and score.

## What it does

- Runs a keyboard-controlled game loop with a menu, difficulty selection, animated terminal rendering, and collision checks.
- Uses separate modules for aircraft, drones, fighters, bombers, mines, ammunition, and healing pickups.
- Shows score and remaining health during play and appends game-over records to a local `records.txt` file.
- Offers Easy, Medium, and Hard modes from the main menu.

## Build and play

Install a C compiler, Make, and ncurses development headers. Build from the repository root:

```sh
make
./arvin
```

Navigate menus with the arrow keys and Enter. During play use **W/A/S/D** to move and **Space** to fire. Use a terminal window large enough to show the playfield and status bar.

## Code layout

- `main.c` manages the main loop, timing, displays, and game state.
- `input.c`, `plane.c` and `menu.c` handle controls, the player, and menus.
- `drone.c`, `fighter.c`, `bomber.c`, `mine.c`, `ammo.c` and `healer.c` implement entity behavior.
- `gameover.c` handles end-of-run feedback and record writing.
- `globals.h` declares the shared data structures.
