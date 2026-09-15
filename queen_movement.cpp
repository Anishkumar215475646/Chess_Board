#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

bool moveQueen(Board& board, string move) {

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

    Piece queen = board.board[fromRow][fromCol];

    if (queen != WHITE_QUEEN && queen != BLACK_QUEEN)
        return false;

    if (fromRow == toRow && fromCol == toCol)
        return false;

    int rowDiff = abs(toRow - fromRow);
     int colDiff = abs(toCol - fromCol);

    if (!(fromRow == toRow ||
          fromCol == toCol ||
          rowDiff == colDiff)) {

        return false;
    }

    int rowDirection = 0;
     int colDirection = 0;

    if (toRow > fromRow)
        rowDirection = 1;
    else if (toRow < fromRow)
        rowDirection = -1;

    if (toCol > fromCol)
        colDirection = 1;
    else if (toCol < fromCol)
        colDirection = -1;
    int currentRow = fromRow + rowDirection;
     int currentCol = fromCol + colDirection;

    while (currentRow != toRow || currentCol != toCol) {

        if (board.board[currentRow][currentCol] != EMPTY)
            return false;

        currentRow += rowDirection;
        currentCol += colDirection;
    }

    Piece target = board.board[toRow][toCol];

    if (queen == WHITE_QUEEN) {

        if (isWhitePiece(target))
            return false;

        board.board[toRow][toCol] = queen;
        board.board[fromRow][fromCol] = EMPTY;

        return true;
    }

    if (queen == BLACK_QUEEN) {

        if (isBlackPiece(target))
            return false;

        board.board[toRow][toCol] = queen;
        board.board[fromRow][fromCol] = EMPTY;

        return true;
    }

    return false;
}