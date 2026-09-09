#include <iostream>
#include <string>

using namespace std;


bool moveKing(Board& board, string move) {

if (move.length() != 4)
    return false;


    int fromCol = move[0] - 'a';
    int fromRow = '8' - move[1];

    int toCol = move[2] - 'a';
    int toRow = '8' - move[3];

     if (fromRow < 0 || fromRow > 7 ||
        fromCol < 0 || fromCol > 7 ||
        toRow < 0 || toRow > 7 ||
        toCol < 0 || toCol > 7) {

        return false;
     }

    Piece king = board.board[fromRow][fromCol];

    if (king != WHITE_KING && king != BLACK_KING)
        return false;

    int rowDifference = toRow - fromRow;
     int colDifference = toCol - fromCol;


    if (rowDifference < -1 || rowDifference > 1 ||
        colDifference < -1 || colDifference > 1) {

        return false;
    }

    if (rowDifference == 0 && colDifference == 0)
        return false;


    Piece target = board.board[toRow][toCol];

    if (king == WHITE_KING) {

        if (isWhitePiece(target))
            return false;

    board.board[toRow][toCol] = king;
        board.board[fromRow][fromCol] = EMPTY;

        return true;
    }

    if (king == BLACK_KING) {

        if (isBlackPiece(target))
            return false;

        board.board[toRow][toCol] = king;
        board.board[fromRow][fromCol] = EMPTY;

        return true;
    }

    return false;
}

