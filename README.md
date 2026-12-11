# Pokemon Tactical Battle

This is a Computer Programming III course project written in C.

The game is played by two players on a 10x10 board. Each player has six randomly selected Pokemon. Players can attack, move or change their active Pokemon.

The game ends when one player has no Pokemon left alive. The winner and battle history are displayed at the end of the game.

## Project Files

- `main.c` - Starts the program.
- `structs.h` - Struct and enum definitions.
- `init.c / init.h` - Data and player initialization.
- `board.c / board.h` - Game board and distance calculation.
- `battle.c / battle.h` - Battle and round operations.
- `game.c / game.h` - Game loop and battle history.

## Compilation

`gcc -Wall -Werror -Wextra *.c -o project`

## Running the Game

On Windows:

`.\project.exe`

On Linux:

`./project`

The `types.txt`, `moves.txt` and `pokemon.txt` files must be in the project directory.

---

**Feyza Solakoğlu**