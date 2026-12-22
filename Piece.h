#pragma once
#include "Position.h"

enum class Color{
    BLACK,
    WHITE
};

class Piece {
    Position pos;
    Color col;

    void move();
};