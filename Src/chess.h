#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <wchar.h>
#include <locale.h>
#include <time.h>
#ifndef CHESS_H
#define CHESS_H
#define Max_Moves 250
typedef unsigned long long U64;

//search for all possible moves
enum Pieces {
    Blank,
    White_Pawn,
    White_Rook,
    White_Knight,
    White_Bishop,
    White_Queen,
    White_King,
    Black_Pawn,
    Black_Rook,
    Black_Knight,
    Black_Bishop,
    Black_Queen,
    Black_King,
};

typedef struct{
U64 W_Pawn;        //bit boards for white pieces
U64 W_Knight;
U64 W_King;
U64 W_Rook;
U64 W_Bishop;
U64 W_Queen;
U64 All_Pieces; //all white pieces

U64 B_Pawn;        //bit boards for black pieces
U64 B_Knight;
U64 B_King;
U64 B_Rook;
U64 B_Bishop;
U64 B_Queen;

char isWhiteTurn;
char BKingPos;
char WKingPos;

char Castling;
char turn;    
signed char Ep;
}BitBoard;

extern char Knight_Moves[8][2];
typedef unsigned long long U64;
extern char King_Moves[8][2];

extern int rook_directions[4][2];
extern int bishop_directions[4][2];
extern int queen_directions[8][2];
typedef struct{  //move struct
    char from;      //the square the piece started on during that move               first move is always a placeholder w from holding the amount of moves
    char to;        //the square the piece is moving to during that turn
    char piece;     //the current piece being moved
    char captured; //captured = 0 if nothing was captured that turn captured = 1 if it was a piece from the other color
    char capturedSq;
    U64 *capturedPiece;     //pointer to the last piece removed for unmove
    char CastleState;
    char promotion;
    char castled;
    signed char EnPassant;
    signed char Past_Passant;
}Move;






     
float BBEval(BitBoard *bboard);
float BBAdvancedEval(BitBoard *bboard);
void SqToAlph(Move M, char *output);


#endif
