#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool moveKnight(Board& board, string move) {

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

      Piece knight = board.board[fromRow][fromCol];

    if (knight != WHITE_KNIGHT && knight != BLACK_KNIGHT)
        return false;

    if (fromRow == toRow && fromCol == toCol)
        return false;

     int rowDiff = abs(toRow - fromRow);
     int colDiff = abs(toCol - fromCol);
    if (!((rowDiff == 2 && colDiff == 1) ||
          (rowDiff == 1 && colDiff == 2))) {

        return false;
    }

     Piece target = board.board[toRow][toCol];

    if (knight == WHITE_KNIGHT) {

        if (isWhitePiece(target))
            return false;
        board.board[toRow][toCol] = knight;
        board.board[fromRow][fromCol] = EMPTY;

        return true;
    }

    if (knight == BLACK_KNIGHT) {
        if (isBlackPiece(target))
            return false;
        board.board[toRow][toCol] = knight;
        board.board[fromRow][fromCol] = EMPTY;

        return true;
    }

    return false;
}