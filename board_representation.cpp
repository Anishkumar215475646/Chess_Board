#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

enum Piece {
    EMPTY,

    WHITE_PAWN,
    WHITE_KNIGHT,
    WHITE_BISHOP,
    WHITE_ROOK,
    WHITE_QUEEN,
    WHITE_KING,

    BLACK_PAWN,
    BLACK_KNIGHT,
    BLACK_BISHOP,
    BLACK_ROOK,
    BLACK_QUEEN,
    BLACK_KING
};

string pieceToName(Piece piece) {
    switch (piece) {
        case EMPTY:
            return "Empty";
        // White Pieces
        case WHITE_PAWN:
            return "WhitePawn";
        case WHITE_KNIGHT:
            return "WhiteKnight";
        case WHITE_BISHOP:
            return "WhiteBishop";
        case WHITE_ROOK:
            return "WhiteRook";
        case WHITE_QUEEN:
            return "WhiteQueen";
        case WHITE_KING:
            return "WhiteKing";
        // Black Pieces
        case BLACK_PAWN:
            return "BlackPawn";
        case BLACK_KNIGHT:
            return "BlackKnight";
        case BLACK_BISHOP:
            return "BlackBishop";
        case BLACK_ROOK:
            return "BlackRook";
        case BLACK_QUEEN:
            return "BlackQueen";
        case BLACK_KING:
            return "BlackKing";
    }
    return "Unknown";
}

class Board {
   public:
    Piece board[8][8];
    int enPassantTargetRow = -1;
    int enPassantTargetCol = -1;
    bool whiteCastleK; 
    bool whiteCastleQ; 
    bool blackCastleK; 
    bool blackCastleQ;

    // Constructor
    Board() { initializeBoard(); }

    void initializeBoard() {
        // First make every square EMPTY
        for (int row = 0; row < 8; row++) {
            for (int col = 0; col < 8; col++) {
                board[row][col] = EMPTY;
            }
        }

        board[0][0] = BLACK_ROOK;
        board[0][1] = BLACK_KNIGHT;
        board[0][2] = BLACK_BISHOP;
        board[0][3] = BLACK_QUEEN;
        board[0][4] = BLACK_KING;
        board[0][5] = BLACK_BISHOP;
        board[0][6] = BLACK_KNIGHT;
        board[0][7] = BLACK_ROOK;

        // Black Pawns
        for (int col = 0; col < 8; col++) {
            board[1][col] = BLACK_PAWN;
        }

        for (int col = 0; col < 8; col++) {
            board[6][col] = WHITE_PAWN;
        }

        board[7][0] = WHITE_ROOK;
        board[7][1] = WHITE_KNIGHT;
        board[7][2] = WHITE_BISHOP;
        board[7][3] = WHITE_QUEEN;
        board[7][4] = WHITE_KING;
        board[7][5] = WHITE_BISHOP;
        board[7][6] = WHITE_KNIGHT;
        board[7][7] = WHITE_ROOK;

        // Setting it true 
        whiteCastleK = true;
        whiteCastleQ = true;
        blackCastleK = true;
        blackCastleQ = true;
    }
    // Fen system

    string generateFEN(bool whiteTurn, string castlingRights = "-", string enPassant = "-",
                       int halfMove = 0, int fullMove = 1) {
        string fen = "";
        for (int row = 0; row < 8; row++) {
            int emptyCount = 0;
            for (int col = 0; col < 8; col++) {
                Piece p = board[row][col];
                if (p == EMPTY) {
                    emptyCount++;
                } else {
                    if (emptyCount > 0) {
                        fen += to_string(emptyCount);
                        emptyCount = 0;
                    }
                    switch (p) {
                        case WHITE_PAWN:
                            fen += 'P';
                            break;
                        case WHITE_KNIGHT:
                            fen += 'N';
                            break;
                        case WHITE_BISHOP:
                            fen += 'B';
                            break;
                        case WHITE_ROOK:
                            fen += 'R';
                            break;
                        case WHITE_QUEEN:
                            fen += 'Q';
                            break;
                        case WHITE_KING:
                            fen += 'K';
                            break;
                        case BLACK_PAWN:
                            fen += 'p';
                            break;
                        case BLACK_KNIGHT:
                            fen += 'n';
                            break;
                        case BLACK_BISHOP:
                            fen += 'b';
                            break;
                        case BLACK_ROOK:
                            fen += 'r';
                            break;
                        case BLACK_QUEEN:
                            fen += 'q';
                            break;
                        case BLACK_KING:
                            fen += 'k';
                            break;
                        default:
                            break;
                    }
                }
            }
            if (emptyCount > 0) {
                fen += to_string(emptyCount);
            }
            if (row < 7) fen += "/";
        }

        fen += (whiteTurn ? " w " : " b ");
        fen += castlingRights + " ";
        fen += enPassant + " ";
        fen += to_string(halfMove) + " " + to_string(fullMove);

        return fen;
    }

    // PRINT BOARD
    void printBoard() {
        cout << endl;
        for (int row = 0; row < 8; row++) {
            cout << 8 - row << "  ";
            for (int col = 0; col < 8; col++) {
                cout << left << setw(15) << pieceToName(board[row][col]);
            }
            cout << endl << endl;
        }
        cout << "   ";
        for (char col = 'a'; col <= 'h'; col++) {
            cout << left << setw(15) << col;
        }
        cout << endl;
    }
    // CHECK DETECTION LOGIC
    bool isKingInCheck(bool forWhite) {
        int kingRow = -1, kingCol = -1;
        Piece targetKing = forWhite ? WHITE_KING : BLACK_KING;

        for (int r = 0; r < 8; r++) {
            for (int c = 0; c < 8; c++) {
                if (board[r][c] == targetKing) {
                    kingRow = r;
                    kingCol = c;
                    break;
                }
            }
            if (kingRow != -1) break;
        }

        return isSquareAttacked(kingRow, kingCol, !forWhite);
    }

    bool isSquareAttacked(int row, int col, bool byWhite) {
        int knightRow[] = {-2, -2, -1, -1, 1, 1, 2, 2};
        int knightCol[] = {-1, 1, -2, 2, -2, 2, -1, 1};
        for (int i = 0; i < 8; i++) {
            int r = row + knightRow[i];
            int c = col + knightCol[i];
            if (r >= 0 && r < 8 && c >= 0 && c < 8) {
                Piece p = board[r][c];
                if (byWhite && p == WHITE_KNIGHT) return true;
                if (!byWhite && p == BLACK_KNIGHT) return true;
            }
        }

        if (byWhite) {
            if (row + 1 < 8) {
                if (col - 1 >= 0 && board[row + 1][col - 1] == WHITE_PAWN) return true;
                if (col + 1 < 8 && board[row + 1][col + 1] == WHITE_PAWN) return true;
            }
        } else {
            if (row - 1 >= 0) {
                if (col - 1 >= 0 && board[row - 1][col - 1] == BLACK_PAWN) return true;
                if (col + 1 < 8 && board[row - 1][col + 1] == BLACK_PAWN) return true;
            }
        }

        int kRow[] = {-1, -1, -1, 0, 0, 1, 1, 1};
        int kCol[] = {-1, 0, 1, -1, 1, -1, 0, 1};
        for (int i = 0; i < 8; i++) {
            int r = row + kRow[i];
            int c = col + kCol[i];
            if (r >= 0 && r < 8 && c >= 0 && c < 8) {
                Piece p = board[r][c];
                if (byWhite && p == WHITE_KING) return true;
                if (!byWhite && p == BLACK_KING) return true;
            }
        }

        int straightRow[] = {-1, 1, 0, 0};
        int straightCol[] = {0, 0, -1, 1};
        for (int i = 0; i < 4; i++) {
            int r = row + straightRow[i];
            int c = col + straightCol[i];
            while (r >= 0 && r < 8 && c >= 0 && c < 8) {
                Piece p = board[r][c];
                if (p != EMPTY) {
                    if (byWhite && (p == WHITE_ROOK || p == WHITE_QUEEN)) return true;
                    if (!byWhite && (p == BLACK_ROOK || p == BLACK_QUEEN)) return true;
                    break;
                }
                r += straightRow[i];
                c += straightCol[i];
            }
        }

        int diagRow[] = {-1, -1, 1, 1};
        int diagCol[] = {-1, 1, -1, 1};
        for (int i = 0; i < 4; i++) {
            int r = row + diagRow[i];
            int c = col + diagCol[i];
            while (r >= 0 && r < 8 && c >= 0 && c < 8) {
                Piece p = board[r][c];
                if (p != EMPTY) {
                    if (byWhite && (p == WHITE_BISHOP || p == WHITE_QUEEN)) return true;
                    if (!byWhite && (p == BLACK_BISHOP || p == BLACK_QUEEN)) return true;
                    break;
                }
                r += diagRow[i];
                c += diagCol[i];
            }
        }

        return false;
    }

void loadFromFEN(string fen) {
        for (int r = 0; r < 8; r++) {
            for (int c = 0; c < 8; c++) board[r][c] = EMPTY;
        }
        
        whiteCastleK = false; whiteCastleQ = false;
        blackCastleK = false; blackCastleQ = false;

        int row = 0, col = 0;
        int i = 0; 

        while (i < fen.length() && fen[i] != ' ') {
            char symbol = fen[i];
            if (symbol == '/') {
                row++; col = 0;
            } else if (isdigit(symbol)) {
                col += (symbol - '0');
            } else {
                switch (symbol) {
                    case 'P': board[row][col] = WHITE_PAWN; break;
                    case 'N': board[row][col] = WHITE_KNIGHT; break;
                    case 'B': board[row][col] = WHITE_BISHOP; break;
                    case 'R': board[row][col] = WHITE_ROOK; break;
                    case 'Q': board[row][col] = WHITE_QUEEN; break;
                    case 'K': board[row][col] = WHITE_KING; break;
                    case 'p': board[row][col] = BLACK_PAWN; break;
                    case 'n': board[row][col] = BLACK_KNIGHT; break;
                    case 'b': board[row][col] = BLACK_BISHOP; break;
                    case 'r': board[row][col] = BLACK_ROOK; break;
                    case 'q': board[row][col] = BLACK_QUEEN; break;
                    case 'k': board[row][col] = BLACK_KING; break;
                }
                col++;
            }
            i++;
        }
        i++; 
        while (i < fen.length() && fen[i] != ' ') i++; 
        i++; 

        while (i < fen.length() && fen[i] != ' ') {
            if (fen[i] == 'K') whiteCastleK = true;
            if (fen[i] == 'Q') whiteCastleQ = true;
            if (fen[i] == 'k') blackCastleK = true;
            if (fen[i] == 'q') blackCastleQ = true;
            i++;
        }
    }
};

// File Lists
#include "pawn_movement.cpp"
#include "rook_movement.cpp"
#include "knight_movement.cpp"
#include "bishop_movement.cpp"
#include "queen_movement.cpp"
#include "king_movement.cpp"
#include "utils.cpp"
#include "move_generation.cpp"
#include "perft.cpp"
#include "engine.cpp"

int main(){

    Board chessBoard;
    chessBoard.printBoard();

    string move;

    bool whiteTurn = true;

    while (true) {
        vector<string> allMoves = generateAllLegalMoves(chessBoard, whiteTurn);

        if (allMoves.size() == 0) {
            if (chessBoard.isKingInCheck(whiteTurn)) {
                cout << "\nCHECKMATE! " << (!whiteTurn ? "White" : "Black") << " wins!" << endl;
            } else {
                cout << "\nSTALEMATE! Game is a Draw." << endl;
            }
            break;
        }

        int depth=3;
        suggestBestMoves(chessBoard,depth,whiteTurn);

        cout << "\nEnter move or quit or perft: ";
        cin >> move;

        if (move == "quit") {
            break;
        }

        if (move == "perft") {
            int depth;
            cout << "Enter Perft depth like 1-2-3-4 : " << endl;
            cin >> depth;
            perftDivide(chessBoard, depth, whiteTurn);
            continue;
        }

        if (move.length() != 4) {
            cout << "Invalid Move" << endl;
            continue;
        }
        int fromCol = move[0] - 'a';
        int fromRow = '8' - move[1];
        if (fromRow < 0 || fromRow >= 8 || fromCol < 0 || fromCol >= 8) {
            cout << "Invalid Move" << endl;
            continue;
        }

        Piece piece = chessBoard.board[fromRow][fromCol];
        if (piece == EMPTY) {
            cout << "Invalid Move" << endl;
            continue;
        }

        if (whiteTurn) {
            if (piece != WHITE_PAWN && piece != WHITE_KNIGHT && piece != WHITE_BISHOP &&
                piece != WHITE_ROOK && piece != WHITE_QUEEN && piece != WHITE_KING) {
                cout << "Invalid Move-White turn" << endl;
                continue;
            }
        } else {
            if (piece != BLACK_PAWN && piece != BLACK_KNIGHT && piece != BLACK_BISHOP &&
                piece != BLACK_ROOK && piece != BLACK_QUEEN && piece != BLACK_KING) {
                cout << "Invalid Move- Black turn" << endl;
                continue;
            }
        }

        // BACKUP BOARD
        Board backupBoard = chessBoard;

        bool validMove = false;

        if (movePawn(chessBoard, move)) {
            validMove = true;
        } else if (moveKing(chessBoard, move)) {
            validMove = true;
        } else if (moveRook(chessBoard, move)) {
            validMove = true;
        } else if (moveKnight(chessBoard, move)) {
            validMove = true;
        } else if (moveQueen(chessBoard, move)) {
            validMove = true;
        } else if (moveBishop(chessBoard, move)) {
            validMove = true;
        }

        if (validMove) {
            if (chessBoard.isKingInCheck(whiteTurn)) {
                cout << "Invalid Move-King is in Check" << endl;
                chessBoard = backupBoard;
            } else {
                chessBoard.printBoard();
                whiteTurn = !whiteTurn;
            }
        } else {
            cout << "Invalid Move" << endl;
        }
    }
    return 0;
}