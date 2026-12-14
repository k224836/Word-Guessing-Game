# Word Guessing Game

A Programming Fundamentals project written in **C**. Players guess words from partially hidden letter patterns and earn or lose points based on their answers.

## Features

- **Individual mode** for one player.
- **Tournament mode** for 2–20 players, with a final score table and winner announcement (including ties).
- **Two difficulty levels:** Easy shows a definition as a hint; Difficult shows only the incomplete word.
- Five randomly selected, non-repeating words per round.
- Correct guesses add one point; incorrect guesses subtract one point.
- Three incorrect answers end the player's round.
- Results are appended to `Individual.txt` or `Tournament.txt`.
- Input validation and bounded input buffers.

## Build and run

The project uses standard C (C11) and does not require Windows-specific headers or libraries.

### GCC (Windows MinGW, Linux, or macOS)

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 word_guessing_game.c -o word_guessing_game
```

Run on Linux/macOS:

```bash
./word_guessing_game
```

Run on Windows:

```powershell
.\word_guessing_game.exe
```

### CMake

```bash
cmake -S . -B build
cmake --build build
```

## How to play

1. Choose Individual or Tournament mode from the main menu.
2. Enter the player name(s).
3. Choose Easy (`E`) or Difficult (`D`).
4. Guess the complete word shown with missing letters.
5. Review the score after each answer and the final result at the end of the round.

The game uses a five-question round, but a round ends early once the player gives three incorrect answers. Results are saved in the current working directory.

## Project structure

- `word_guessing_game.c` — complete game implementation.
- `CMakeLists.txt` — optional CMake build configuration.
- `README.md` — build instructions and gameplay overview.
- `.gitignore` — ignores generated binaries, build files, and score records.

## Notes

The original submission used a Windows API window but performed gameplay through console input. This version keeps the original core gameplay (individual play, tournament play, Easy/Difficult levels, scoring, and result files) in a portable C11 console application so it can be compiled and run on Windows, Linux, and macOS. The difficult word list retains the vocabulary exercise; the spelling `phenominal` from the original list has been corrected to `phenomenal`.
