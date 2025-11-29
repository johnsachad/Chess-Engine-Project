#include "chess.h"
#ifndef MOVEGEN_H
#define MOVEGEN_H
#define MAX_MOVES 400             //constants
#define MAX_PAWN_MOVES 64
#define MAX_KNIGHT_MOVES 64
#define MAX_KING_MOVES 64
#define MAX_ROOK_MOVES 64
#define MAX_BISHOP_MOVES 64
#define MAX_QUEEN_MOVES 150



//helper functions
void captureHelper(BitBoard *bboard, U64 *Mask, Move *Current_Move);
int BBisinCheck(BitBoard *bboard);
void BBisLegal(BitBoard *bboard, Move *M, unsigned char *count);
void BBaddMov(BitBoard *bboard, Move *M);
void BBunMov(BitBoard *bboard, Move *M);
BitBoard *FenToBitBoard(char *fen);
void All_Moves(BitBoard *bboard,Move *All_P_Moves);
void PrintBitBoard(BitBoard board);
//white pieces
void WPawn_Moves(BitBoard *B, Move *All_Pawn_Moves,int *c);
void WKnight_Moves(BitBoard *B,  Move *All_Knight_Moves,int *c);
void WKing_Moves(BitBoard *B, Move *All_King_Moves,int *c);
void WRook_Moves(BitBoard *B, Move *All_Rook_Moves,int *c);
void WBishop_Moves(BitBoard *B,  Move *All_Bishop_Moves,int *c);
void WQueen_Moves(BitBoard *B,  Move *All_Queen_Moves,int *c);
//black pieces
void BPawn_Moves(BitBoard *B,  Move *All_Pawn_Moves,int *c);
void BKnight_Moves(BitBoard *B,  Move *All_Knight_Moves,int *c);
void BKing_Moves(BitBoard *B,  Move *All_King_Moves,int *c);
void BRook_Moves(BitBoard *B,  Move *All_Rook_Moves,int *c);
void BBishop_Moves(BitBoard *B,  Move *All_Bishop_Moves,int *c);
void BQueen_Moves(BitBoard *B,  Move *All_Queen_Moves,int *c);

#endif
