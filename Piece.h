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

    public:
    Piece() = default;
    Piece(Color c, Position p, std::string namep = {});

    void SetColor(Color c){
        col = c;
    }

    Color GetColor(){
        return col;
    }

    Position GetPos(){
        return pos;
    }

    std::string GetName(){
       return NameP; 
    }

    void move();
};