#include <gtest/gtest.h>

#include "../board_representation.cpp" 

TEST(PerftTest, StandardStartPosition) {
    Board board; 
    bool whiteTurn = true;
    
    EXPECT_EQ(perft(board, 1, whiteTurn), 20);
    EXPECT_EQ(perft(board, 2, whiteTurn), 400);
    EXPECT_EQ(perft(board, 3, whiteTurn), 8902);
}

// (Complex Engine Test) -- kiwipete
TEST(PerftTest, kiwipetefen) {
    Board board;

    board.loadFromFEN("r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1");
    bool whiteTurn = true;
    
    EXPECT_EQ(perft(board, 1, whiteTurn), 48);
    EXPECT_EQ(perft(board, 2, whiteTurn), 2039);
    EXPECT_EQ(perft(board, 3, whiteTurn), 97862);
}

//(Endgame & Pawn Pushes)
TEST(PerftTest, Position3) {
    Board board;
    board.loadFromFEN("8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8");
    bool whiteTurn = true;
    
    EXPECT_EQ(perft(board, 1, whiteTurn), 14);
    EXPECT_EQ(perft(board, 2, whiteTurn), 191);
    EXPECT_EQ(perft(board, 3, whiteTurn), 2812);
}

// Position 6 - Heavy Middlegame and Castling

TEST(PerftTest, Position6_Middlegame) {
    Board board;
    board.loadFromFEN("r4rk1/1pp1qppp/p1np1n2/2b1p1B1/2B1P1b1/P1NP1N2/1PP1QPPP/R4RK1 w - - 0 10");
    bool whiteTurn = true;
    
    EXPECT_EQ(perft(board, 1, whiteTurn), 46);
    EXPECT_EQ(perft(board, 2, whiteTurn), 2079);
    EXPECT_EQ(perft(board, 3, whiteTurn), 89890);
}

// Blocked Pawns Endgame 

TEST(PerftTest, BlockedPawns) {
    Board board;
    board.loadFromFEN("8/k7/3p4/p2P1p2/P2P1P2/8/8/K7 w - - 0 1");
    bool whiteTurn = true;
    
    EXPECT_EQ(perft(board, 1, whiteTurn), 3);
    EXPECT_EQ(perft(board, 2, whiteTurn), 15);
    EXPECT_EQ(perft(board, 3, whiteTurn), 90);
}

//  Complex Start Position (Black to Move)

TEST(PerftTest, StandardStart_BlackToMove) {
    Board board;
    board.loadFromFEN("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR b KQkq - 0 1");
    bool whiteTurn = false;
    
    EXPECT_EQ(perft(board, 1, whiteTurn), 20);
    EXPECT_EQ(perft(board, 2, whiteTurn), 400);
    EXPECT_EQ(perft(board, 3, whiteTurn), 8902);
}

//  Mirrored Kiwipete (Black to move)
TEST(PerftTest, Kiwipete_Mirrored) {
    Board board;
    board.loadFromFEN("r3k2r/pppbbppp/2n2q1P/1p2P3/3Pn3/BN2PNP1/P1PPQPB1/R3K2R b KQkq - 0 1");
    bool whiteTurn = false;
    
    EXPECT_EQ(perft(board, 1, whiteTurn), 50);
    EXPECT_EQ(perft(board, 2, whiteTurn), 2023);
    EXPECT_EQ(perft(board, 3, whiteTurn), 99924);
}

//  Two Kings Only (The Empty Board Bounds Test)

TEST(PerftTest, TwoKingsOnly) {
    Board board;
    board.loadFromFEN("8/8/8/8/8/8/8/k6K w - - 0 1");
    bool whiteTurn = true;
    EXPECT_EQ(perft(board, 1, whiteTurn), 3);
    EXPECT_EQ(perft(board, 2, whiteTurn), 9);
    EXPECT_EQ(perft(board, 3, whiteTurn), 54);
    EXPECT_EQ(perft(board, 4, whiteTurn), 324);
}
//  Stress Test (Depth 4)
TEST(PerftTest, Position3_Depth4) {
    Board board;
    board.loadFromFEN("8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1");
    bool whiteTurn = true;
    EXPECT_EQ(perft(board, 4, whiteTurn), 43238); 
}

//  Position Stress Test (Depth 4)
TEST(PerftTest, StartPosition_Depth4) {
    Board board;
    board.loadFromFEN("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
    bool whiteTurn = true;
    EXPECT_EQ(perft(board, 4, whiteTurn), 197281);
}