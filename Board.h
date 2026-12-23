#pragma once
#include "Pieces.h"

class BoardChess {
    private:
    Piece pieces;
    Piece* Board[8][8] = {nullptr};
    
    public:
        BoardChess(){
            //Quan Mau Den
            //Con Chot Den
            for(int i = 0 ; i < 8;i++){
                Board[1][i] = new Pawn();
            }
            for(int i = 0; i < 8;i++){
                if(i == 0 || i == 7) Board[0][i] = new Rook();
                if(i == 1 || i == 6) Board[0][i] = new Knight();
                if(i == 2 || i == 5) Board[0][i] = new Bishop();
                if(i == 3) Board[0][i] = new Queen();
                if(i == 4) Board[0][i] = new King();               
            }
            for(int i = 0; i < 2;i++){
                for(int j = 0; j < 8;j++){
                    Board[i][j]->SetColor(Color::BLACK);
                }
            }

            //Quan Mau trang
            //Con Chot Trang
            for(int i = 0 ; i < 8;i++){
                Board[6][i] = new Pawn();
            }
            for(int i = 0; i < 8;i++){
                if(i == 0 || i == 7) Board[7][i] = new Rook();
                if(i == 1 || i == 6) Board[7][i] = new Knight();
                if(i == 2 || i == 5) Board[7][i] = new Bishop();
                if(i == 3) Board[7][i] = new Queen();
                if(i == 4) Board[7][i] = new King();               
            }
            for(int i = 6; i <= 7;i++){
                for(int j = 0; j < 8;j++){
                    Board[i][j]->SetColor(Color::WHITE);
                }
            }
        }  
};