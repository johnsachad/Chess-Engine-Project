#include "search.h"
#include <float.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <wchar.h>
#include <locale.h>
#include <time.h>
#include <string.h>
int Global_Nodes=0; //Amount of nodes searched
float negaMax(int depth, BitBoard *B, float alpha, float beta){ //Basic NegaMax function
    Move M[Max_Moves];
    All_Moves(B, M);      //updates the moves
    if ( depth == 0 ) {
            return BBAdvancedEval(B);         
    }
    float max = -__FLT_MAX__;
    int c=0; //count
    float score; 
    Global_Nodes++;
    while(M[c].piece!=100){      
        BBaddMov(B, &M[c]);
        score = -negaMax(depth - 1, B, -beta, -alpha);
        BBunMov(B, &M[c]);
        if(score>=beta){return score;} //beta pruned
        if( score > max ){
            max = score;
            if(max>alpha){alpha=score;}
        }
            c++;
    }
    return max;
}

Move Deep_Search(BitBoard *B,Move *M, int depth,double Time, clock_t t1) {
    clock_t t2;
    float alpha = -__FLT_MAX__;
    float beta = __FLT_MAX__;
    All_Moves(B, M);
    if(M[0].piece==100){Move BlankMove;BlankMove.piece=100;return BlankMove;}
    int c=0; //count variable
    float score=-__FLT_MAX__;
    float NegScore;
    int bestMove=0;
    Move Best;
    Move Buffer;
    float FBuf;
    float scores[Max_Moves]; //move ordering
    
    while(M[c].piece!=100){
        t2=clock();
        if((double)(t2 - t1) / CLOCKS_PER_SEC >Time){return M[bestMove];break;}
        BBaddMov(B,&M[c]);
        NegScore = -negaMax(depth-1, B, -beta, -alpha);
        scores[c]=NegScore;
        BBunMov(B,&M[c]);
        if(NegScore>score){score=NegScore;bestMove=c;}
        if(score>alpha){alpha=score;}
        c++;
    }

    //Organizes moves by score to effeciently beta prune
    for (int i = 0; i < c - 1; i++) {
        for (int j = 0; j < c - i - 1; j++) {
            if (scores[j] < scores[j + 1]) {  // Compare for descending order
                // Swap the elements
                FBuf=scores[j];
                Buffer=M[j];

                scores[j] = scores[j+1];
                M[j] = M[j+1];

                scores[j+1]=FBuf;
                M[j+1]=Buffer;
            }
        }
    }
    double time_spent = (double)(t2 - t1) / CLOCKS_PER_SEC;
    Best = M[bestMove];   //sets Best so M can be freed
    return Best;
}

Move Iterative_Search(BitBoard *B,double Time){
    clock_t t1=clock();
    clock_t t2=clock();
    Move M[Max_Moves];
    Move Best;
    BitBoard Bcopy=*B;
    All_Moves(B, M);
    if(M[0].piece==100){Move BlankMove;BlankMove.piece=100;return BlankMove;}
    int c=0; //count variable
    int ply=1;
    double time_spent = (double)(t2 - t1) / CLOCKS_PER_SEC;
    
    while(time_spent<Time){
        Best = Deep_Search(B, M, ply,Time, t1);
        *B=Bcopy; //Sets to copy of bitboard after each search
        Append_Move(M, Best);
        t2=clock();
        time_spent = (double)(t2 - t1) / CLOCKS_PER_SEC;
        ply++;
    }
    printf("info depth %d time %f nodes %lu score %f nps %f \n", ply, time_spent,Global_Nodes,BBAdvancedEval(B), Global_Nodes/time_spent);
    return Best;
}

void Append_Move(Move *MList, Move M){ //Add move to list helper function
    int count=0;
    // Find the move or reach end of list (with bounds check)
    while(count < 350 && MList[count].piece != 100){
        if(MList[count].captured == M.captured && MList[count].from == M.from && 
           MList[count].to == M.to && MList[count].piece == M.piece){
            break; // Found the move
        }
        count++;
    }
    // Shift moves to make room at the front
    for(int i=count;i>0;i--){
        MList[i]=MList[i-1];
    }
    MList[0]=M;
}



