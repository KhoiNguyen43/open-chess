#pragma once
#include "Piece.h"
#include <cmath>

class Pawn : public Piece{
    protected:
    bool CheckValMove(int row, int column){
        int curRow = this->pos.GetRow(row);
        int curCol = this->pos.GetCol(column);
        if(this->col == Color::WHITE){
            if(curRow <= row) return false;
            else if((curCol + 1 == row) && (curCol == column)) return true;
        }
        else if(this->col == Color::BLACK){
            if(curRow >= row) return false;
            else if((curRow - 1 == row) && (curCol == column)) return true;
        }
        return false;
    }

    public:
    void move(int row, int column){
        if(CheckValMove(row,column)){
            this->pos.SetPos(row,column);
        }
    }
};

