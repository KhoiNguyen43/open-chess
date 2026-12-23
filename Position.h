#pragma once

class Position{
    protected:
    int row, column;
    
    public:
        void SetPos(Position pos){
            this->column = pos.column;
            this->row = pos.row;
        }

        int GetCol(){
            return this->column;
        }

        int GetRow(){
            return this->row;
        }
};