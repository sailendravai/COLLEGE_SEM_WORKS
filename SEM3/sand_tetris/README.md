# Sand-Tetris

A C game project for Computer Programming (CT101), built with SDL2. The game combines falling sand particles and Tetris-style gameplay, with audio, fonts, scoring, and high-score support.

## Project files

- `src/` — game loop, gameplay, audio, font rendering, and high-score code.
- `assets/` — fonts, game icon, example UI, background music, and sound effects. The Makefile copies these assets into `build/` before running the game.
- `Makefile` — builds the C sources and launches the game.
- `LICENSE` — MIT License.

## Build and run

On Linux, install GCC, GNU Make, SDL2, SDL2_mixer, SDL2_ttf, and the SDL2 development tools that provide `sdl2-config`. From this directory, run:

```sh
make
```

The included Makefile compiles all `src/*.c` files into `build/game`, copies `assets/` into `build/assets/`, and launches the game from `build/`.

## Credits

This project is based on the Sand-Tetris source listed at [KenniBlank/2P-Sand-Tetris](https://github.com/KenniBlank/2P-Sand-Tetris). The README and assets retain their respective upstream credits and license notices.