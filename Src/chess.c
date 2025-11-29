
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <wchar.h>
#include <locale.h>
#include <time.h>
#include "chess.h"

char Knight_Moves[8][2] = {
        {2, 1}, {2, -1}, {-2, 1}, {-2, -1},
        {1, 2}, {1, -2}, {-1, 2}, {-1, -2}
    };

char King_Moves[8][2] = {   //row is first variable col is second
    {-1, -1}, {-1, 0}, {-1, 1},
    {0, -1}, {0,1},
    {1, -1}, {1, 0}, {1, 1}
};

int rook_directions[4][2] = {{1,0}, {0,1}, {-1,0}, {0,-1}};
int bishop_directions[4][2] = {{1,-1}, {1,1}, {-1,-1}, {-1,1}};
int queen_directions[8][2] = {{1,0}, {0,1}, {-1,0}, {0,-1},
                              {1,-1}, {1,1}, {-1,-1}, {-1,1}};




typedef enum {
    P = 0,
    N,
    B,
    R,
    Q,
    K,
    PIECE_TYPE_COUNT
} PieceType;

// Game phase
typedef enum {
    OPENING = 0,
    MIDDLEGAME,
    ENDGAME,
    PHASE_COUNT
} GamePhase;

const float pst_weights[PIECE_TYPE_COUNT] = {
        0.35f,  // PAWN: PST contributes 35% of material value
        0.25f,  // KNIGHT: 25%
        0.25f,  // BISHOP: 25%
        0.20f,  // ROOK: 20%
        0.15f,  // QUEEN: 15%
        0.40f   // KING: 40%
};

const float piece_vals[PIECE_TYPE_COUNT] = {
        1.f, //pawn
        3.f, //knight
        3.2f, //bishop
        5.f, //rook
        9.f, //queen
        100.f //king
};
// Piece-square tables
static const float piece_square_tables[PHASE_COUNT][PIECE_TYPE_COUNT][64] = {
    // OPENING phase
    {
        // PAWN (opening)
        {
             0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,
             0.50f,  0.50f,  0.50f,  0.50f,  0.50f,  0.50f,  0.50f,  0.50f,
             0.10f,  0.10f,  0.20f,  0.30f,  0.30f,  0.20f,  0.10f,  0.10f,
             0.05f,  0.05f,  0.10f,  0.25f,  0.25f,  0.10f,  0.05f,  0.05f,
             0.00f,  0.00f,  0.00f,  0.20f,  0.20f,  0.00f,  0.00f,  0.00f,
             0.05f, -0.05f, -0.10f,  0.00f,  0.00f, -0.10f, -0.05f,  0.05f,
             0.05f,  0.10f,  0.10f, -0.20f, -0.20f,  0.10f,  0.10f,  0.05f,
             0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f
        },
        // KNIGHT (opening)
        {
            -0.50f, -0.40f, -0.30f, -0.30f, -0.30f, -0.30f, -0.40f, -0.50f,
            -0.40f, -0.20f,  0.00f,  0.00f,  0.00f,  0.00f, -0.20f, -0.40f,
            -0.30f,  0.00f,  0.10f,  0.15f,  0.15f,  0.10f,  0.00f, -0.30f,
            -0.30f,  0.05f,  0.15f,  0.20f,  0.20f,  0.15f,  0.05f, -0.30f,
            -0.30f,  0.00f,  0.15f,  0.20f,  0.20f,  0.15f,  0.00f, -0.30f,
            -0.30f,  0.05f,  0.10f,  0.15f,  0.15f,  0.10f,  0.05f, -0.30f,
            -0.40f, -0.20f,  0.00f,  0.05f,  0.05f,  0.00f, -0.20f, -0.40f,
            -0.50f, -0.40f, -0.30f, -0.30f, -0.30f, -0.30f, -0.40f, -0.50f
        },
        // BISHOP (opening)
        {
            -0.20f, -0.10f, -0.10f, -0.10f, -0.10f, -0.10f, -0.10f, -0.20f,
            -0.10f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f, -0.10f,
            -0.10f,  0.00f,  0.05f,  0.10f,  0.10f,  0.05f,  0.00f, -0.10f,
            -0.10f,  0.05f,  0.05f,  0.10f,  0.10f,  0.05f,  0.05f, -0.10f,
            -0.10f,  0.00f,  0.10f,  0.10f,  0.10f,  0.10f,  0.00f, -0.10f,
            -0.10f,  0.10f,  0.10f,  0.10f,  0.10f,  0.10f,  0.10f, -0.10f,
            -0.10f,  0.05f,  0.00f,  0.00f,  0.00f,  0.00f,  0.05f, -0.10f,
            -0.20f, -0.10f, -0.10f, -0.10f, -0.10f, -0.10f, -0.10f, -0.20f
        },
        // ROOK (opening)
        {
              0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,
              0.05f,  0.10f,  0.10f,  0.10f,  0.10f,  0.10f,  0.10f,  0.05f,
             -0.05f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f, -0.05f,
             -0.05f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f, -0.05f,
             -0.05f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f, -0.05f,
             -0.05f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f, -0.05f,
             -0.05f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f, -0.05f,
              0.00f,  0.00f,  0.00f,  0.05f,  0.05f,  0.00f,  0.00f,  0.00f
        },
        // QUEEN (opening)
        {
            -0.20f, -0.10f, -0.10f, -0.05f, -0.05f, -0.10f, -0.10f, -0.20f,
            -0.10f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f, -0.10f,
            -0.10f,  0.00f,  0.05f,  0.05f,  0.05f,  0.05f,  0.00f, -0.10f,
            -0.05f,  0.00f,  0.05f,  0.05f,  0.05f,  0.05f,  0.00f, -0.05f,
             0.00f,  0.00f,  0.05f,  0.05f,  0.05f,  0.05f,  0.00f, -0.05f,
            -0.10f,  0.05f,  0.05f,  0.05f,  0.05f,  0.05f,  0.00f, -0.10f,
            -0.10f,  0.00f,  0.05f,  0.00f,  0.00f,  0.00f,  0.00f, -0.10f,
            -0.20f, -0.10f, -0.10f, -0.05f, -0.05f, -0.10f, -0.10f, -0.20f
        },
        // KING (opening)
        {
            -0.30f, -0.40f, -0.40f, -0.50f, -0.50f, -0.40f, -0.40f, -0.30f,
            -0.30f, -0.40f, -0.40f, -0.50f, -0.50f, -0.40f, -0.40f, -0.30f,
            -0.30f, -0.40f, -0.40f, -0.50f, -0.50f, -0.40f, -0.40f, -0.30f,
            -0.30f, -0.40f, -0.40f, -0.50f, -0.50f, -0.40f, -0.40f, -0.30f,
            -0.20f, -0.30f, -0.30f, -0.40f, -0.40f, -0.30f, -0.30f, -0.20f,
            -0.10f, -0.20f, -0.20f, -0.20f, -0.20f, -0.20f, -0.20f, -0.10f,
             0.20f,  0.20f,  0.00f,  0.00f,  0.00f,  0.00f,  0.20f,  0.20f,
             0.20f,  0.30f,  0.10f,  0.00f,  0.00f,  0.10f,  0.30f,  0.20f
        }
    },
    // MIDDLEGAME phase
    {
        // PAWN (middlegame)
        {
             0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,
             0.50f,  0.50f,  0.50f,  0.50f,  0.50f,  0.50f,  0.50f,  0.50f,
             0.10f,  0.10f,  0.20f,  0.30f,  0.30f,  0.20f,  0.10f,  0.10f,
             0.05f,  0.05f,  0.10f,  0.25f,  0.25f,  0.10f,  0.05f,  0.05f,
             0.00f,  0.00f,  0.00f,  0.20f,  0.20f,  0.00f,  0.00f,  0.00f,
             0.05f, -0.05f, -0.10f,  0.00f,  0.00f, -0.10f, -0.05f,  0.05f,
             0.05f,  0.10f,  0.10f, -0.20f, -0.20f,  0.10f,  0.10f,  0.05f,
             0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f
        },
        // KNIGHT (middlegame)
        {
            -0.50f, -0.40f, -0.30f, -0.30f, -0.30f, -0.30f, -0.40f, -0.50f,
            -0.40f, -0.20f,  0.00f,  0.05f,  0.05f,  0.00f, -0.20f, -0.40f,
            -0.30f,  0.05f,  0.10f,  0.15f,  0.15f,  0.10f,  0.05f, -0.30f,
            -0.30f,  0.00f,  0.15f,  0.20f,  0.20f,  0.15f,  0.00f, -0.30f,
            -0.30f,  0.05f,  0.15f,  0.20f,  0.20f,  0.15f,  0.05f, -0.30f,
            -0.30f,  0.00f,  0.10f,  0.15f,  0.15f,  0.10f,  0.00f, -0.30f,
            -0.40f, -0.20f,  0.00f,  0.00f,  0.00f,  0.00f, -0.20f, -0.40f,
            -0.50f, -0.40f, -0.30f, -0.30f, -0.30f, -0.30f, -0.40f, -0.50f
        },
        // BISHOP (middlegame)
        {
            -0.20f, -0.10f, -0.10f, -0.10f, -0.10f, -0.10f, -0.10f, -0.20f,
            -0.10f,  0.05f,  0.00f,  0.00f,  0.00f,  0.00f,  0.05f, -0.10f,
            -0.10f,  0.10f,  0.10f,  0.10f,  0.10f,  0.10f,  0.10f, -0.10f,
            -0.10f,  0.00f,  0.10f,  0.10f,  0.10f,  0.10f,  0.00f, -0.10f,
            -0.10f,  0.05f,  0.05f,  0.10f,  0.10f,  0.05f,  0.05f, -0.10f,
            -0.10f,  0.00f,  0.05f,  0.10f,  0.10f,  0.05f,  0.00f, -0.10f,
            -0.10f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f, -0.10f,
            -0.20f, -0.10f, -0.10f, -0.10f, -0.10f, -0.10f, -0.10f, -0.20f
        },
        // ROOK (middlegame)
        {
              0.05f,  0.05f,  0.05f,  0.05f,  0.05f,  0.05f,  0.05f,  0.05f,
              0.10f,  0.15f,  0.15f,  0.15f,  0.15f,  0.15f,  0.15f,  0.10f,
             -0.05f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f, -0.05f,
             -0.05f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f, -0.05f,
             -0.05f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f, -0.05f,
             -0.05f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f, -0.05f,
             -0.05f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f, -0.05f,
              0.00f,  0.00f,  0.00f,  0.10f,  0.10f,  0.00f,  0.00f,  0.00f
        },
        // QUEEN (middlegame)
        {
            -0.20f, -0.10f, -0.10f, -0.05f, -0.05f, -0.10f, -0.10f, -0.20f,
            -0.10f,  0.00f,  0.05f,  0.00f,  0.00f,  0.00f,  0.00f, -0.10f,
            -0.10f,  0.05f,  0.05f,  0.05f,  0.05f,  0.05f,  0.00f, -0.10f,
              0.00f,  0.00f,  0.05f,  0.05f,  0.05f,  0.05f,  0.00f, -0.05f,
             -0.05f,  0.00f,  0.05f,  0.05f,  0.05f,  0.05f,  0.00f, -0.05f,
            -0.10f,  0.00f,  0.05f,  0.05f,  0.05f,  0.05f,  0.00f, -0.10f,
            -0.10f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f, -0.10f,
            -0.20f, -0.10f, -0.10f, -0.05f, -0.05f, -0.10f, -0.10f, -0.20f
        },
        // KING (middlegame)
        {
            -0.30f, -0.40f, -0.40f, -0.50f, -0.50f, -0.40f, -0.40f, -0.30f,
            -0.30f, -0.40f, -0.40f, -0.50f, -0.50f, -0.40f, -0.40f, -0.30f,
            -0.30f, -0.40f, -0.40f, -0.50f, -0.50f, -0.40f, -0.40f, -0.30f,
            -0.30f, -0.40f, -0.40f, -0.50f, -0.50f, -0.40f, -0.40f, -0.30f,
            -0.20f, -0.30f, -0.30f, -0.40f, -0.40f, -0.30f, -0.30f, -0.20f,
            -0.10f, -0.20f, -0.20f, -0.20f, -0.20f, -0.20f, -0.20f, -0.10f,
             0.20f,  0.20f,  0.00f,  0.00f,  0.00f,  0.00f,  0.20f,  0.20f,
             0.20f,  0.30f,  0.10f,  0.00f,  0.00f,  0.10f,  0.30f,  0.20f
        }
    },
    // ENDGAME phase
    {
        // PAWN (endgame)
        {
             0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,
             0.80f,  0.80f,  0.80f,  0.80f,  0.80f,  0.80f,  0.80f,  0.80f,
             0.50f,  0.50f,  0.50f,  0.50f,  0.50f,  0.50f,  0.50f,  0.50f,
             0.30f,  0.30f,  0.30f,  0.30f,  0.30f,  0.30f,  0.30f,  0.30f,
             0.20f,  0.20f,  0.20f,  0.20f,  0.20f,  0.20f,  0.20f,  0.20f,
             0.10f,  0.10f,  0.10f,  0.10f,  0.10f,  0.10f,  0.10f,  0.10f,
             0.10f,  0.10f,  0.10f,  0.10f,  0.10f,  0.10f,  0.10f,  0.10f,
             0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f
        },
        // KNIGHT (endgame)
        {
            -0.50f, -0.40f, -0.30f, -0.30f, -0.30f, -0.30f, -0.40f, -0.50f,
            -0.40f, -0.20f,  0.00f,  0.00f,  0.00f,  0.00f, -0.20f, -0.40f,
            -0.30f,  0.00f,  0.10f,  0.15f,  0.15f,  0.10f,  0.00f, -0.30f,
            -0.30f,  0.05f,  0.15f,  0.20f,  0.20f,  0.15f,  0.05f, -0.30f,
            -0.30f,  0.00f,  0.15f,  0.20f,  0.20f,  0.15f,  0.00f, -0.30f,
            -0.30f,  0.05f,  0.10f,  0.15f,  0.15f,  0.10f,  0.05f, -0.30f,
            -0.40f, -0.20f,  0.00f,  0.05f,  0.05f,  0.00f, -0.20f, -0.40f,
            -0.50f, -0.40f, -0.30f, -0.30f, -0.30f, -0.30f, -0.40f, -0.50f
        },
        // BISHOP (endgame)
        {
            -0.20f, -0.10f, -0.10f, -0.10f, -0.10f, -0.10f, -0.10f, -0.20f,
            -0.10f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f, -0.10f,
            -0.10f,  0.00f,  0.05f,  0.10f,  0.10f,  0.05f,  0.00f, -0.10f,
            -0.10f,  0.05f,  0.05f,  0.10f,  0.10f,  0.05f,  0.05f, -0.10f,
            -0.10f,  0.00f,  0.10f,  0.10f,  0.10f,  0.10f,  0.00f, -0.10f,
            -0.10f,  0.10f,  0.10f,  0.10f,  0.10f,  0.10f,  0.10f, -0.10f,
            -0.10f,  0.05f,  0.00f,  0.00f,  0.00f,  0.00f,  0.05f, -0.10f,
            -0.20f, -0.10f, -0.10f, -0.10f, -0.10f, -0.10f, -0.10f, -0.20f
        },
        // ROOK (endgame)
        {
             0.10f,  0.10f,  0.10f,  0.10f,  0.10f,  0.10f,  0.10f,  0.10f,
             0.15f,  0.20f,  0.20f,  0.20f,  0.20f,  0.20f,  0.20f,  0.15f,
             -0.05f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f, -0.05f,
             -0.05f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f, -0.05f,
             -0.05f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f, -0.05f,
             -0.05f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f, -0.05f,
             -0.05f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f, -0.05f,
              0.00f,  0.00f,  0.00f,  0.15f,  0.15f,  0.00f,  0.00f,  0.00f
        },
        // QUEEN (endgame)
        {
            -0.20f, -0.10f, -0.10f, -0.05f, -0.05f, -0.10f, -0.10f, -0.20f,
            -0.10f,  0.00f,  0.05f,  0.00f,  0.00f,  0.05f,  0.00f, -0.10f,
            -0.10f,  0.05f,  0.05f,  0.05f,  0.05f,  0.05f,  0.05f, -0.10f,
              0.00f,  0.00f,  0.05f,  0.05f,  0.05f,  0.05f,  0.00f,  0.00f,
             -0.05f,  0.00f,  0.05f,  0.05f,  0.05f,  0.05f,  0.00f, -0.05f,
            -0.10f,  0.00f,  0.05f,  0.05f,  0.05f,  0.05f,  0.00f, -0.10f,
            -0.10f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f,  0.00f, -0.10f,
            -0.20f, -0.10f, -0.10f, -0.05f, -0.05f, -0.10f, -0.10f, -0.20f
        },
        // KING (endgame)
        {
            -0.50f, -0.40f, -0.30f, -0.20f, -0.20f, -0.30f, -0.40f, -0.50f,
            -0.30f, -0.20f, -0.10f,  0.00f,  0.00f, -0.10f, -0.20f, -0.30f,
            -0.30f, -0.10f,  0.20f,  0.30f,  0.30f,  0.20f, -0.10f, -0.30f,
            -0.30f, -0.10f,  0.30f,  0.40f,  0.40f,  0.30f, -0.10f, -0.30f,
            -0.30f, -0.10f,  0.30f,  0.40f,  0.40f,  0.30f, -0.10f, -0.30f,
            -0.30f, -0.10f,  0.20f,  0.30f,  0.30f,  0.20f, -0.10f, -0.30f,
            -0.30f, -0.30f,  0.00f,  0.00f,  0.00f,  0.00f, -0.30f, -0.30f,
            -0.50f, -0.30f, -0.30f, -0.30f, -0.30f, -0.30f, -0.30f, -0.50f
        }
    }
};



float BBEval(BitBoard *bboard){ //Basic material eval of board
    float WhiteVal=0;
    float BlackVal=0;
    U64 Mask;
    for(int i=0;i<64;i++){
        Mask = 1ULL<<i;
        if(Mask & bboard->W_Pawn){WhiteVal+=1.f;}
        else if(Mask & bboard->W_Bishop){WhiteVal+=3.f;}
        else if(Mask & bboard->W_King){WhiteVal+=100.f;}
        else if(Mask & bboard->W_Knight){WhiteVal+=3.f;}
        else if(Mask & bboard->W_Queen){WhiteVal+=9.f;}
        else if(Mask & bboard->W_Rook){WhiteVal+=5.f;}

        else if(Mask & bboard->B_Pawn){BlackVal+=1.f;}
        else if(Mask & bboard->B_Bishop){BlackVal+=3.f;}
        else if(Mask & bboard->B_King){BlackVal+=100.f;}
        else if(Mask & bboard->B_Knight){BlackVal+=3.f;}
        else if(Mask & bboard->B_Queen){BlackVal+=9.f;}
        else if(Mask & bboard->B_Rook){BlackVal+=5.f;}
    }
    if(bboard->isWhiteTurn){return WhiteVal;}
    else{return BlackVal;}
}

float BBAdvancedEval(BitBoard *bboard){ //Advanced Eval -- uses material score and positional score
    float MaterialScore=BBEval(bboard);
    char gamePhase;
    if(MaterialScore<140 && MaterialScore>125){gamePhase=OPENING;}
    else if(MaterialScore<125 && MaterialScore>110){gamePhase=MIDDLEGAME;}
    else{gamePhase=ENDGAME;}
    float CombinedVal=0.f;
    float WhiteSqVal=0.f;
    float BlackSqVal=0.f;
    float WVal=0.f;
    float BVal=0.f;
    U64 Mask;
    for(int i=0;i<64;i++){
        Mask = 1ULL<<i; //Mask for current square
        //White pieces
        if(Mask & bboard->W_Pawn){WhiteSqVal+=(piece_square_tables[gamePhase][P][i] * (pst_weights[R]*piece_vals[P]));WVal+=piece_vals[P];}
        else if(Mask & bboard->W_Bishop){WhiteSqVal+=(piece_square_tables[gamePhase][B][i] * (pst_weights[B]*piece_vals[B]));WVal+=piece_vals[B];}
        else if(Mask & bboard->W_King){WhiteSqVal+=(piece_square_tables[gamePhase][K][i] * (pst_weights[K]*piece_vals[K]));WVal+=piece_vals[K];}
        else if(Mask & bboard->W_Knight){WhiteSqVal+=(piece_square_tables[gamePhase][N][i] * (pst_weights[N]*piece_vals[N]));WVal+=piece_vals[N];}
        else if(Mask & bboard->W_Queen){WhiteSqVal+=(piece_square_tables[gamePhase][Q][i] * (pst_weights[Q]*piece_vals[Q]));WVal+=piece_vals[Q];}
        else if(Mask & bboard->W_Rook){WhiteSqVal+= (piece_square_tables[gamePhase][R][i] * (pst_weights[R]*piece_vals[R]));WVal+=piece_vals[R];}
        //Black pieces
        else if(Mask & bboard->B_Pawn){BlackSqVal+=(piece_square_tables[gamePhase][P][63-i] * (pst_weights[P]*piece_vals[P]));BVal+=piece_vals[P];}
        else if(Mask & bboard->B_Bishop){BlackSqVal+=(piece_square_tables[gamePhase][B][63-i] * (pst_weights[B]*piece_vals[B]));BVal+=piece_vals[B];}
        else if(Mask & bboard->B_King){BlackSqVal+=(piece_square_tables[gamePhase][K][63-i] * (pst_weights[K]*piece_vals[K]));BVal+=piece_vals[K];}
        else if(Mask & bboard->B_Knight){BlackSqVal+=(piece_square_tables[gamePhase][N][63-i] * (pst_weights[N]*piece_vals[N]));BVal+=piece_vals[N];}
        else if(Mask & bboard->B_Queen){BlackSqVal+=(piece_square_tables[gamePhase][Q][63-i] * (pst_weights[Q]*piece_vals[Q]));BVal+=piece_vals[Q];}
        else if(Mask & bboard->B_Rook){BlackSqVal+=(piece_square_tables[gamePhase][R][63-i] * (pst_weights[R]*piece_vals[R]));BVal+=piece_vals[R];}
        if(bboard->isWhiteTurn){
            CombinedVal = (WVal + WhiteSqVal) - (BVal + BlackSqVal);
        }
        else{
            CombinedVal = (BVal + BlackSqVal) - (WVal + WhiteSqVal);
        }
    }
    return CombinedVal;

}

void SqToAlph(Move M, char *output){ //helper function
    int square=M.from;
    
    if (square < 0 || square > 63) {
        output[0] = '\0'; // Invalid square
        return;
    }
    
    int file = square % 8;  // 0-7 (a-h)
    int rank = square / 8 + 1;  // 1-8
    
    output[0] = 'a' + file;
    output[1] = '0' + rank;
    square=M.to;
    file = square % 8;  // 0-7 (a-h)
    rank = square / 8 + 1;  // 1-8
    output[2] = 'a' + file;
    output[3] = '0' + rank;
    output[4] = '\0'; // Null terminator
}



