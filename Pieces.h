#pragma once
#include "Piece.h"
#include <cmath>

//Di Thang
bool CanMoveStraight(Position CurPos,Position NextPos){
    int CurRow = CurPos.GetRow();
    int CurCol = CurPos.GetCol();
    int NextRow = NextPos.GetRow();
    int NextCol = NextPos.GetCol();
    if(CurRow == NextRow || CurCol == NextCol) return true;
    return false;
}

//Di Xeo
bool CanMoveXeo(Position CurPos,Position NextPos){
        int DisCol = NextPos.GetCol() - CurPos.GetCol();
        int DisRow = NextPos.GetRow() - CurPos.GetRow();
        DisRow = abs(DisRow) , DisCol = abs(DisCol);
        if(DisCol == DisRow) return true;
}

class Pawn : public Piece{
    private:
    bool CheckMovePawn(Position NextPos){
        int curRow = this->pos.GetRow();
        int curCol = this->pos.GetCol();
        int NextRow = NextPos.GetRow();
        int NextCol = NextPos.GetCol();
        if(this->col == Color::WHITE){
            if(curRow <= NextCol) return false;
            else if((curCol + 1 == NextRow) && (curCol == NextCol)) return true;
        }
        else if(this->col == Color::BLACK){
            if(curRow >= NextRow) return false;
            else if((curRow - 1 == NextRow) && (curCol == NextCol)) return true;
        }
        return false;
    }

    public:
    void move(Position nextPos){
        if(CheckMovePawn(nextPos)){
            this->pos.SetPos(nextPos);
        }
    }
};

class Rook : public Piece{   
    public:
    void Move(Position NextPos){
        if(CanMoveStraight(this->pos,NextPos)){
            this->pos.SetPos(NextPos);
        }
    }
};

class Knight : public Piece{
    private:
    bool CheckMoveKnight(Position NextPos){
        int DisCol = NextPos.GetCol() - this->pos.GetCol();
        int DisRow = NextPos.GetRow() - this->pos.GetRow();
        DisRow = abs(DisRow) , DisCol = abs(DisCol);
        if(DisCol == 0 || DisRow == 0) return false;
        else if((DisRow == 1 && DisCol == 2) || (DisRow == 2 && DisCol == 1)) return true;
    }

    public:
    void Move(Position NextPos){
        if(CheckMoveKnight(NextPos)){
            this->pos.SetPos(NextPos);
        }
    }
};

class Bishop : public Piece{
    public:
    void Move(Position NextPos){
        if(!CanMoveStraight(this->pos,NextPos) && CanMoveXeo(this->pos,NextPos)){
            this->pos.SetPos(NextPos);
        }
    }
};

class Queen : public Piece{
    public:
    void Move(Position NextPos){
        if(CanMoveStraight(this->pos,NextPos) || CanMoveXeo(this->pos,NextPos)){
            this->pos.SetPos(NextPos);
        }
    }
};

class King : public Piece{
    private:
    bool CheckMoveKing(Position NextPos){
        int DisCol = NextPos.GetCol() - this->pos.GetCol();
        int DisRow = NextPos.GetRow() - this->pos.GetRow();
        DisRow = abs(DisRow) , DisCol = abs(DisCol);
        if(DisRow <= 1 || DisCol <= 1) return true;
    }

    public:
    void Move(Position NextPos){
        if(CheckMoveKing(NextPos)){
            this->pos.SetPos(NextPos);
        }
    }
};