

void applyMoveToBoard(Board& tempBoard, string moveStr) {
    int fromCol = moveStr[0] - 'a';
    int fromRow = '8' - moveStr[1];
    Piece piece = tempBoard.board[fromRow][fromCol];

    if (piece == WHITE_PAWN || piece == BLACK_PAWN) movePawn(tempBoard, moveStr);
    else if (piece == WHITE_KING || piece == BLACK_KING) moveKing(tempBoard, moveStr);
    else if (piece == WHITE_ROOK || piece == BLACK_ROOK) moveRook(tempBoard, moveStr);
    else if (piece == WHITE_KNIGHT || piece == BLACK_KNIGHT) moveKnight(tempBoard, moveStr);
    else if (piece == WHITE_QUEEN || piece == BLACK_QUEEN) moveQueen(tempBoard, moveStr);
    else if (piece == WHITE_BISHOP || piece == BLACK_BISHOP) moveBishop(tempBoard, moveStr);

    bool isDoublePush = (piece == WHITE_PAWN || piece == BLACK_PAWN) && abs(moveStr[1] - moveStr[3]) == 2;
    if (!isDoublePush) {
        tempBoard.enPassantTargetRow = -1; 
        tempBoard.enPassantTargetCol = -1;
    }
}