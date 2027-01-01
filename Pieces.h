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

//Di Diagonal
bool CanMoveDiagonal(int CurRow, int CurCol, int NextRow, int NextCol, Piece* Board[8][8]){
        // if(CurRow == NextRow || CurCol == NextCol) return false;
        int DisCol = NextCol - CurCol;
        int DisRow = NextRow - CurRow;
        DisRow = abs(DisRow) , DisCol = abs(DisCol);
        if(DisCol == DisRow){
            if(CurRow < NextRow && CurCol < NextCol){
                    int r = CurRow + 1;
                    int c = CurCol + 1;
                for(int i = 1 ; i <= DisCol; i++){
                    if(Board[r][c] != nullptr) return false;
                    r++; 
                    c++;
                    
                }
            }
            else if(CurRow < NextRow && CurCol > NextCol){
                    int r = CurRow + 1;
                    int c = CurCol - 1;
                for(int i = 1 ; i <= DisCol; i++){
                    if(Board[r][c] != nullptr) return false;
                    r++; 
                    c--;
                }
            }
            else if(CurRow > NextRow && CurCol < NextCol){
                    int r = CurRow - 1;
                    int c = CurCol + 1;
                for(int i = 1 ; i <= DisCol; i++){
                    if(Board[r][c] != nullptr) return false;
                    r--; 
                    c++;
                }
            }
            else if(CurRow > NextRow && CurCol > NextCol){
                    int r = CurRow - 1;
                    int c = CurCol - 1;
                for(int i = 1 ; i <= DisCol; i++){
                    if(Board[r][c] != nullptr) return false;
                    r--; 
                    c--;
                }
            }
            return true;
        }
        return false;
}

bool CanMoveAround(int CurRow, int CurCol, int NextRow, int NextCol){
    int DisCol = NextCol - CurCol;
    int DisRow = NextRow - CurRow;
    DisRow = abs(DisRow) , DisCol = abs(DisCol);
    if((DisRow == 0 && DisCol == 1) || (DisRow == 1 && DisCol == 0) || (DisCol == 1 && DisRow == 1)) return true;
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
        std::cout << (Board == nullptr);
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
        if(CanMoveDiagonal(CurRow,CurCol,NextRow,NextCol,Board)) return true;
        return false;
    }
};

class Queen : public Piece{
    public:
    Queen(){
        this->NameP = "Queen";
    }
    bool CheckMove(int CurRow, int CurCol, int NextRow, int NextCol){
        bool canMoveStraight = CanMoveStraight(CurRow, CurCol, NextRow, NextCol, Board);
        bool canMoveDiagonal = CanMoveDiagonal(CurRow, CurCol, NextRow, NextCol, Board);
        if(canMoveStraight || canMoveDiagonal) return true;
        return false;
    }
};

class King : public Piece{
    public:
    King(){
        this->NameP = "King";
    }
    bool CheckMove(int CurRow, int CurCol, int NextRow, int NextCol){
        if(CanMoveAround(CurRow,CurCol,NextRow,NextCol)) return true;
        Piece* target = Board[CurRow][CurCol];
        // if(target->GetColor() == Color::WHITE){
        //     bool CheckNull = (Board[7][5] == nullptr) && (Board[7][6] == nullptr);

        // }
        return false;
    }
};