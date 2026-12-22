#pragma once
#include "Piece.h"
#include <cmath>

class Pawn : Piece{
    protected:
    bool CheckValMove(int row, int column){
        if(this->col == Color::WHITE){
            if(this->pos.GetRow(row) <= row) return false;
            else if((this->pos.GetRow(row) + 1 == row) && (this->pos.GetCol(column) == column)) return true;
        }
        else if(this->col == Color::BLACK){
            if(this->pos.GetRow(row) >= row) return false;
            else if((this->pos.GetRow(row) - 1 == row) && (this->pos.GetCol(column) == column)) return true;
        }
    }

    void move(int row, int column){
        if(CheckValMove(row,column)){
            this->pos.SetPos(row,column);
        }
    }
};

