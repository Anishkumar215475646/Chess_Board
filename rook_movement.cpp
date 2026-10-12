#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

bool moveRook(Board& board, string move) {
    if (move.length() != 4) return false;

    if (move.length() <4 || move.length()>5)
        return false;

  int fromCol = move[0] - 'a';
    int fromRow = '8' - move[1];

    int toCol = move[2] - 'a';
    int toRow = '8' - move[3];

    if (fromRow < 0 || fromRow > 7 || fromCol < 0 || fromCol > 7 || toRow < 0 || toRow > 7 ||
        toCol < 0 || toCol > 7) {
        return false;
    }

    Piece rook = board.board[fromRow][fromCol];

    if (rook != WHITE_ROOK && rook != BLACK_ROOK) return false;
    if (fromRow != toRow && fromCol != toCol) return false;

    if (fromRow == toRow && fromCol == toCol) return false;

    if (fromRow == toRow) {
        int startCol = min(fromCol, toCol);
        int endCol = max(fromCol, toCol);

        for (int col = startCol + 1; col < endCol; col++) {
            if (board.board[fromRow][col] != EMPTY) return false;
        }
    } else {
        int startRow = min(fromRow, toRow);
        int endRow = max(fromRow, toRow);

        for (int row = startRow + 1; row < endRow; row++) {
            if (board.board[row][fromCol] != EMPTY) return false;
        }
    }

    Piece target = board.board[toRow][toCol];

    if (rook == WHITE_ROOK) {
        if (isWhitePiece(target)) return false;
        board.board[toRow][toCol] = rook;
        board.board[fromRow][fromCol] = EMPTY;

        // Castlingg code 
        if (fromRow == 7 && fromCol == 0) board.whiteCastleQ = false;
        if (fromRow == 7 && fromCol == 7) board.whiteCastleK = false;

        return true;
    }
    if (rook == BLACK_ROOK) {
        if (isBlackPiece(target)) return false;

        board.board[toRow][toCol] = rook;
        board.board[fromRow][fromCol] = EMPTY;

        //Casteling code
        if (fromRow == 0 && fromCol == 0) board.blackCastleQ = false;
        if (fromRow == 0 && fromCol == 7) board.blackCastleK = false;

        return true;
    }

    return false;
}