#include <iostream>
#include <string>
#include <cmath>

using namespace std;

// Recursive Perft Function
unsigned long long perft(Board board, int depth, bool whiteTurn) {
    if (depth == 0) {
        return 1;
    }
    unsigned long long nodes = 0;

    vector<string> moves = generateAllLegalMoves(board, whiteTurn);

    for (string move : moves) {
        Board tempBoard = board;
        
        int fromCol = move[0] - 'a';
        int fromRow = '8' - move[1];
        Piece piece = tempBoard.board[fromRow][fromCol];

        if (piece == WHITE_PAWN || piece == BLACK_PAWN) movePawn(tempBoard, move);
        else if (piece == WHITE_KING || piece == BLACK_KING) moveKing(tempBoard, move);
        else if (piece == WHITE_ROOK || piece == BLACK_ROOK) moveRook(tempBoard, move);
        else if (piece == WHITE_KNIGHT || piece == BLACK_KNIGHT) moveKnight(tempBoard, move);
        else if (piece == WHITE_QUEEN || piece == BLACK_QUEEN) moveQueen(tempBoard, move);
        else if (piece == WHITE_BISHOP || piece == BLACK_BISHOP) moveBishop(tempBoard, move);

        bool isDoublePush = (piece == WHITE_PAWN || piece == BLACK_PAWN) && abs(move[1] - move[3]) == 2;
        if (!isDoublePush) {
            tempBoard.enPassantTargetRow = -1; 
            tempBoard.enPassantTargetCol = -1;
        }

        nodes += perft(tempBoard, depth - 1, !whiteTurn);
    }

    return nodes;
}

void perftDivide(Board board, int depth, bool whiteTurn) {
    cout << "\n Starting Perft Test at Depth " << depth << " ---" << endl;

    if (depth == 0) {
        cout << "Nodes: 1" << endl;
        return;
    }

    unsigned long long totalNodes = 0;
    vector<string> moves = generateAllLegalMoves(board, whiteTurn);

    for (string move : moves) {
        Board tempBoard = board;

        int fromCol = move[0] - 'a';
        int fromRow = '8' - move[1];
        Piece piece = tempBoard.board[fromRow][fromCol];
        if (piece == WHITE_PAWN || piece == BLACK_PAWN) movePawn(tempBoard, move);
        else if (piece == WHITE_KING || piece == BLACK_KING) moveKing(tempBoard, move);
        else if (piece == WHITE_ROOK || piece == BLACK_ROOK) moveRook(tempBoard, move);
        else if (piece == WHITE_KNIGHT || piece == BLACK_KNIGHT) moveKnight(tempBoard, move);
        else if (piece == WHITE_QUEEN || piece == BLACK_QUEEN) moveQueen(tempBoard, move);
        else if (piece == WHITE_BISHOP || piece == BLACK_BISHOP) moveBishop(tempBoard, move);
        bool isDoublePush = (piece == WHITE_PAWN || piece == BLACK_PAWN) && abs(move[1] - move[3]) == 2;
        if (!isDoublePush) {
            tempBoard.enPassantTargetRow = -1; 
            tempBoard.enPassantTargetCol = -1;
        }

        unsigned long long nodes = perft(tempBoard, depth - 1, !whiteTurn);

        cout << move << ": " << nodes << endl;
        totalNodes += nodes;
    }

    cout << "\nTotal nodes: " << totalNodes << endl;
}