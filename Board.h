#pragma once
#include "Piece.h"
#include "Pieces.h"

class BoardChess {
    private:
    Piece pieces;
    Piece* Board[8][8] = {nullptr};
    
    public:
        BoardChess(){
            Board[1][1] = new Pawn();
        }  
};