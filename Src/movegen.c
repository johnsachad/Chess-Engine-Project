#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "chess.h"
#include "movegen.h"



BitBoard *FenToBitBoard(char *fen) { //converts Fen to a valid bitboard
    BitBoard *b = (BitBoard *)malloc(sizeof(BitBoard));
    if (b == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    
    // Initialize all fields to 0
    memset(b, 0, sizeof(BitBoard));
    
    b->isWhiteTurn = 1;
    b->Ep=-1;
    b->Castling = 0;
    b->WKingPos = -1;
    b->BKingPos = -1;
    b->turn=0;
    int rank = 7;  // FEN starts from rank 8 (top of board)
    int file = 0;
    int index = 0;
    
    // 1. Parse piece placement
    while (fen[index] != ' ' && fen[index] != '\0') {
        char c = fen[index];
        
        if (c == '/') {
            // Move to next rank (going down the board)
            rank--;
            file = 0;
        }
        else if (isdigit(c)) {
            // Skip empty squares
            int empty = c - '0';
            file += empty;
        }
        else {
            // Place a piece - convert to the correct square index
            int square = rank * 8 + file;
            U64 mask = 1ULL << square;
            
            switch (c) {
                case 'P': b->W_Pawn |= mask; break;
                case 'N': b->W_Knight |= mask; break;
                case 'B': b->W_Bishop |= mask; break;
                case 'R': b->W_Rook |= mask; break;
                case 'Q': b->W_Queen |= mask; break;
                case 'K': b->W_King |= mask; b->WKingPos = square; break;
                case 'p': b->B_Pawn |= mask; break;
                case 'n': b->B_Knight |= mask; break;
                case 'b': b->B_Bishop |= mask; break;
                case 'r': b->B_Rook |= mask; break;
                case 'q': b->B_Queen |= mask; break;
                case 'k': b->B_King |= mask; b->BKingPos = square;break;
                default: break;
            }
            file++;
        }
        index++;
    }

    // Skip to next part
    while (fen[index] == ' ') index++;
    
    // 2. Parse active color
    if (fen[index] == 'w') {
        b->isWhiteTurn = 1;
    } else if (fen[index] == 'b') {
        b->isWhiteTurn = 0;
    }
    index++;
    
    // Skip to next part
    while (fen[index] == ' ') index++;
    
    // 3. Parse castling rights
    b->Castling = 0;
    if (fen[index] != '-') {
        while (fen[index] != ' ' && fen[index] != '\0') {
            switch (fen[index]) {
                case 'K': b->Castling |= 1; break;  //white kingside castle
                case 'Q': b->Castling |= 2; break;  //white Queenside
                case 'k': b->Castling |= 4; break;  //black kingside
                case 'q': b->Castling |= 8; break;  //black queenside
                default: break;
            }
            index++;
        }
    } else {
        index++;
    }
    
    // Skip to next part
    while (fen[index] == ' ') index++;
    
    // 4. Parse en passant target square
    if (fen[index] != '-') {
        char fileChar = fen[index];
        char rankChar = fen[index + 1];
        if (fileChar >= 'a' && fileChar <= 'h' && rankChar >= '1' && rankChar <= '8') {
            int epFile = fileChar - 'a';
            int epRank = rankChar - '1';
            
            b->Ep = epRank * 8 + epFile;
            
            
        }
        index += 2;
    } else {
        b->Ep = -1;
        index++;
    }
    
    
    // Calculate All_Pieces
    b->All_Pieces = b->B_Bishop | b->B_King | b->B_Knight | b->B_Pawn | 
                    b->B_Queen | b->B_Rook | b->W_Bishop | b->W_King | 
                    b->W_Knight | b->W_Pawn | b->W_Queen | b->W_Rook;
    
    return b;
}



















void WPawn_Moves(BitBoard *B, Move *All_Pawn_Moves,int *c){ //White Pawn
    if (All_Pawn_Moves == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }


    unsigned char moves_made=*c;
    U64 Mask=0;
    char row;
    char col;
    U64 Black_Pieces = B->B_Bishop | B->B_King | B->B_Knight | B->B_Pawn | B->B_Queen | B->B_Rook;
    for(int i=0;i<64;i++){
        Mask = 1ULL<<i;      //sets the i bit to 1
        if(Mask & B->W_Pawn){     //ands the mask and pawn bitboard to see if output is >1 or <1
            row = i / 8;
            col = i % 8;
            All_Pawn_Moves[moves_made].promotion=0;
            All_Pawn_Moves[moves_made].EnPassant=-1;
            if(i<56){
                Mask = 1ULL << (i+8);
                if((Mask & B->All_Pieces)==0){               
                    All_Pawn_Moves[moves_made].from=i;
                    All_Pawn_Moves[moves_made].to=i+8;
                    All_Pawn_Moves[moves_made].piece=White_Pawn;
                    All_Pawn_Moves[moves_made].capturedPiece=NULL;
                    All_Pawn_Moves[moves_made].captured=0;
                    BBisLegal(B,&All_Pawn_Moves[moves_made],&moves_made); //checks legality and wipes if not
                    moves_made++;
                    if(row>6){
                        All_Pawn_Moves[moves_made].to=i+8;
                        All_Pawn_Moves[moves_made].captured=0;
                        All_Pawn_Moves[moves_made].promotion=1;
                        Mask = 1ULL << (i);    //hack to promote
                        captureHelper(B, &Mask, &All_Pawn_Moves[moves_made]);
                        All_Pawn_Moves[moves_made].piece=White_Queen;
                        All_Pawn_Moves[moves_made].from=65; //set to 65 so no error when switching bit
                        moves_made++;
                    }
                    
                    
                    
                } //not a piece in the row above pawn
            }

            if(i/8==1){      //6th row of board for pawns to double move
                Mask = 1ULL << (i+16);
                if((Mask & B->All_Pieces)==0){
                    All_Pawn_Moves[moves_made].from=i;
                    All_Pawn_Moves[moves_made].to=i+16;
                    All_Pawn_Moves[moves_made].piece=White_Pawn;
                    All_Pawn_Moves[moves_made].captured=0;
                    if(col==4){ //5th column
                    All_Pawn_Moves[moves_made].EnPassant=i+8;}
                    BBisLegal(B,&All_Pawn_Moves[moves_made], &moves_made); //checks legality and wipes if not
                    moves_made++;
                    
                } //not a piece in the row above pawn

            }//Atack Moves
            if(col>0 && i<55){     //right diagonal
                Mask = 1ULL << (i+9);
                if(Mask & Black_Pieces){
                    All_Pawn_Moves[moves_made].from=i;
                    All_Pawn_Moves[moves_made].to=i+9;
                    All_Pawn_Moves[moves_made].piece=White_Pawn;
                    All_Pawn_Moves[moves_made].captured=1;
                    All_Pawn_Moves[moves_made].capturedSq=i+9;
                    captureHelper(B, &Mask, &All_Pawn_Moves[moves_made]);
                    BBisLegal(B, &All_Pawn_Moves[moves_made], &moves_made); //checks legality and wipes if not
                    moves_made++;
                } //not a piece in the row above pawn
            }
            

            if(col<7 && i<57){     //left diagonal
                Mask = 1ULL << (i+7);
                if(Mask & Black_Pieces){
                    All_Pawn_Moves[moves_made].from=i;
                    All_Pawn_Moves[moves_made].to=i+7;
                    All_Pawn_Moves[moves_made].piece=White_Pawn;
                    All_Pawn_Moves[moves_made].captured=1;
                    All_Pawn_Moves[moves_made].capturedSq=i+7;
                    captureHelper(B, &Mask, &All_Pawn_Moves[moves_made]);
                    BBisLegal(B, &All_Pawn_Moves[moves_made], &moves_made); //checks legality and wipes if not
                    moves_made++;
                } //not a piece in the row above pawn
            }



            Mask = 1ULL << (i-1);
            if(B->Ep!=-1 && i+7==B->Ep && !(Mask & B->All_Pieces)){ //white en passant from the right
                    All_Pawn_Moves[moves_made].from=i;
                    All_Pawn_Moves[moves_made].to=i+7;
                    All_Pawn_Moves[moves_made].piece=White_Pawn;
                    All_Pawn_Moves[moves_made].captured=1; //sets captured to en passant square
                    All_Pawn_Moves[moves_made].capturedSq=i-1;
                    Mask = 1ULL << (i-1); //set right mask for en passant
                    captureHelper(B, &Mask, &All_Pawn_Moves[moves_made]);
                    BBisLegal(B, &All_Pawn_Moves[moves_made], &moves_made); //checks legality and wipes if not
                    moves_made++;
                    
            }
            Mask = 1ULL << (i+1);
            if(B->Ep!=-1 && i+9==B->Ep && !(Mask & B->All_Pieces)){ //white en passant from the left
                All_Pawn_Moves[moves_made].from=i;
                    All_Pawn_Moves[moves_made].to=i+9;
                    All_Pawn_Moves[moves_made].piece=White_Pawn;
                    All_Pawn_Moves[moves_made].captured=1; //sets captured to en passant square
                    All_Pawn_Moves[moves_made].capturedSq=i+1;
                    Mask = 1ULL << (i+1); //set left mask for en passant
                    captureHelper(B, &Mask, &All_Pawn_Moves[moves_made]);
                    BBisLegal(B, &All_Pawn_Moves[moves_made], &moves_made); //checks legality and wipes if not
                    moves_made++;
            }

            


        }
    }
    
    *c=moves_made;
}

void WKnight_Moves(BitBoard *B,  Move *All_Knight_Moves,int *c){
    if (All_Knight_Moves == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }


    unsigned char moves_made=*c;
    U64 Mask=0;
    char row;
    char col;
    
    U64 Black_Pieces = B->B_Bishop | B->B_King | B->B_Knight | B->B_Pawn | B->B_Queen | B->B_Rook;
    U64 White_Pieces = B->W_Bishop | B->W_King | B->W_Knight | B->W_Pawn | B->W_Queen | B->W_Rook;
    for(int sq=0;sq<64;sq++){
        Mask = 1ULL << sq;
        row = sq/8;
        col = sq%8;
        if(Mask & B->W_Knight){
        for(int i = 0; i < 8; i++) { //Checks all 8 knight moves
                    All_Knight_Moves[moves_made].capturedPiece=NULL;
                    int nr = row + Knight_Moves[i][0];
                    int nc = col + Knight_Moves[i][1];
                    if(nr >= 0 && nr < 8 && nc >= 0 && nc < 8) { //basic bounds test
                        Mask = 1ULL << (nr * 8 + nc);
                        if((Mask & White_Pieces) == 0) {
                            All_Knight_Moves[moves_made].from = sq;
                            All_Knight_Moves[moves_made].to = nr*8 + nc;
                            All_Knight_Moves[moves_made].piece = White_Knight;
                            All_Knight_Moves[moves_made].captured = (Mask & Black_Pieces) ? 1 : 0;
                            if(All_Knight_Moves[moves_made].captured==1){captureHelper(B, &Mask, &All_Knight_Moves[moves_made]);}
                            All_Knight_Moves[moves_made].capturedSq = (Mask & Black_Pieces) ? nr*8+nc : 0;
                            BBisLegal(B, &All_Knight_Moves[moves_made], &moves_made); //checks legality and wipes if not
                            moves_made++;
                            
                        }
                    }
                }
            }
        }
         
    
*c=moves_made; //counter of how many moves were made
}




void WKing_Moves(BitBoard *B, Move *All_King_Moves,int *c){
    if (All_King_Moves == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }


    unsigned char moves_made=*c;
    U64 Mask=0;
    char row;
    char col;
    
    U64 Black_Pieces = B->B_Bishop | B->B_King | B->B_Knight | B->B_Pawn | B->B_Queen | B->B_Rook;
    U64 White_Pieces = B->W_Bishop | B->W_King | B->W_Knight | B->W_Pawn | B->W_Queen | B->W_Rook;
    for(int sq=0;sq<64;sq++){
        Mask = 1ULL << sq;
        row = sq/8;
        col = sq%8;
        if(Mask & B->W_King){
        for(int i = 0; i < 8; i++) {
            All_King_Moves[moves_made].capturedPiece=NULL;
                    int nr = row + King_Moves[i][0];
                    int nc = col + King_Moves[i][1];
                    if(nr >= 0 && nr < 8 && nc >= 0 && nc < 8) {
                        
                        Mask = 1ULL << (nr * 8 + nc);
                        if((Mask & White_Pieces) == 0) {
                            All_King_Moves[moves_made].from = sq;
                            All_King_Moves[moves_made].to = nr*8 + nc;
                            All_King_Moves[moves_made].piece = White_King;
                            All_King_Moves[moves_made].captured = (Mask & Black_Pieces) ? 1 : 0;
                            if(All_King_Moves[moves_made].captured==1){captureHelper(B, &Mask, &All_King_Moves[moves_made]);}
                            All_King_Moves[moves_made].capturedSq = (Mask & Black_Pieces) ? nr*8+nc : 0;
                           BBisLegal(B, &All_King_Moves[moves_made], &moves_made); //checks legality and wipes if not
                            moves_made++;
                            
                        }
                    }
                }

                //castling  checks if board castling is one and if the two squares up are empty
                if((B->Castling & 4) && !(BBisinCheck(B)) && !(((1ULL << sq+1) & B->All_Pieces) || ((1ULL << sq+2) & B->All_Pieces))){ //kingside
                            All_King_Moves[moves_made].from = sq;
                            All_King_Moves[moves_made].to = sq+1;
                            All_King_Moves[moves_made].piece = White_King;
                            All_King_Moves[moves_made].captured = 0;
                            All_King_Moves[moves_made].castled=1;
                            BBisLegal(B,&All_King_Moves[moves_made],0);
                            All_King_Moves[moves_made].to+=1;
                            BBisLegal(B,&All_King_Moves[moves_made],0);
                            if(All_King_Moves[moves_made].piece==0){moves_made--;}
                            moves_made++;
                            
                }
                if((B->Castling & 8) && !(BBisinCheck(B)) && !(((1ULL << sq-1) & B->All_Pieces) || ((1ULL << sq-2) & B->All_Pieces) || ((1ULL << sq-3) & B->All_Pieces))){ //queenside
                            All_King_Moves[moves_made].from = sq;
                            All_King_Moves[moves_made].to = sq-1;
                            All_King_Moves[moves_made].piece = White_King;
                            All_King_Moves[moves_made].captured = 0;
                            All_King_Moves[moves_made].castled=1;                            
                            BBisLegal(B,&All_King_Moves[moves_made],0);
                            All_King_Moves[moves_made].to-=1;
                            BBisLegal(B,&All_King_Moves[moves_made],0);
                            if(All_King_Moves[moves_made].piece==0){moves_made--;}
                            moves_made++;
                }
            }
        }
         
    *c=moves_made;

}

void WRook_Moves(BitBoard *B, Move *All_Rook_Moves,int *c){
    if (All_Rook_Moves == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }


    unsigned char moves_made=*c;
    U64 Mask=0;
    char row;
    char col;
    
    U64 Black_Pieces = B->B_Bishop | B->B_King | B->B_Knight | B->B_Pawn | B->B_Queen | B->B_Rook;
    U64 White_Pieces = B->W_Bishop | B->W_King | B->W_Knight | B->W_Pawn | B->W_Queen | B->W_Rook;
    for(int sq=0;sq<64;sq++){
        Mask = 1ULL << sq;
        row = sq/8;
        col = sq%8;
        if(Mask & B->W_Rook){
        for(int dir = 0; dir < 4; dir++) {
                    int nr = row + rook_directions[dir][0];
                    int nc = col + rook_directions[dir][1];
                    
                    while(nr >= 0 && nr < 8 && nc >= 0 && nc < 8) {
                        All_Rook_Moves[moves_made].capturedPiece=NULL;
                        Mask = 1ULL << (nr*8 + nc);
                        // Corrected friendly piece check:
                        if((Mask & White_Pieces) == 0){
                        
                        All_Rook_Moves[moves_made].from = sq;
                        All_Rook_Moves[moves_made].to = nr*8 + nc;
                        All_Rook_Moves[moves_made].piece = White_Rook;
                        All_Rook_Moves[moves_made].captured = (Mask & Black_Pieces) ? 1 : 0;
                        if(All_Rook_Moves[moves_made].captured==1){captureHelper(B, &Mask,&All_Rook_Moves[moves_made]);}
                        All_Rook_Moves[moves_made].capturedSq = (Mask & Black_Pieces) ? nr*8+nc : 0;
                        BBisLegal(B, &All_Rook_Moves[moves_made], &moves_made); //checks legality and wipes if not
                        moves_made++;
                        
                        nr += rook_directions[dir][0];
                        nc += rook_directions[dir][1];
                        if(Mask & Black_Pieces){break;} //capture move
                    }
                        else{break;}
                        
                        
                    }
            }
        }
    }
         
    *c=moves_made;

}


void WBishop_Moves(BitBoard *B,  Move *All_Bishop_Moves,int *c){
    if (All_Bishop_Moves == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }


    unsigned char moves_made=*c;
    U64 Mask=0;
    char row;
    char col;
    
    U64 Black_Pieces = B->B_Bishop | B->B_King | B->B_Knight | B->B_Pawn | B->B_Queen | B->B_Rook;
    U64 White_Pieces = B->W_Bishop | B->W_King | B->W_Knight | B->W_Pawn | B->W_Queen | B->W_Rook;
    for(int sq=0;sq<64;sq++){
        Mask = 1ULL << sq;
        row = sq/8;
        col = sq%8;
        if(Mask & B->W_Bishop){
        for(int dir = 0; dir < 4; dir++) {
                    int nr = row + bishop_directions[dir][0];
                    int nc = col + bishop_directions[dir][1];
                    
                    while(nr >= 0 && nr < 8 && nc >= 0 && nc < 8) {
                        All_Bishop_Moves[moves_made].capturedPiece=NULL;
                        Mask = 1ULL << (nr*8 + nc);
                        // Corrected friendly piece check:
                        if((Mask & White_Pieces) == 0){
                        
                        All_Bishop_Moves[moves_made].from = sq;
                        All_Bishop_Moves[moves_made].to = nr*8 + nc;
                        All_Bishop_Moves[moves_made].piece = White_Bishop;
                        All_Bishop_Moves[moves_made].captured = (Mask & Black_Pieces) ? 1 : 0;
                        if(All_Bishop_Moves[moves_made].captured==1){captureHelper(B, &Mask,&All_Bishop_Moves[moves_made]);}
                        All_Bishop_Moves[moves_made].capturedSq = (Mask & Black_Pieces) ? nr*8+nc : 0;
                        BBisLegal(B, &All_Bishop_Moves[moves_made], &moves_made); //checks legality and wipes if not
                        moves_made++;
                        
                        nr += bishop_directions[dir][0];
                        nc += bishop_directions[dir][1];
                        if(Mask & Black_Pieces){break;} //capture move
                    }
                        else{break;}
                        
                        
                    }
            }
        }
    }
         
    *c=moves_made;

}


void WQueen_Moves(BitBoard *B,  Move *All_Queen_Moves,int *c){
    if (All_Queen_Moves == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }


    unsigned char moves_made=*c;
    U64 Mask=0;
    char row;
    char col;
    
   U64 Black_Pieces = B->B_Bishop | B->B_King | B->B_Knight | B->B_Pawn | B->B_Queen | B->B_Rook;
    U64 White_Pieces = B->W_Bishop | B->W_King | B->W_Knight | B->W_Pawn | B->W_Queen | B->W_Rook;
    for(int sq=0;sq<64;sq++){
        Mask = 1ULL << sq;
        row = sq/8;
        col = sq%8;
        if(Mask & B->W_Queen){
        for(int dir = 0; dir < 8; dir++) {
                    int nr = row + queen_directions[dir][0];
                    int nc = col + queen_directions[dir][1];
                    
                    while(nr >= 0 && nr < 8 && nc >= 0 && nc < 8) {
                        All_Queen_Moves[moves_made].capturedPiece=NULL;
                        Mask = 1ULL << (nr*8 + nc);
                        // Corrected friendly piece check:
                        if((Mask & White_Pieces) == 0){
                        
                        All_Queen_Moves[moves_made].from = sq;
                        All_Queen_Moves[moves_made].to = nr*8 + nc;
                        All_Queen_Moves[moves_made].piece = White_Queen;
                        All_Queen_Moves[moves_made].captured = (Mask & Black_Pieces) ? 1 : 0;
                        if(All_Queen_Moves[moves_made].captured==1){captureHelper(B, &Mask, &All_Queen_Moves[moves_made]);}
                        All_Queen_Moves[moves_made].capturedSq = (Mask & Black_Pieces) ? nr*8+nc : 0;
                        BBisLegal(B, &All_Queen_Moves[moves_made], &moves_made); //checks legality and wipes if not
                        moves_made++;
                        
                        nr += queen_directions[dir][0];
                        nc += queen_directions[dir][1];
                        if(Mask & Black_Pieces){break;} //capture move
                    }
                        else{break;}
                        
                        
                    }
            }
        }
    }
         
    *c=moves_made;

}


//--------------------------------------black pieces





void BPawn_Moves(BitBoard *B,  Move *All_Pawn_Moves,int *c){
    if (All_Pawn_Moves == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }


    unsigned char moves_made=*c;
    U64 Mask=0;
    char row;
    char col;
    U64 Black_Pieces = B->B_Bishop | B->B_King | B->B_Knight | B->B_Pawn | B->B_Queen | B->B_Rook;
    U64 White_Pieces = B->W_Bishop | B->W_King | B->W_Knight | B->W_Pawn | B->W_Queen | B->W_Rook;
    for(int i=0;i<64;i++){
        Mask = 1ULL<<i;      //sets the i bit to 1
        if(Mask & B->B_Pawn){     //ands the mask and pawn bitboard to see if output is >1 or <1
            row = i / 8;
            col = i % 8;
            
            if(i>8){
                Mask = 1ULL << (i-8);
                
                if((Mask & B->All_Pieces)==0){
                    All_Pawn_Moves[moves_made].from=i;
                    All_Pawn_Moves[moves_made].to=i-8;
                    All_Pawn_Moves[moves_made].piece=Black_Pawn;
                    All_Pawn_Moves[moves_made].captured=0;
                    All_Pawn_Moves[moves_made].promotion=0;
                    All_Pawn_Moves[moves_made].EnPassant=-1;
                    BBisLegal(B, &All_Pawn_Moves[moves_made], &moves_made); //checks legality and wipes if not
                    moves_made++;
                    if(row<1){
                        All_Pawn_Moves[moves_made].to=i-8;
                        All_Pawn_Moves[moves_made].captured=0;
                        All_Pawn_Moves[moves_made].EnPassant=-1;
                        All_Pawn_Moves[moves_made].promotion=1;
                        Mask = 1ULL << (i);    //hack to promote
                        All_Pawn_Moves[moves_made].piece=Black_Queen;
                        All_Pawn_Moves[moves_made].from=65; //set to 65 so no error when switching bit
                        captureHelper(B, &Mask, &All_Pawn_Moves[moves_made]);
                        moves_made++;
                    }
                } //not a piece in the row above pawn
            }

            if(i/8==6){      //6th row of board for pawns to double move
                Mask = 1ULL << (i-16);
                if((Mask & B->All_Pieces)==0){
                    All_Pawn_Moves[moves_made].from=i;
                    All_Pawn_Moves[moves_made].to=i-16;
                    All_Pawn_Moves[moves_made].piece=Black_Pawn;
                    All_Pawn_Moves[moves_made].capturedPiece=NULL;
                    All_Pawn_Moves[moves_made].captured=0;
                    All_Pawn_Moves[moves_made].promotion=0;
                    All_Pawn_Moves[moves_made].EnPassant=-1;
                    if(col==3){ //4th column (d-file)
                        All_Pawn_Moves[moves_made].EnPassant=i-8;
                    }
                    BBisLegal(B, &All_Pawn_Moves[moves_made], &moves_made); //checks legality and wipes if not
                    moves_made++;
                    

                } //not a piece in the row above pawn
            }

            if(B->Ep!=-1 && (i-9)==B->Ep){ //black en passant from the right
                All_Pawn_Moves[moves_made].from=i;
                    All_Pawn_Moves[moves_made].to=i-9;
                    All_Pawn_Moves[moves_made].piece=Black_Pawn;
                    All_Pawn_Moves[moves_made].captured=1; //sets captured to en passant square
                    All_Pawn_Moves[moves_made].promotion=0;
                    All_Pawn_Moves[moves_made].EnPassant=-1;
                    Mask = 1ULL << (i-1); //set right mask for en passant
                    captureHelper(B, &Mask,&All_Pawn_Moves[moves_made]);
                    All_Pawn_Moves[moves_made].capturedSq=i-1;
                    BBisLegal(B, &All_Pawn_Moves[moves_made], &moves_made); //checks legality and wipes if not
                    moves_made++;
                    
            }
            if(B->Ep!=-1 && (i-7)==B->Ep){ //Black en passant from the left
                All_Pawn_Moves[moves_made].from=i;
                    All_Pawn_Moves[moves_made].to=i-7;
                    All_Pawn_Moves[moves_made].piece=Black_Pawn;
                    All_Pawn_Moves[moves_made].captured=1; //sets captured to en passant square
                    All_Pawn_Moves[moves_made].promotion=0;
                    All_Pawn_Moves[moves_made].EnPassant=-1;
                    Mask = 1ULL << (i+1); //set left mask for en passant
                    captureHelper(B, &Mask, &All_Pawn_Moves[moves_made]);
                    All_Pawn_Moves[moves_made].capturedSq=i+1;
                    BBisLegal(B, &All_Pawn_Moves[moves_made], &moves_made); //checks legality and wipes if not
                    moves_made++;
                    
            }


            if(col>0 && i>7){     //left diagonal
                Mask = 1ULL << (i-7);
                if(Mask & White_Pieces){
                    All_Pawn_Moves[moves_made].from=i;
                    All_Pawn_Moves[moves_made].to=i-7;
                    All_Pawn_Moves[moves_made].capturedSq=i-7;
                    All_Pawn_Moves[moves_made].piece=Black_Pawn;
                    All_Pawn_Moves[moves_made].captured=1;
                    All_Pawn_Moves[moves_made].promotion=0;
                    All_Pawn_Moves[moves_made].EnPassant=-1;
                    captureHelper(B, &Mask, &All_Pawn_Moves[moves_made]);
                    BBisLegal(B, &All_Pawn_Moves[moves_made], &moves_made); //checks legality and wipes if not
                    moves_made++;
                } //not a piece in the row above pawn
            }


            if(col<7 && i>9){     //left diagonal
                Mask = 1ULL << (i-9);
                if(Mask & White_Pieces){
                    All_Pawn_Moves[moves_made].from=i;
                    All_Pawn_Moves[moves_made].to=i-9;
                    All_Pawn_Moves[moves_made].capturedSq=i-9;
                    All_Pawn_Moves[moves_made].piece=Black_Pawn;
                    All_Pawn_Moves[moves_made].captured=1;
                    All_Pawn_Moves[moves_made].promotion=0;
                    All_Pawn_Moves[moves_made].EnPassant=-1;
                    captureHelper(B, &Mask, &All_Pawn_Moves[moves_made]);
                    BBisLegal(B, &All_Pawn_Moves[moves_made], &moves_made); //checks legality and wipes if not
                    moves_made++;
                } //not a piece in the row above pawn
            }
            //attack moves


        }
    }
    
    *c=moves_made;
}

void BKnight_Moves(BitBoard *B,  Move *All_Knight_Moves,int *c){
    if (All_Knight_Moves == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }


    unsigned char moves_made=*c;
    U64 Mask=0;
    char row;
    char col;
    
    U64 Black_Pieces = B->B_Bishop | B->B_King | B->B_Knight | B->B_Pawn | B->B_Queen | B->B_Rook;
    U64 White_Pieces = B->W_Bishop | B->W_King | B->W_Knight | B->W_Pawn | B->W_Queen | B->W_Rook;
    for(int sq=0;sq<64;sq++){
        Mask = 1ULL << sq;
        row = sq/8;
        col = sq%8;
        if(Mask & B->B_Knight){
        for(int i = 0; i < 8; i++) {
            All_Knight_Moves[moves_made].capturedPiece=NULL;
                    int nr = row + Knight_Moves[i][0];
                    int nc = col + Knight_Moves[i][1];
                    if(nr >= 0 && nr < 8 && nc >= 0 && nc < 8) {
                        
                        Mask = 1ULL << (nr * 8 + nc);
                        if((Mask & Black_Pieces) == 0) {
                            All_Knight_Moves[moves_made].from = sq;
                            All_Knight_Moves[moves_made].to = nr*8 + nc;
                            All_Knight_Moves[moves_made].piece = Black_Knight;
                            All_Knight_Moves[moves_made].captured = (Mask & White_Pieces) ? 1 : 0;
                            if(All_Knight_Moves[moves_made].captured==1){captureHelper(B, &Mask, &All_Knight_Moves[moves_made]);}
                            All_Knight_Moves[moves_made].capturedSq = (Mask & White_Pieces) ? nr*8+nc : 0;
                            BBisLegal(B, &All_Knight_Moves[moves_made], &moves_made); //checks legality and wipes if not
                            moves_made++;
                            
                        }
                        
                    }
                }
            }
        }
       
    *c=moves_made;

}




void BKing_Moves(BitBoard *B,  Move *All_King_Moves,int *c){
    if (All_King_Moves == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }


    unsigned char moves_made=*c;
    U64 Mask=0;
    char row;
    char col;
    int nr,nc;
    U64 Black_Pieces = B->B_Bishop | B->B_King | B->B_Knight | B->B_Pawn | B->B_Queen | B->B_Rook;
    U64 White_Pieces = B->W_Bishop | B->W_King | B->W_Knight | B->W_Pawn | B->W_Queen | B->W_Rook;
    for(int sq=0;sq<64;sq++){
        Mask = 1ULL << sq;
        row = sq/8;
        col = sq%8;
        if(Mask & B->B_King){
        for(int i = 0; i < 8; i++) {
                All_King_Moves[moves_made].capturedPiece=NULL;
                    nr = row + King_Moves[i][0];
                    nc = col + King_Moves[i][1];
                    if(nr >= 0 && nr < 8 && nc >= 0 && nc < 8) {
                        
                        Mask = 1ULL << (nr * 8 + nc);
                        if((Mask & Black_Pieces) == 0) {
                            All_King_Moves[moves_made].from = sq;
                            All_King_Moves[moves_made].to = nr*8 + nc;
                            All_King_Moves[moves_made].piece = Black_King;
                            All_King_Moves[moves_made].captured = (Mask & White_Pieces) ? 1 : 0;
                            if(All_King_Moves[moves_made].captured==1){captureHelper(B, &Mask, &All_King_Moves[moves_made]);}
                            All_King_Moves[moves_made].capturedSq = (Mask & White_Pieces) ? nr*8+nc : 0;
                            BBisLegal(B, &All_King_Moves[moves_made], &moves_made); //checks legality and wipes if not
                            moves_made++;
                            
                        }
                        
                    }
                }
                //castling  checks if board castling is one and if the two squares up are empty
                if((B->Castling & 4) && !(BBisinCheck(B)) && !(((1ULL << sq+1) & B->All_Pieces) || ((1ULL << sq+2) & B->All_Pieces))){ //kingside
                            All_King_Moves[moves_made].from = sq;
                            All_King_Moves[moves_made].to = sq+1;
                            All_King_Moves[moves_made].piece = Black_King;
                            All_King_Moves[moves_made].captured = 0;
                            All_King_Moves[moves_made].castled=1;
                            BBisLegal(B,&All_King_Moves[moves_made],0);
                            All_King_Moves[moves_made].to+=1;
                            BBisLegal(B,&All_King_Moves[moves_made],0);
                            if(All_King_Moves[moves_made].piece==0){moves_made--;}
                            moves_made++;
                            
                }
                if((B->Castling & 8) && !(BBisinCheck(B)) && !(((1ULL << sq-1) & B->All_Pieces) || ((1ULL << sq-2) & B->All_Pieces) || ((1ULL << sq-3) & B->All_Pieces))){ //queenside
                            All_King_Moves[moves_made].from = sq;
                            All_King_Moves[moves_made].to = sq-1;
                            All_King_Moves[moves_made].piece = Black_King;
                            All_King_Moves[moves_made].captured = 0;
                            All_King_Moves[moves_made].castled=1;                            
                            BBisLegal(B,&All_King_Moves[moves_made],0);
                            All_King_Moves[moves_made].to-=1;
                            BBisLegal(B,&All_King_Moves[moves_made],0);
                            
                            if(All_King_Moves[moves_made].piece==0){moves_made--;}

                            moves_made++;
                }
            }
        }
       
    *c=moves_made;

}

void BRook_Moves(BitBoard *B,  Move *All_Rook_Moves,int *c){
    if (All_Rook_Moves == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }


    unsigned char moves_made=*c;
    U64 Mask=0;
    char row;
    char col;
    
    U64 Black_Pieces = B->B_Bishop | B->B_King | B->B_Knight | B->B_Pawn | B->B_Queen | B->B_Rook;
    U64 White_Pieces = B->W_Bishop | B->W_King | B->W_Knight | B->W_Pawn | B->W_Queen | B->W_Rook;
    for(int sq=0;sq<64;sq++){
        Mask = 1ULL << sq;
        row = sq/8;
        col = sq%8;
        if(Mask & B->B_Rook){
        for(int dir = 0; dir < 4; dir++) {
                    int nr = row + rook_directions[dir][0];
                    int nc = col + rook_directions[dir][1];
                    
                    while(nr >= 0 && nr < 8 && nc >= 0 && nc < 8) {
                        Mask = 1ULL << (nr*8 + nc);
                        All_Rook_Moves[moves_made].capturedPiece=NULL;
                        // Corrected friendly piece check:
                        if((Mask & Black_Pieces) == 0){
                        
                        All_Rook_Moves[moves_made].from = sq;
                        All_Rook_Moves[moves_made].to = nr*8 + nc;
                        All_Rook_Moves[moves_made].piece = Black_Rook;
                        All_Rook_Moves[moves_made].captured = (Mask & White_Pieces) ? 1 : 0;
                        if(All_Rook_Moves[moves_made].captured==1){captureHelper(B, &Mask, &All_Rook_Moves[moves_made]);}
                        All_Rook_Moves[moves_made].capturedSq = (Mask & White_Pieces) ? nr*8+nc : 0;
                        BBisLegal(B, &All_Rook_Moves[moves_made], &moves_made); //checks legality and wipes if not
                        moves_made++;
                        
                        nr += rook_directions[dir][0];
                        nc += rook_directions[dir][1];
                        if(Mask & White_Pieces){break;} //capture move
                    }
                        else{break;}
                        
                        
                    }
            }
        }
    }
         
    *c=moves_made;

}


void BBishop_Moves(BitBoard *B,  Move *All_Bishop_Moves,int *c){
    if (All_Bishop_Moves == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }


    unsigned char moves_made=*c;
    U64 Mask=0;
    char row;
    char col;
    
    U64 Black_Pieces = B->B_Bishop | B->B_King | B->B_Knight | B->B_Pawn | B->B_Queen | B->B_Rook;
    U64 White_Pieces = B->W_Bishop | B->W_King | B->W_Knight | B->W_Pawn | B->W_Queen | B->W_Rook;
    for(int sq=0;sq<64;sq++){
        Mask = 1ULL << sq;
        row = sq/8;
        col = sq%8;
        if(Mask & B->B_Bishop){
        for(int dir = 0; dir < 4; dir++) {
                    int nr = row + bishop_directions[dir][0];
                    int nc = col + bishop_directions[dir][1];
                    
                    while(nr >= 0 && nr < 8 && nc >= 0 && nc < 8) {
                        All_Bishop_Moves[moves_made].capturedPiece=NULL;
                        Mask = 1ULL << (nr*8 + nc);
                        // Corrected friendly piece check:
                        if((Mask & Black_Pieces) == 0){
                        
                        All_Bishop_Moves[moves_made].from = sq;
                        All_Bishop_Moves[moves_made].to = nr*8 + nc;
                        All_Bishop_Moves[moves_made].piece = Black_Bishop;
                        All_Bishop_Moves[moves_made].captured = (Mask & White_Pieces) ? 1 : 0;
                        if(All_Bishop_Moves[moves_made].captured==1){captureHelper(B, &Mask, &All_Bishop_Moves[moves_made]);}
                        All_Bishop_Moves[moves_made].capturedSq = (Mask & White_Pieces) ? nr*8+nc : 0;
                        BBisLegal(B, &All_Bishop_Moves[moves_made], &moves_made); //checks legality and wipes if not
                        moves_made++;
                        
                        nr += bishop_directions[dir][0];
                        nc += bishop_directions[dir][1];
                        if(Mask & White_Pieces){break;} //capture move
                    }
                        else{break;}
                        
                        
                    }
            }
        }
    }
         
    *c=moves_made;

}


void BQueen_Moves(BitBoard *B,  Move *All_Queen_Moves,int *c){
    if (All_Queen_Moves == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }


    unsigned char moves_made=*c;
    U64 Mask=0;
    char row;
    char col;
    
   U64 Black_Pieces = B->B_Bishop | B->B_King | B->B_Knight | B->B_Pawn | B->B_Queen | B->B_Rook;
    U64 White_Pieces = B->W_Bishop | B->W_King | B->W_Knight | B->W_Pawn | B->W_Queen | B->W_Rook;
    for(int sq=0;sq<64;sq++){
        Mask = 1ULL << sq;
        row = sq/8;
        col = sq%8;
        if(Mask & B->B_Queen){
        for(int dir = 0; dir < 8; dir++) {
                    int nr = row + queen_directions[dir][0];
                    int nc = col + queen_directions[dir][1];
                    
                    while(nr >= 0 && nr < 8 && nc >= 0 && nc < 8) {
                        All_Queen_Moves[moves_made].capturedPiece=NULL;
                        Mask = 1ULL << (nr*8 + nc);
                        // Corrected friendly piece check:
                        if((Mask & Black_Pieces) == 0){
                        
                        All_Queen_Moves[moves_made].from = sq;
                        All_Queen_Moves[moves_made].to = nr*8 + nc;
                        All_Queen_Moves[moves_made].piece = Black_Queen;
                        All_Queen_Moves[moves_made].captured = (Mask & White_Pieces) ? 1 : 0;
                        if(All_Queen_Moves[moves_made].captured==1){captureHelper(B, &Mask, &All_Queen_Moves[moves_made]);}
                        All_Queen_Moves[moves_made].capturedSq = (Mask & White_Pieces) ? nr*8+nc : 0;
                        BBisLegal(B, &All_Queen_Moves[moves_made], &moves_made); //checks legality and wipes if not
                        moves_made++;
                        
                        nr += queen_directions[dir][0];
                        nc += queen_directions[dir][1];
                        if(Mask & White_Pieces){break;} //capture move
                        
                    }
                    else{break;}
                        
                        
                        
                    }
            }
        }
    }
        
    *c=moves_made;

}

void All_Moves(BitBoard *bboard,Move *All_P_Moves){ //Adds all moves together
    int count=0;
    int c=0;
    int localcount=0;
    Move *Moves;
    if (All_P_Moves == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    
    if(bboard->isWhiteTurn){
        WQueen_Moves(bboard, All_P_Moves, &count);
        WKing_Moves(bboard, All_P_Moves, &count);
        WRook_Moves(bboard, All_P_Moves, &count);
        WBishop_Moves(bboard, All_P_Moves, &count);
        WKnight_Moves(bboard, All_P_Moves, &count);
        WPawn_Moves(bboard, All_P_Moves, &count);
    }
    else{
        BQueen_Moves(bboard, All_P_Moves, &count);
        BKing_Moves(bboard, All_P_Moves, &count);
        BRook_Moves(bboard, All_P_Moves, &count);
        BBishop_Moves(bboard, All_P_Moves, &count);
        BKnight_Moves(bboard, All_P_Moves, &count);
        BPawn_Moves(bboard, All_P_Moves, &count);
    }
    Move Buffer;
    for(int i=0;i<count;i++){   //single pass fast sort -- sets capture moves to front
        if(All_P_Moves[i].captured==1){
                    Buffer=All_P_Moves[c];      
                    All_P_Moves[c]=All_P_Moves[i];
                    All_P_Moves[i]=Buffer;     
            c++;
        }
    }
    
    All_P_Moves[count].piece=100; 
}

void BBaddMov(BitBoard *bboard, Move *M){ //Adds current move M to BitBoard
    U64 *Member;
    U64 Mask;
    bboard->All_Pieces ^= (1ULL << M->from); //update BitBoard fields
    bboard->All_Pieces |= (1ULL << M->to);
    M->Past_Passant=bboard->Ep;
    bboard->Ep=M->EnPassant;
    M->CastleState=bboard->Castling;                                //last turn
    if(M->captured==0){M->capturedSq=0;}  //set cap square to 0
    switch(M->piece){
        case White_Pawn:
            Member = &bboard->W_Pawn;
            
            break;
        case White_Bishop:
            Member = &bboard->W_Bishop;
            break;
        case White_King:
            Member = &bboard->W_King;
            bboard->WKingPos=M->to;
            if(bboard->Castling &1){bboard->Castling ^= (1);}//kingside
            if(bboard->Castling &2){bboard->Castling ^= (2);}//queenside
            break;
        case White_Knight:
            Member = &bboard->W_Knight;
            break;
        case White_Queen:
            Member = &bboard->W_Queen;
            break;
        case White_Rook:
            Member = &bboard->W_Rook;
            if((bboard->Castling &1) && M->from==7){bboard->Castling ^= (1);} //kingside
            if((bboard->Castling &2) && M->from==0){bboard->Castling ^= (2);} //queenside
            break;

        case Black_Pawn:
            Member = &bboard->B_Pawn;
            break;
        case Black_Bishop:
            Member = &bboard->B_Bishop;
            break;
        case Black_King:
            Member = &bboard->B_King; //update king pos
            bboard->BKingPos=M->to;
            if(bboard->Castling &4){bboard->Castling ^= (4);}//kingside
            if(bboard->Castling &8){bboard->Castling ^= (8);}//queenside
            break;
        case Black_Knight:
            Member = &bboard->B_Knight;
            break;
        case Black_Queen:
            Member =&bboard->B_Queen;
            break;
        case Black_Rook:
            Member = &bboard->B_Rook;
            if((bboard->Castling &4) && M->from==63){bboard->Castling ^= (4);} //kingside
            if((bboard->Castling &8) && M->from==57){bboard->Castling ^= (8);} //queenside
            break;

        default:
            bboard->Ep=-1;  //Set En Passant to normal
            break;
    }
   
    M->Past_Passant=bboard->Ep;
    if(M->captured==0){      //regular move
        *Member ^= (1ULL << M->from); //toggle off M.from-th bit
        *Member |= (1ULL << M->to);  //set M.to bit to 1

        if(M->piece==White_King && (M->to-M->from==2) && (bboard->W_Rook & (1ULL<<7))){ //kingside moving of rook for castle white
            Member=&bboard->W_Rook;
            *Member ^= (1ULL << 7); //     move rook from 7-5
            *Member |= (1ULL << 5);  
        }
        if(M->piece==White_King && (M->to-M->from==-2) && (bboard->W_Rook & (1ULL<<0))){ //queenside moving of rook for castle white
            Member=&bboard->W_Rook;
            *Member ^= (1ULL << 0); //     move rook from 0-3
            *Member |= (1ULL << 3); 
        }

        if(M->piece==Black_King && (M->to-M->from==2) && (bboard->B_Rook & (1ULL<<63))){ //kingside moving of rook for castle black
            Member=&bboard->B_Rook;
            *Member ^= (1ULL << 63); //    move rook from 63-61
            *Member |= (1ULL << 61); 
        }
        if(M->piece==Black_King && (M->to-M->from==-2) && (bboard->B_Rook & (1ULL<<56))){ //queenside moving of rook for castle black
            Member=&bboard->B_Rook;
            *Member ^= (1ULL << 56); //     move rook from 56-59
            *Member |= (1ULL << 59); 
        }
         
    }
    else{
        *Member ^= (1ULL << M->from);   //All capture moves
        *Member |= (1ULL << M->to);
        if(M->capturedPiece!=NULL) {*M->capturedPiece ^= (1ULL << M->capturedSq);}
    }
    bboard->isWhiteTurn = !bboard->isWhiteTurn; //Update BitBoard fields
    bboard->turn += 1;
    bboard->All_Pieces=bboard->W_Bishop | bboard->W_King | bboard->W_Knight | bboard->W_Pawn | bboard->W_Queen | bboard->W_Rook |
                        bboard->B_Bishop | bboard->B_King | bboard->B_Knight | bboard->B_Pawn | bboard->B_Queen | bboard->B_Rook;

}
//twin function is almost all the same
void BBunMov(BitBoard *bboard, Move *M){
    bboard->isWhiteTurn = !bboard->isWhiteTurn;
    bboard->turn -= 1;
    if(M->piece==100){return;}
    char thisMove=0;
    U64 *Member;
    U64 Mask;
    bboard->All_Pieces ^= (1ULL << M->to); //update BitBoard fields
    bboard->All_Pieces |= (1ULL << M->from);
    bboard->Castling=M->CastleState;
    bboard->Ep=M->Past_Passant;
    switch(M->piece){ //Checks what piece
        case White_Pawn:
            Member = &bboard->W_Pawn;
            break;
        case White_Bishop:
            Member = &bboard->W_Bishop;
            break;
        case White_King:
            Member = &bboard->W_King;
            bboard->WKingPos=M->from;
            break;
        case White_Knight:
            Member = &bboard->W_Knight;
            break;
        case White_Queen:
            Member = &bboard->W_Queen;
            break;
        case White_Rook:
            Member = &bboard->W_Rook;
            break;

        case Black_Pawn:
            Member = &bboard->B_Pawn;
            
            break;
        case Black_Bishop:
            Member = &bboard->B_Bishop;
            break;
        case Black_King:
            Member = &bboard->B_King; //update king pos
            bboard->BKingPos=M->from;
            
            break;
        case Black_Knight:
            Member = &bboard->B_Knight;
            break;
        case Black_Queen:
            Member =&bboard->B_Queen;
            break;
        case Black_Rook:
            Member = &bboard->B_Rook;
            break;

        default:
            Member=NULL;
            break;
    }
   

    if(M->captured==0){      //regular move
        if(Member==NULL){return ;}
        *Member |= (1ULL << M->from); //toggle on M.from-th bit for unmake
        *Member ^= (1ULL << M->to);  //toggle off M.to bit for unmake

        if(M->piece==White_King && (M->to-M->from==2) && (bboard->W_Rook & (1ULL<<5))){ //kingside moving of rook for castle
            Member=&bboard->W_Rook;
            *Member |= (1ULL << 7); //toggle off M.from-th bit     move rook from 7-5
            *Member ^= (1ULL << 5);  //set M.to bit to 1
        }
        if(M->piece==White_King && (M->to-M->from==-2) && (bboard->W_Rook & (1ULL<<3))){ //queenside moving of rook for castle
            Member=&bboard->W_Rook;
            *Member |= (1ULL << 0); //toggle off M.from-th bit     move rook from 0-3
            *Member ^= (1ULL << 3);  //set M.to bit to 1
        }

        if(M->piece==Black_King && (M->to-M->from==2) && (bboard->B_Rook & (1ULL<<61))){ //kingside moving of rook for castle
            Member=&bboard->B_Rook;
            *Member |= (1ULL << 63); //toggle off M.from-th bit     move rook from 7-5
            *Member ^= (1ULL << 61);  //set M.to bit to 1
        }
        if(M->piece==Black_King && (M->to-M->from==-2) && (bboard->B_Rook & (1ULL<<59))){ //queenside moving of rook for castle
            Member=&bboard->B_Rook;
            *Member |= (1ULL << 56); //toggle off M.from-th bit     move rook from 0-3
            *Member ^= (1ULL << 59);  //set M.to bit to 1
        }
        
    }
    else{
       
        *Member |= (1ULL << M->from);  
        *Member ^= (1ULL << M->to);
        U64 *Receiver;  //bitboard piece that is getting captured
        Receiver=M->capturedPiece;
         if(M->capturedPiece!=NULL){
        *M->capturedPiece |= (1ULL << M->capturedSq);  //flip back on
         }
    }
    bboard->All_Pieces=bboard->W_Bishop | bboard->W_King | bboard->W_Knight | bboard->W_Pawn | bboard->W_Queen | bboard->W_Rook |
                        bboard->B_Bishop | bboard->B_King | bboard->B_Knight | bboard->B_Pawn | bboard->B_Queen | bboard->B_Rook;
}

//Board Legality check
int BBisinCheck(BitBoard *bboard){
    U64 Mask;
    U64 Black_Pieces = bboard->B_Bishop | bboard->B_King | bboard->B_Knight | bboard->B_Pawn | bboard->B_Queen | bboard->B_Rook;
    U64 White_Pieces = bboard->W_Bishop | bboard->W_King | bboard->W_Knight | bboard->W_Pawn | bboard->W_Queen | bboard->W_Rook;
    int row;
    int col;
    if(!bboard->isWhiteTurn){
        int piece = bboard->WKingPos;  //pawn attack moves
        int nr;
        int nc;
        row = piece / 8;
        col = piece % 8;
        if(row<7){           //checking if its at the top of the screen
        Mask = 1ULL << (piece+9);  //upper right diagonal
        if(col<7 && (Mask & bboard->B_Pawn)){return 1;}
        Mask = 1ULL << (piece+7);  //upper left diagonal
        if(col >0 && (Mask & bboard->B_Pawn)){return 1;}
        }
        for(int i=0;i<8;i++){    //knight moves
            nr = row+Knight_Moves[i][0];
            nc = col+Knight_Moves[i][1];
            if (nr >= 0 && nr < 8 && nc >= 0 && nc < 8) {
                Mask = 1ULL << (nr*8 + nc);
                if(Mask & bboard->B_Knight){return 1;}
            }
        }
        for(int i=0;i<8;i++){    //king moves
            nr = row+King_Moves[i][0];
            nc = col+King_Moves[i][1];
            if (nr >= 0 && nr < 8 && nc >= 0 && nc < 8) {
                Mask = 1ULL << (nr*8 + nc);
                if(Mask & bboard->B_King){return 1;}
            }
        }
        
        for(int dir=0;dir<4;dir++){    //bishop moves
            nr = row + bishop_directions[dir][0];
            nc = col + bishop_directions[dir][1];
            while (nr >= 0 && nr < 8 && nc >= 0 && nc < 8) {
                Mask = 1ULL << (nr*8 + nc);
                
                if((Mask & bboard->B_Bishop) || (Mask & bboard->B_Queen)){
                    return 1;}
                if(Mask & bboard->All_Pieces){break;}
                nr+=bishop_directions[dir][0];
                nc+=bishop_directions[dir][1];
                
            }
        }
        
        for(int dir=0;dir<4;dir++){    //rook moves
            nr = row + rook_directions[dir][0];
            nc = col + rook_directions[dir][1];
            while (nr >= 0 && nr < 8 && nc >= 0 && nc < 8) {
                Mask = 1ULL << (nr*8 + nc);
                if((Mask & bboard->B_Rook) || (Mask & bboard->B_Queen)){return 1;}
                if(Mask & bboard->All_Pieces){break;}
                nr+=rook_directions[dir][0];
                nc+=rook_directions[dir][1];
                
            }
        }
         
        //--------------------end of white attack checks
    }
    else{
        int piece = bboard->BKingPos;
        row = piece / 8;
        col = piece % 8;
        int nr;
        int nc;
        if(row>0){
        Mask = 1ULL << (piece-9);  //upper left diagonal
        if(col< 7 && Mask & bboard->W_Pawn){return 1;}
        Mask = 1ULL << (piece-7);  //upper right diagonal
        if(col>0 && Mask & bboard->W_Pawn){return 1;}

        for(int i=0;i<8;i++){    //knight moves
            nr = row+Knight_Moves[i][0];
            nc = col+Knight_Moves[i][1];
            if (nr >= 0 && nr < 8 && nc >= 0 && nc < 8) {
                Mask = 1ULL << (nr*8 + nc);
                if(Mask & bboard->W_Knight){return 1;}
            }
        }
        for(int i=0;i<8;i++){    //king moves
            nr = row+King_Moves[i][0];
            nc = col+King_Moves[i][1];
            if (nr >= 0 && nr < 8 && nc >= 0 && nc < 8) {
                Mask = 1ULL << (nr*8 + nc);
                if(Mask & bboard->W_King){return 1;}
            }
        }

        for(int dir=0;dir<4;dir++){    //bishop moves
            nr = row + bishop_directions[dir][0];
            nc = col + bishop_directions[dir][1];
            while (nr >= 0 && nr < 8 && nc >= 0 && nc < 8) {
                Mask = 1ULL << (nr*8 + nc);
                
                if((Mask & bboard->W_Bishop) || (Mask & bboard->W_Queen)){return 1;}
                if(Mask & bboard->All_Pieces){break;}
                nr+=bishop_directions[dir][0];
                nc+=bishop_directions[dir][1];
                
            }
        }
        for(int dir=0;dir<4;dir++){    //rook moves
            nr = row + rook_directions[dir][0];
            nc = col + rook_directions[dir][1];
            while (nr >= 0 && nr < 8 && nc >= 0 && nc < 8) {
                Mask = 1ULL << (nr*8 + nc);
                
                if((Mask & bboard->W_Rook) || (Mask & bboard->W_Queen)){return 1;}
                if(Mask & bboard->All_Pieces){break;}
                nr+=rook_directions[dir][0];
                nc+=rook_directions[dir][1];
                
            }
        }
    }
    }
    return 0;
}


//Move Legality check
void BBisLegal(BitBoard *bboard, Move *M, unsigned char *count){
    BBaddMov(bboard, M);
    int c=BBisinCheck(bboard);
    BBunMov(bboard, M);
    if(c){ //move is illegal so reset Move
        if(count != NULL) { // Check for null pointer before decrementing
            memset(M, 0, sizeof(Move)); //safety
            (*count)-=1; //If move is illegal # of move counter is decreased
        }
    }
}
void PrintBitBoard(BitBoard board){ //Debug function
    printf("  a b c d e f g h\n");
    printf(" +-----------------+\n");
    
    for (int row = 7; row >= 0; row--) {
        printf("%d|", row + 1);
        
        for (int col = 0; col < 8; col++) {
            int square = row * 8 + col;
            U64 mask = 1ULL << square;  // Changed to 1ULL
            char piece = '.';
            
            // Check white pieces
            if (board.W_Pawn & mask)        piece = 'P';
            else if (board.W_Knight & mask) piece = 'N';
            else if (board.W_Bishop & mask) piece = 'B';
            else if (board.W_Rook & mask)   piece = 'R';
            else if (board.W_Queen & mask)  piece = 'Q';
            else if (board.W_King & mask)   piece = 'K';
            
            // Check black pieces
            else if (board.B_Pawn & mask)   piece = 'p';
            else if (board.B_Knight & mask) piece = 'n';
            else if (board.B_Bishop & mask) piece = 'b';
            else if (board.B_Rook & mask)   piece = 'r';
            else if (board.B_Queen & mask)  piece = 'q';
            else if (board.B_King & mask)   piece = 'k';
            
            printf(" %c", piece);
        }
        printf(" |%d\n", row + 1);
    }
    
    printf(" +-----------------+\n");
    printf("  a b c d e f g h\n");
    
    // Print game state information
    printf("\nGame State:\n");
    printf("Turn: %s\n", board.isWhiteTurn ? "White" : "Black");
    printf("Castling: %d\n", board.Castling);
    
    printf("King Position:White %d, Black %d\n", board.WKingPos, board.BKingPos);
}
void captureHelper(BitBoard *bboard, U64 *Mask, Move *Current_Move){ //Helper function
    if(bboard->isWhiteTurn){
    if(*Mask & bboard->B_Bishop){Current_Move->capturedPiece=&bboard->B_Bishop;} //sets captured piece
    else if(*Mask & bboard->B_King){Current_Move->capturedPiece=&bboard->B_King;}
    else if(*Mask & bboard->B_Knight){Current_Move->capturedPiece=&bboard->B_Knight;}
    else if(*Mask & bboard->B_Pawn){Current_Move->capturedPiece=&bboard->B_Pawn;}
    else if(*Mask & bboard->B_Queen){Current_Move->capturedPiece=&bboard->B_Queen;}
    else if(*Mask & bboard->B_Rook){Current_Move->capturedPiece=&bboard->B_Rook;}
    }
    else{
    if(*Mask & bboard->W_Bishop){Current_Move->capturedPiece=&bboard->W_Bishop;} //sets captured piece
    else if(*Mask & bboard->W_King){Current_Move->capturedPiece=&bboard->W_King;}
    else if(*Mask & bboard->W_Knight){Current_Move->capturedPiece=&bboard->W_Knight;}
    else if(*Mask & bboard->W_Pawn){Current_Move->capturedPiece=&bboard->W_Pawn;}
    else if(*Mask & bboard->W_Queen){Current_Move->capturedPiece=&bboard->W_Queen;}
    else if(*Mask & bboard->W_Rook){Current_Move->capturedPiece=&bboard->W_Rook;}
    }
}
