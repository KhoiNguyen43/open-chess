#pragma once
#include "Piece.h"
#include <cmath>

//Di Thang
bool CanMoveStraight(int CurRow, int CurCol, int NextRow, int NextCol){
    if(CurRow == NextRow || CurCol == NextCol) return true;
    return false;
}

//Di Xeo
bool CanMoveXeo(int CurRow, int CurCol, int NextRow, int NextCol){
        int DisCol = NextCol - CurCol;
        int DisRow = NextRow - CurRow;
        DisRow = abs(DisRow) , DisCol = abs(DisCol);
        if(DisCol == DisRow) return true;
        return false;
}

class Pawn : public Piece{
    public:
    Pawn(){
        this->NameP = "Pawn";
    }

    bool CheckMove(int CurRow, int CurCol, int NextRow, int NextCol){
        if(this->col == Color::WHITE){
            if(CurRow <= NextCol) return false;
            else if((CurCol - 1 == NextRow) && (CurCol == NextCol) && Board[NextRow][NextCol] == nullptr) return true;
            else if((Board[CurRow-1][CurCol-1] == nullptr || Board[CurRow-1][CurCol+1] == nullptr)) return true;
            else if(CurRow == 6){
                if((CurCol + 2 == NextRow) && (CurCol == NextCol)) return true;
            }
        }
        else if(this->col == Color::BLACK){
            if(CurRow >= NextRow) return false;
            else if((CurRow + 1 == NextRow) && (CurCol == NextCol) && Board[NextRow][NextCol] == nullptr) return true;
            else if(Board[CurRow+1][CurCol-1] == nullptr || Board[CurRow+1][CurCol+1] == nullptr) return true;
            else if(CurRow == 1){
                if((CurCol + 2 == NextRow) && (CurCol == NextCol)) return true;
            }
        }
        return false;
    }

};

class Rook : public Piece{   
    public:
    Rook(){
        this->NameP = "Rook";
    }
    bool CheckMove(int CurRow, int CurCol, int NextRow, int NextCol){
        if(CanMoveStraight(CurRow,CurCol,NextRow,NextCol)) return true;
        return false;
    }
};

class Knight : public Piece{
    public:
    Knight(){
        this->NameP = "Knight";
    }
    bool CheckMove(int CurRow, int CurCol, int NextRow, int NextCol){
        int DisCol = NextCol - CurCol;
        int DisRow = NextRow - CurRow;
        DisRow = abs(DisRow) , DisCol = abs(DisCol);
        if(DisCol == 0 || DisRow == 0) return false;
        else if((DisRow == 1 && DisCol == 2) || (DisRow == 2 && DisCol == 1)) return true;
        return false;
    }

};

class Bishop : public Piece{
    public:
    Bishop(){
        this->NameP = "Bishop";
    }
    bool CheckMove(int CurRow, int CurCol, int NextRow, int NextCol){
        if(!CanMoveStraight(CurRow,CurCol,NextRow,NextCol) && CanMoveXeo(CurRow,CurCol,NextRow,NextCol)) return true;
        return false;
    }
};

class Queen : public Piece{
    public:
    Queen(){
        this->NameP = "Queen";
    }
    bool CheckMove(int CurRow, int CurCol, int NextRow, int NextCol){
        if(CanMoveStraight(CurRow,CurCol,NextRow,NextCol) || CanMoveXeo(CurRow,CurCol,NextRow,NextCol)) return true;
        return false;
    }
};

class King : public Piece{
    public:
    King(){
        this->NameP = "King";
    }
    bool CheckMove(int CurRow, int CurCol, int NextRow, int NextCol){
        int DisCol = NextCol - CurCol;
        int DisRow = NextRow - CurRow;
        DisRow = abs(DisRow) , DisCol = abs(DisCol);
        if(DisRow <= 1 || DisCol <= 1) return true;
        return false;
    }
};