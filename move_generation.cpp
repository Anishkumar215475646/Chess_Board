#include <string>
#include <vector>

using namespace std;

vector<string> generateAllLegalMoves(Board& originalBoard, bool whiteTurn) {
    vector<string> legalMoves;

    for (int fromRow = 0; fromRow < 8; fromRow++) {
        for (int fromCol = 0; fromCol < 8; fromCol++) {
            Piece piece = originalBoard.board[fromRow][fromCol];

            if (piece == EMPTY) continue;
            if (whiteTurn && (piece < WHITE_PAWN || piece > WHITE_KING)) continue;
            if (!whiteTurn && (piece < BLACK_PAWN || piece > BLACK_KING)) continue;

            for (int toRow = 0; toRow < 8; toRow++) {
                for (int toCol = 0; toCol < 8; toCol++) {
                    if (fromRow == toRow && fromCol == toCol) continue;

                    string moveStr = "";
                    moveStr += (char)(fromCol + 'a');
                    moveStr += (char)('8' - fromRow);
                    moveStr += (char)(toCol + 'a');
                    moveStr += (char)('8' - toRow);

                    Board tempBoard = originalBoard;
                    bool pseudoLegal = false;

                    if (piece == WHITE_PAWN || piece == BLACK_PAWN) {
                        pseudoLegal = movePawn(tempBoard, moveStr);
                    } else if (piece == WHITE_KING || piece == BLACK_KING) {
                        pseudoLegal = moveKing(tempBoard, moveStr);
                    } else if (piece == WHITE_ROOK || piece == BLACK_ROOK) {
                        pseudoLegal = moveRook(tempBoard, moveStr);
                    } else if (piece == WHITE_KNIGHT || piece == BLACK_KNIGHT) {
                        pseudoLegal = moveKnight(tempBoard, moveStr);
                    } else if (piece == WHITE_QUEEN || piece == BLACK_QUEEN) {
                        pseudoLegal = moveQueen(tempBoard, moveStr);
                    } else if (piece == WHITE_BISHOP || piece == BLACK_BISHOP) {
                        pseudoLegal = moveBishop(tempBoard, moveStr);
                    }

                    if (pseudoLegal) {
                        if (toRow == 0 && toCol == 0) tempBoard.blackCastleQ = false;
                        if (toRow == 0 && toCol == 7) tempBoard.blackCastleK = false;
                        if (toRow == 7 && toCol == 0) tempBoard.whiteCastleQ = false;
                        if (toRow == 7 && toCol == 7) tempBoard.whiteCastleK = false;

                        if (!tempBoard.isKingInCheck(whiteTurn)) {
                            legalMoves.push_back(moveStr);
                        }
                    }
                }
            }
        }
    }
    return legalMoves;
}