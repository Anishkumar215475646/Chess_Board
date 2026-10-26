# Chess Management (C++ Chess Engine)

A chess game built from scratch in C++ to understand core chess concepts, move generation mechanics, and performance testing.

## Features Implemented

1. **Board Representation**
   - Custom 8x8 grid system using enums for piece identification and state tracking.
   - Manages castling rights, en-passant targets, and active turns.

2. **Piece Movement Logic**
   - Separate movement rules implemented for pawns, knights, bishops, rooks, queens, and kings.
   - Handles edge cases, sliding piece blocking, and captures.

3. **Move Generation & Validation**
   - Generates legal moves dynamically using `generateAllLegalMoves()`.
   - Built-in check detection (`isKingInCheck` and `isSquareAttacked`) to prevent illegal moves that leave the king under attack.
   - Uses temporary board copies to validate pseudo-legal moves.

4. **FEN Support**
   - Full implementation of Forsyth-Edwards Notation (FEN) for loading any custom board position and exporting current board states back to FEN strings.

5. **Testing & Perft**
   - Integrated Perft (Performance Test) node counting (`perftDivide`) to verify move generator accuracy.
   - Configured GoogleTest via CMake for automated unit testing.

## Tech Stack

- **Language:** C++ (C++14)
- **Build System:** CMake
- **Compiler:** MinGW GCC (Windows)
- **Testing Framework:** GoogleTest

## How to Build and Run

1. Clone or open the project folder in terminal:
   ```bash
   cd "Chess Management"

2. Configure the project using CMake
   ```bash
   cmake -B build -G "MinGW Makefiles"

3. Build the executiable
   ```bash
   cmake --build .

4. Run the test file generated
   ```bash
   .\perft_tests.exe

### Above steps is for testing purpose if you want to simply play the game then check in "board_representation.cpp" file for main function if there is game_main then convert it into only main and then run this file and if main is there then simply run the file.