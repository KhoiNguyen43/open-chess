#pragma once
#include "Pieces.h"
#include <iomanip>
#include <string>

class BoardChess {
    private:
    Piece pieces;
    Piece* Board[8][8] = {nullptr};
    
    public:
        //Build Quan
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
        
        void ShowChessBoard(){
            const int CELL_W = 10;
            for(int i = 0; i < 8 ;i++){
                std::cout << (i+1);
                for(int j = 0 ; j < 8 ;j++){
                    std::string cell = "";
                    if (Board[i][j] != nullptr) {
                        if (Board[i][j]->GetColor() == Color::BLACK) {
                            cell = Board[i][j]->GetName() + " - B";
                        }
                        else if (Board[i][j]->GetColor() == Color::WHITE) {
                            cell = Board[i][j]->GetName() + " - W"; // Bỏ dấu cách thừa sau W
                        }
                    }
                    std::cout << "| " << std::left << std::setw(CELL_W) << cell << " ";
                }
                std::cout << "|\n";
            }
        }  
        
};