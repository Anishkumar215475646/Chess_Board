#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

enum Piece {
    EMPTY,

    WHITE_PAWN,
    WHITE_KNIGHT,
    WHITE_BISHOP,
    WHITE_ROOK,
    WHITE_QUEEN,
    WHITE_KING,

    BLACK_PAWN,
    BLACK_KNIGHT,
    BLACK_BISHOP,
    BLACK_ROOK,
    BLACK_QUEEN,
    BLACK_KING
};




string pieceToName(Piece piece) {

    switch (piece) {

        case EMPTY:
            return "Empty";

        // White Pieces
        case WHITE_PAWN:
            return "WhitePawn";

        case WHITE_KNIGHT:
            return "WhiteKnight";

        case WHITE_BISHOP:
            return "WhiteBishop";

        case WHITE_ROOK:
            return "WhiteRook";

        case WHITE_QUEEN:
            return "WhiteQueen";

        case WHITE_KING:
            return "WhiteKing";


        // Black Pieces
        case BLACK_PAWN:
            return "BlackPawn";

        case BLACK_KNIGHT:
            return "BlackKnight";

        case BLACK_BISHOP:
            return "BlackBishop";

        case BLACK_ROOK:
            return "BlackRook";

        case BLACK_QUEEN:
            return "BlackQueen";

        case BLACK_KING:
            return "BlackKing";
    }

    return "Unknown";
}


int main() {



    return 0;
}