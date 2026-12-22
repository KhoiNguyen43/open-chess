#pragma once

class Position{
    int row, column;
    
    public:
        void SetPos(int row, int column){
            this->column = column;
            this->row = row;
        }

        int GetPos(int column, int row){
            return column,row;
        }

        int GetCol(int column){
            return column;
        }

        int GetRow(int row){
            return row;
        }
};