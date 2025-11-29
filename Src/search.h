#ifndef SEARCH_H
#define SEARCH_H
#include "chess.h"
#include "movegen.h"
Move Deep_Search(BitBoard *B,Move *M, int depth,double Time, clock_t t1); //Searches to a certain depth
float negaMax(int depth,BitBoard *B,float alpha,float beta);
Move Iterative_Search(BitBoard *B,double Time); //Searches up to a certain time + uses effecient move ordering
void Append_Move(Move *MList, Move M); //Helper function
#endif