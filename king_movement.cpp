#include <iostream>
#include <string>

using namespace std;

bool moveKing(Board& board, string move) {
    if (move.length() < 4 || move.length() > 5) return false;

    int fromCol = move[0] - 'a';
    int fromRow = '8' - move[1];
    int toCol = move[2] - 'a';
    int toRow = '8' - move[3];

    if (fromRow < 0 || fromRow > 7 || fromCol < 0 || fromCol > 7 ||
        toRow < 0 || toRow > 7 || toCol < 0 || toCol > 7) {
        return false;
    }

    Piece king = board.board[fromRow][fromCol];
    if (king != WHITE_KING && king != BLACK_KING) return false;

    int rowDifference = toRow - fromRow;
    int colDifference = toCol - fromCol;

    bool isCastling = (rowDifference == 0 && (colDifference == 2 || colDifference == -2));
    
    // CASTLING LOGIC
    
    if (isCastling) {
        if (king == WHITE_KING) {
            if (fromRow != 7 || fromCol != 4) return false;
            if (toCol == 6) { 
                if (!board.whiteCastleK) return false; 
                if (board.board[7][5] == EMPTY && board.board[7][6] == EMPTY && board.board[7][7] == WHITE_ROOK) {
                    if (board.isSquareAttacked(7, 4, false) || board.isSquareAttacked(7, 5, false) || board.isSquareAttacked(7, 6, false)) {
                        return false;
                    }
                    board.board[7][6] = WHITE_KING; 
                    board.board[7][4] = EMPTY;      
                    board.board[7][5] = WHITE_ROOK; 
                    board.board[7][7] = EMPTY;     
                    board.whiteCastleK = false;
                    board.whiteCastleQ = false;
                    return true;
                }
            } 
            else if (toCol == 2) { 
                if (!board.whiteCastleQ) return false;

                if (board.board[7][3] == EMPTY && board.board[7][2] == EMPTY && board.board[7][1] == EMPTY && board.board[7][0] == WHITE_ROOK) {
                    if (board.isSquareAttacked(7, 4, false) || board.isSquareAttacked(7, 3, false) || board.isSquareAttacked(7, 2, false)) {
                        return false;
                    }
                    board.board[7][2] = WHITE_KING; 
                    board.board[7][4] = EMPTY;    
                    board.board[7][3] = WHITE_ROOK; 
                    board.board[7][0] = EMPTY;     
                    board.whiteCastleK = false;
                    board.whiteCastleQ = false;
                    return true;
                }
            }
        } 
        else if (king == BLACK_KING) {
            if (fromRow != 0 || fromCol != 4) return false;
            if (toCol == 6) {  
                if (!board.blackCastleK) return false;

                if (board.board[0][5] == EMPTY && board.board[0][6] == EMPTY && board.board[0][7] == BLACK_ROOK) {
                    // Attack check by White (true)
                    if (board.isSquareAttacked(0, 4, true) || board.isSquareAttacked(0, 5, true) || board.isSquareAttacked(0, 6, true)) {
                        return false;
                    }

                    board.board[0][6] = BLACK_KING; 
                    board.board[0][4] = EMPTY;      
                    board.board[0][5] = BLACK_ROOK; 
                    board.board[0][7] = EMPTY;      
                    
                    board.blackCastleK = false;
                    board.blackCastleQ = false;
                    return true;
                }
            }
            else if (toCol == 2) { 
                if (!board.blackCastleQ) return false;

                if (board.board[0][3] == EMPTY && board.board[0][2] == EMPTY && board.board[0][1] == EMPTY && board.board[0][0] == BLACK_ROOK) {
                    if (board.isSquareAttacked(0, 4, true) || board.isSquareAttacked(0, 3, true) || board.isSquareAttacked(0, 2, true)) {
                        return false;
                    }

                    board.board[0][2] = BLACK_KING;
                    board.board[0][4] = EMPTY;      
                    board.board[0][3] = BLACK_ROOK; 
                    board.board[0][0] = EMPTY;      
                    
                    board.blackCastleK = false;
                    board.blackCastleQ = false;
                    return true;
                }
            }
        }
        return false; 
    }
    if (rowDifference < -1 || rowDifference > 1 || colDifference < -1 || colDifference > 1) {
        return false;
    }
    if (rowDifference == 0 && colDifference == 0) return false;

    Piece target = board.board[toRow][toCol];

    if (king == WHITE_KING) {
        if (isWhitePiece(target)) return false;

        board.board[toRow][toCol] = king;
        board.board[fromRow][fromCol] = EMPTY;
        board.whiteCastleK = false;
        board.whiteCastleQ = false;
        return true;
    }

    if (king == BLACK_KING) {
        if (isBlackPiece(target)) return false;

        board.board[toRow][toCol] = king;
        board.board[fromRow][fromCol] = EMPTY;
        board.blackCastleK = false;
        board.blackCastleQ = false;
        return true;
    }

    return false;
}