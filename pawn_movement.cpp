#define MOVE_LOGIC

#include "board_representation.cpp"

#include <iostream>
#include <string>

using namespace std;


bool isWhitePiece(Piece piece) {
    return piece == WHITE_PAWN || piece == WHITE_KNIGHT || piece == WHITE_BISHOP ||
           piece == WHITE_ROOK || piece == WHITE_QUEEN || piece == WHITE_KING;
}

bool isBlackPiece(Piece piece) {
    return piece == BLACK_PAWN || piece == BLACK_KNIGHT || piece == BLACK_BISHOP ||
           piece == BLACK_ROOK || piece == BLACK_QUEEN || piece == BLACK_KING;
}

bool movePawn(Board& board, string move) {

    if (move.length() != 4)
        return false;

    int fromCol = move[0] - 'a';
    int fromRow = '8' - move[1];
    int toCol = move[2] - 'a';
    int toRow = '8' - move[3];

    if (fromRow < 0 || fromRow > 7 || fromCol < 0 || fromCol > 7 ||
        toRow < 0 || toRow > 7 || toCol < 0 || toCol > 7)
        return false;

    Piece pawn = board.board[fromRow][fromCol];

    if (pawn != WHITE_PAWN && pawn != BLACK_PAWN)
        return false;

    if (pawn == WHITE_PAWN) {
    
        if (toCol == fromCol && toRow == fromRow - 1 && board.board[toRow][toCol] == EMPTY) {
            board.board[toRow][toCol] = pawn;
            board.board[fromRow][fromCol] = EMPTY;
            return true;
        }

        if (fromRow == 6 && toCol == fromCol && toRow == fromRow - 2 &&
            board.board[fromRow - 1][fromCol] == EMPTY && board.board[toRow][toCol] == EMPTY) {
            board.board[toRow][toCol] = pawn;
            board.board[fromRow][fromCol] = EMPTY;
            return true;
        }
    
        if ((toCol == fromCol - 1 || toCol == fromCol + 1) && toRow == fromRow - 1 &&
            isBlackPiece(board.board[toRow][toCol])) {
            board.board[toRow][toCol] = pawn;
            board.board[fromRow][fromCol] = EMPTY;
            return true;
        }
    }

    if (pawn == BLACK_PAWN) {
        if (toCol == fromCol && toRow == fromRow + 1 && board.board[toRow][toCol] == EMPTY) {
            board.board[toRow][toCol] = pawn;
            board.board[fromRow][fromCol] = EMPTY;
            return true;
        }
        if (fromRow == 1 && toCol == fromCol && toRow == fromRow + 2 &&
            board.board[fromRow + 1][fromCol] == EMPTY && board.board[toRow][toCol] == EMPTY) {
            board.board[toRow][toCol] = pawn;
            board.board[fromRow][fromCol] = EMPTY;
            return true;
        }

        if ((toCol == fromCol - 1 || toCol == fromCol + 1) && toRow == fromRow + 1 &&
            isWhitePiece(board.board[toRow][toCol])) {
            board.board[toRow][toCol] = pawn;
            board.board[fromRow][fromCol] = EMPTY;
            return true;
        }
    }

    return false;
}

int main() {

    Board chessBoard;
    chessBoard.printBoard();

    string move;

    while (true) {
        cout << "\nEnter move (example e2e4) or quit: ";
        cin >> move;

        if (move == "quit")
            break;

        if (movePawn(chessBoard, move)) {

            chessBoard.printBoard();
        } else {
            cout << "Invalid pawn move!" << endl;
        }
    }

    return 0;
}