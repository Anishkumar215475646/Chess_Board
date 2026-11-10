#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

const int centerBonus[8][8] = {{-5, -4, -3, -3, -3, -3, -4, -5}, {-4, -2, 0, 0, 0, 0, -2, -4},
                               {-3, 0, 1, 2, 2, 1, 0, -3},       {-3, 0, 2, 4, 4, 2, 0, -3},
                               {-3, 0, 2, 4, 4, 2, 0, -3},       {-3, 0, 1, 2, 2, 1, 0, -3},
                               {-4, -2, 0, 0, 0, 0, -2, -4},     {-5, -4, -3, -3, -3, -3, -4, -5}};

int getPieceValueForOrdering(Piece p) {
    switch (p) {
        case WHITE_PAWN:
        case BLACK_PAWN:
            return 10;
        case WHITE_KNIGHT:
        case BLACK_KNIGHT:
            return 30;
        case WHITE_BISHOP:
        case BLACK_BISHOP:
            return 30;
        case WHITE_ROOK:
        case BLACK_ROOK:
            return 50;
        case WHITE_QUEEN:
        case BLACK_QUEEN:
            return 90;
        case WHITE_KING:
        case BLACK_KING:
            return 9000;
        default:
            return 0;
    }
}

int scoreMove(Board& board, string moveStr) {
    int score = 0;
    int fromCol = moveStr[0] - 'a';
    int fromRow = '8' - moveStr[1];
    int toCol = moveStr[2] - 'a';
    int toRow = '8' - moveStr[3];

    Piece movingPiece = board.board[fromRow][fromCol];
    Piece capturedPiece = board.board[toRow][toCol];

    if (capturedPiece != EMPTY) {
        score =
            10 * getPieceValueForOrdering(capturedPiece) - getPieceValueForOrdering(movingPiece);
    }

    return score;
}

int evaluateBoard(Board& board) {
    int score = 0;
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            Piece p = board.board[r][c];
            if (p == EMPTY) continue;

            int pieceValue = 0;
            // White Pieces
            if (p == WHITE_PAWN)
                pieceValue = 10 + centerBonus[r][c];
            else if (p == WHITE_KNIGHT)
                pieceValue = 30 + centerBonus[r][c];
            else if (p == WHITE_BISHOP)
                pieceValue = 30 + centerBonus[r][c];
            else if (p == WHITE_ROOK)
                pieceValue = 50;
            else if (p == WHITE_QUEEN)
                pieceValue = 90;
            else if (p == WHITE_KING)
                pieceValue = 9000;

            else if (p == BLACK_PAWN)
                pieceValue = -(10 + centerBonus[r][c]);
            else if (p == BLACK_KNIGHT)
                pieceValue = -(30 + centerBonus[r][c]);
            else if (p == BLACK_BISHOP)
                pieceValue = -(30 + centerBonus[r][c]);
            else if (p == BLACK_ROOK)
                pieceValue = -50;
            else if (p == BLACK_QUEEN)
                pieceValue = -90;
            else if (p == BLACK_KING)
                pieceValue = -9000;

            score += pieceValue;
        }
    }
    return score;
}

// Minimax Search with Alpha-Beta Pruning and Move Ordering
int minimax(Board board, int depth, int alpha, int beta, bool isMaximizingPlayer) {
    if (depth == 0) {
        return evaluateBoard(board);
    }

    vector<string> moves = generateAllLegalMoves(board, isMaximizingPlayer);

    // Checkmate or Stalemate handling
    if (moves.empty()) {
        if (board.isKingInCheck(isMaximizingPlayer)) {
            return isMaximizingPlayer ? -99999 + depth : 99999 - depth;
        }
        return 0;  // Stalemate
    }

    sort(moves.begin(), moves.end(), [&board](const string& a, const string& b) {
        return scoreMove(board, a) > scoreMove(board, b);
    });

    if (isMaximizingPlayer) {
        int maxEval = -1000000;
        for (string move : moves) {
            Board tempBoard = board;
            applyMoveToBoard(tempBoard, move);

            int eval = minimax(tempBoard, depth - 1, alpha, beta, false);

            maxEval = max(maxEval, eval);
            alpha = max(alpha, eval);
            if (beta <= alpha) break;
        }
        return maxEval;
    } else {
        int minEval = 1000000;
        for (string move : moves) {
            Board tempBoard = board;
            applyMoveToBoard(tempBoard, move);

            int eval = minimax(tempBoard, depth - 1, alpha, beta, true);

            minEval = min(minEval, eval);
            beta = min(beta, eval);
            if (beta <= alpha) break;
        }
        return minEval;
    }
}

void suggestBestMoves(Board board, int depth, bool whiteTurn) {
    vector<string> moves = generateAllLegalMoves(board, whiteTurn);

    if (moves.empty()) return;

    sort(moves.begin(), moves.end(), [&board](const string& a, const string& b) {
        return scoreMove(board, a) > scoreMove(board, b);
    });

    vector<pair<int, string>> moveScores;

    for (string move : moves) {
        Board tempBoard = board;
        applyMoveToBoard(tempBoard, move);

        int score = minimax(tempBoard, depth - 1, -1000000, 1000000, !whiteTurn);

        moveScores.push_back({score, move});
    }

    if (whiteTurn) {
        sort(moveScores.rbegin(), moveScores.rend());
    } else {
        sort(moveScores.begin(), moveScores.end());
    }

    cout << "\n   Engine Suggestions " << endl;
    int limit = min(3, (int)moveScores.size());
    for (int i = 0; i < limit; i++) {
        int currentScore = moveScores[i].first;
        cout << i + 1 << ". Move: " << moveScores[i].second;

        if (currentScore > 90000) {
            cout << " (Score: Mate in " << (99999 - currentScore) << ")";
        } else if (currentScore < -90000) {
            cout << " (Score: Mate in " << (currentScore + 99999) << ")";
        } else {
            cout << " (Score: " << currentScore << ")";
        }
        cout << endl;
    }
}