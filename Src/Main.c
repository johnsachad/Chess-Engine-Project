#include "chess.h"
#include "movegen.h"
#include "search.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#define AUTO_MOVETIME 2000 //2 seconds if no time is given
Move All_Game_Moves[200];
int Num_Game_Moves=0;
bool isBotWhite;
void parse_go(const char* line,BitBoard *b) {
    int depth = -1;
    int movetime = -1;
    
    // Parse parameters
    char* token = strtok((char*)line + 3, " "); // Skip "go "
    while (token != NULL) {
        if (strcmp(token, "depth") == 0) {
            token = strtok(NULL, " ");
            if (token) depth = atoi(token);
        } 
        else if (strcmp(token, "movetime") == 0) {
            token = strtok(NULL, " ");
            if (token) movetime = atoi(token);
        }
        else if (strcmp(token, "wtime") == 0) {
            token = strtok(NULL, " ");
            movetime = AUTO_MOVETIME;
        }
        
        
        token = strtok(NULL, " ");
    }
    
    
    Move M;
    Move MList[Max_Moves];
    All_Moves(b, MList);
    
      
    
    M=Iterative_Search(b, movetime/1000);
    if(M.piece==100){printf("bestmove 0000\n"); return;} //no legal moves
    char string[5];
    SqToAlph(M, string);
    isBotWhite=b->isWhiteTurn;
    All_Game_Moves[b->turn]=M;  //count all the moves played
    BBaddMov(b,&M);
    printf("[Move Played] From: %d To: %d Piece: %d Captured %d Castled %d Turn: %d Castling: %d\n", M.from, M.to, M.piece, M.captured, M.castled, b->turn, b->Castling);
    printf("bestmove %s\n", string);
}

void parse_position(const char* line, BitBoard **b_ptr) {
    char fen[256] = {0};
    char moves[1024] = {0};
    int from_file;
    int from_rank;
    int to_file;
    int to_rank;
    int from_sq;
    int to_sq;
    int i=0;
    bool foundmove=false;
    Move found_move;
    // Check if we have a pointer to a pointer to allow modifying the board
    if (*b_ptr == NULL) {return;}
    char turn = (*b_ptr)->isWhiteTurn;
    // Parse the position command
    if (strstr(line, "moves")==NULL) {
        return ;
    } 
    
    // Apply moves if any
    strcpy(moves, strstr(line, "moves"));
    if (moves[0] != '\0') {
        char *token = strstr(moves, " ")+1;
        strtok(token, " ");
        int move_count = 0;
        int counter=0;
        Move move_list[256]; // Buffer for legal moves
        All_Moves(*b_ptr, move_list);
        while (token!=NULL && move_count < 256) {
            // Validate move token length
            if (strlen(token) < 4) {
                printf("info string Invalid move (too short): %s\n", token);
                token = strtok(NULL, " ");
                continue;
            }
            
            // Parse from and to squares
            from_file = token[0] - 'a';
            from_rank = token[1] - '1';
            to_file = token[2] - 'a';
            to_rank = token[3] - '1';
           // printf("froooom %d tooooo %d pieeeeece %d\n", from_rank*8+from_file, to_rank*8+to_file);
            // Validate coordinates
            if (from_file < 0 || from_file > 7 || from_rank < 0 || from_rank > 7 ||
                to_file < 0 || to_file > 7 || to_rank < 0 || to_rank > 7) {
                printf("info string Invalid move coordinates: %s\n", token);
                token = strtok(NULL, " ");
                continue;
            }
            
            from_sq = from_rank * 8 + from_file;
            to_sq = to_rank * 8 + to_file;
            
            // Handle promotion
            int promotion = 0;
            if (strlen(token) == 5) {
                switch (tolower(token[4])) {
                    case 'q': promotion = 1; break;
                    case 'r': promotion = 1; break;
                    case 'b': promotion = 1; break;
                    case 'n': promotion = 1; break;
                    default:
                        printf("info string Invalid promotion piece: %c\n", token[4]);
                        token = strtok(NULL, " ");
                        continue;
                }
            }
            move_count++;
            token = strtok(NULL, " ");
        }
        while(move_list[i].piece!=100){
                //printf("from : %d to : %d piece :%d\n", move_list[i].from, move_list[i].to, move_list[i].piece);
                if (move_list[i].from == from_sq && 
                    move_list[i].to == to_sq) {
                    found_move = move_list[i];
                    foundmove=true;
                    break;
                }
                
                i++;
            }
    }
    if(foundmove){
    printf("found move from: %d to: %d cap: %d capsq: %d\n", found_move.from, found_move.to, found_move.captured, found_move.capturedSq);
    isBotWhite=(*b_ptr)->isWhiteTurn;
    All_Game_Moves[(*b_ptr)->turn]=found_move;  //count all the moves played
    BBaddMov(*b_ptr, &found_move);
    }
    else{
        printf("No found move \n");
    }
    (*b_ptr)->isWhiteTurn=!turn;
}


void uci_interface(){
    char line[2048];
    setbuf(stdin, NULL);
    setbuf(stdout, NULL);
    printf("id name JohnBot 1.0\n");
    printf("id author JohnKirkpatrick\n");
    printf("uciok\n");
    fflush(stdout);
    BitBoard *b=NULL;
    while (fgets(line, sizeof(line), stdin)) {
        // Remove trailing newline
        line[strcspn(line, "\n")] = 0;
        
        if (strcmp(line, "quit") == 0) {
            break;
        }
        else if (strcmp(line, "uci") == 0) {
            printf("id name JohnBot 1.0\n");
            printf("id author JohnKirkpatrick\n");
            printf("uciok\n");
            fflush(stdout);
        }
        else if (strcmp(line, "isready") == 0) {
            printf("readyok\n");
            fflush(stdout);
        }
        else if (strcmp(line, "ucinewgame") == 0) {
            if(b){free(b);}
            b=FenToBitBoard("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
        }
        else if (strncmp(line, "position", 8) == 0) {
            parse_position(line, &b);
        }
        else if (strncmp(line, "go", 2) == 0) {
            parse_go(line,b);
        }
        else if (strcmp(line, "stop") == 0) {
            exit(0);
        }
    }
    free(b);
}


int main(){//------------------------------------------------------------------------------------------------------
    uci_interface();
    
    return 0;

} //------------------------------------------------------------------------------------------------------------------------------------

