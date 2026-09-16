#include <iostream>
#include <string>
#include <iomanip>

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


    // Constructor
    Board() {
        initializeBoard();
    }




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
    }


    // PRINT BOARD 

    void printBoard() {

        cout << endl;

        for (int row = 0; row < 8; row++) {

            cout << 8 - row << "  ";

            for (int col = 0; col < 8; col++) {

                cout << left << setw(15)
                     << pieceToName(board[row][col]);
            }

            cout << endl << endl;
        }


        cout << "   ";

        for (char col = 'a'; col <= 'h'; col++) {

            cout << left << setw(15) << col;
        }

        cout << endl;
    }
};

// File Lists
#include "pawn_movement.cpp"
#include "king_movement.cpp"
#include "rook_movement.cpp"
#include "knight_movement.cpp"
#include "queen_movement.cpp"
#include "bishop_movement.cpp"

int main(){
    Board chessBoard;
    chessBoard.printBoard();

    string move;

    while(true){

        cout<<"\nEnter move or quit: ";
        cin>>move;

        if(move=="quit"){
            break;
        }

        if(movePawn(chessBoard,move)){
            chessBoard.printBoard();
        }

        else if(moveKing(chessBoard,move)){
            chessBoard.printBoard();
        }

        else if(moveRook(chessBoard,move)){
            chessBoard.printBoard();
        }

        else if(moveKnight(chessBoard,move)){
            chessBoard.printBoard();
        }

        else if(moveQueen(chessBoard,move)){
            chessBoard.printBoard();
        }
        else if(moveBishop(chessBoard,move)){
            chessBoard.printBoard();
        }

        else{
            cout<<"Invalid Move"<<endl;
        }
    }
    return 0;
}
