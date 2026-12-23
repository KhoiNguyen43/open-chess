#pragma once
#include "Position.h"

enum class Color{
    BLACK,
    WHITE
};

class Piece {
    protected:
    Position pos;
    Color col;

    public:
    Piece() = default;
    Piece(Color c, Position p = {});

    void SetColor(Color c){
        col = c;
    }
    Position GetPos(){
        return pos;
    }
    void move();
};