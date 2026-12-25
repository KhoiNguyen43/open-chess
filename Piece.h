#pragma once
#include "Position.h"

enum class Color{
    BLACK,
    WHITE
};

class Piece {
    protected:
    std::string NameP;
    Position pos;
    Color col;
    Piece* (*Board)[8] = nullptr;

    public:
    Piece() = default;
    Piece(Color c, std::string namep = {});

    void SetColor(Color c){
        col = c;
    }

    Color GetColor(){
        return col;
    }

    std::string GetName(){
       return NameP; 
    }

    void SetBoard(Piece* (*b)[8]) {
        this->Board = b;
    }

    virtual bool CheckMove(int CurRow, int CurCol, int NextRow, int NextCol){
        return false;
    }  
};