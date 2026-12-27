#pragma once
#include "Piece.h"
#include <iostream>
#include <cmath>

//Di Thang
bool CanMoveStraight(int CurRow, int CurCol, int NextRow, int NextCol, Piece* Board[8][8]){
    if(CurRow == NextRow){
        if(CurCol < NextCol){
            for(int i = CurCol + 1 ; i < NextCol; i++){
                if(Board[CurRow][i] != nullptr) return false;
            }
        }
        else if(CurCol > NextCol){
            for(int i = CurCol - 1 ; i > NextCol; i--){
                if(Board[CurRow][i] != nullptr) return false;
            }
        }
    }else if(CurCol == NextCol){
        if(CurRow < NextRow){
            for(int i = CurRow + 1 ; i < NextRow; i++){
                if(Board[i][CurCol] != nullptr) return false;
            }
        }
        else if(CurRow > NextRow){
            for(int i = CurRow - 1 ; i > NextRow; i--){
                if(Board[i][CurCol] != nullptr) return false;
            }
        }
    } 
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
        int DisCol = NextCol - CurCol;
        int DisRow = NextRow - CurRow;
        Piece* target = Board[NextRow][NextCol];
        if(this->GetColor() == Color::WHITE){    
            if(CurRow == 6 && DisRow == -2 && DisCol == 0){
                if(Board[CurRow - 1][CurCol] == nullptr && target == nullptr)
                return true;
            }
            else if(DisRow == -1 && DisCol == 0){
                if(target == nullptr) return true;
            }
            if(DisRow == -1 && (DisCol == 1 || DisCol == -1)){
                if(target != nullptr && target->GetColor() != this->GetColor())
                return true;
            }
        }
        else if(this->GetColor() == Color::BLACK){
            if(CurRow == 1 && DisRow == 2 && DisCol == 0){
                if(Board[CurRow + 1][CurCol] == nullptr && target == nullptr)
                return true;
            }
            else if(DisRow == 1 && DisCol == 0){
                if(target == nullptr) return true;
            }
            if(DisRow == -1 && (DisCol == 1 || DisCol == -1)){
                if(target != nullptr && target->GetColor() != this->GetColor())
                    return true;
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
    bool CheckValStraight(int CurRow, int CurCol, int NextRow, int NextCol){
        if(CurRow == NextRow){
            if(CurCol < NextCol){
                for(int i = CurCol ; i < NextCol; i++){
                    if(Board[CurRow][i] != nullptr) return false;
                }
            }
            else if(CurCol > NextCol){
                for(int i = CurCol ; i > NextCol; i--){
                    if(Board[CurRow][i] != nullptr) return false;
                }
            }
        }else if(CurCol == NextCol){
            if(CurRow < NextRow){
                for(int i = CurRow ; i < NextRow; i++){
                    if(Board[i][CurCol] != nullptr) return false;
                }
            }
            else if(CurRow > NextRow){
                for(int i = CurRow ; i > NextRow; i--){
                    if(Board[i][CurCol] != nullptr) return false;
                }
            }
        } 
        return true;      
    }
    bool CheckMove(int CurRow, int CurCol, int NextRow, int NextCol){
        if(CanMoveStraight(CurRow,CurCol,NextRow,NextCol,Board)) return true;
        return false;
    }
};

class Knight : public Piece{
    public:
    Knight(){
        this->NameP = "Knight";
    }
    bool CheckMove(int CurRow, int CurCol, int NextRow, int NextCol){
        if (Board == nullptr) return false;
        int DisCol = NextCol - CurCol;
        int DisRow = NextRow - CurRow;
        DisRow = abs(DisRow) , DisCol = abs(DisCol);
        if((DisRow == 1 && DisCol == 2) || (DisRow == 2 && DisCol == 1)) return true;
        return false;
    }
};

class Bishop : public Piece{
    public:
    Bishop(){
        this->NameP = "Bishop";
    }
    bool CheckMove(int CurRow, int CurCol, int NextRow, int NextCol){
        if(CanMoveXeo(CurRow,CurCol,NextRow,NextCol)) return true;
        return false;
    }
};

class Queen : public Piece{
    public:
    Queen(){
        this->NameP = "Queen";
    }
    bool CheckMove(int CurRow, int CurCol, int NextRow, int NextCol){
        Piece* target = Board[NextRow][NextCol];
        int DisCol = NextCol - CurCol;
        int DisRow = NextRow - CurRow;
        DisRow = abs(DisRow) , DisCol = abs(DisCol);
        bool DiXungQuanh = (DisRow == 1) || (DisCol == 1) || !(target->GetColor() == this->GetColor());
        if(CanMoveStraight(CurRow,CurCol,NextRow,NextCol,Board) || CanMoveXeo(CurRow,CurCol,NextRow,NextCol)) return true;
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
        bool CanMove = (Board[NextRow][NextCol]->GetColor() != this->GetColor()) && (Board[NextRow][NextCol] != nullptr);
        if((DisRow <= 1 || DisCol <= 1) && CanMove) return true;
        return false;
    }
};