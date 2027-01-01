#pragma once
#include "Pieces.h"
#include <iomanip>
#include <string>
#include <iostream>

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

            for (int i = 0; i < 8; i++) {
                for (int j = 0; j < 8; j++) {
                    if (Board[i][j] != nullptr) {
                        Board[i][j]->SetBoard(Board);
                    }
                }
            }
        }

    void ShowChessBoard() {
        const int CELL_W = 10;
        const int SLOT_W = CELL_W + 3;           // "| " + 10 ký tự + " " = 13 ký tự
        const int LEFT_PAD = (SLOT_W + 1) / 2;   // 7 ký tự (đẩy số cột vào giữa ô)
        const int RIGHT_PAD = SLOT_W - LEFT_PAD; // 6 khoảng trắng bù phần còn lại

        for (int i = 0; i < 8; i++) {
            std::cout << (i + 1);
            for (int j = 0; j < 8; j++) {
                std::string cell = "";
                if (Board[i][j] != nullptr) {
                    if (Board[i][j]->GetColor() == Color::BLACK) {
                        cell = Board[i][j]->GetName() + " - B";
                    }
                    else if (Board[i][j]->GetColor() == Color::WHITE) {
                        cell = Board[i][j]->GetName() + " - W";
                    }
                }
                std::cout << "| " << std::left << std::setw(CELL_W) << cell << " ";
            }
            std::cout << "|\n";
        }

        // Đường kẻ ngang phân cách bàn cờ với dãy số bên dưới
        std::string border = " +";
        for (int j = 0; j < 8; j++) {
            border += std::string(CELL_W + 2, '-') + "+";
        }
        std::cout << border << "\n";

        // Dãy số cột 1..8 căn giữa dưới mỗi ô
        std::cout << " "; // Chừa 1 dấu cách khớp với cột số hàng 1..8 bên trái
        for (int j = 0; j < 8; j++) {
            std::cout << std::right << std::setw(LEFT_PAD) << (j + 1) << std::setw(RIGHT_PAD) << "";
        }
        std::cout << "\n";
    }
    
    void CheckPhongHau(int Row, int Col){
        Color co = Board[Row][Col]->GetColor();
        if(Board[Row][Col]->GetName() == "Pawn"){
            if((co == Color::WHITE && Row == 0) || (co == Color::BLACK && Row == 7)){
                // delete[] Board[Row][Col];
                Queen* q = new Queen();
                q->SetColor(co);
                Board[Row][Col] = q;
                Board[Row][Col]->SetBoard(Board);
            }
        }
    }
        
    Piece* GetPiece(int Row, int Col){
        if(Row < 0 || Row > 8 || Col < 0 || Col > 8) return nullptr;
        return Board[Row][Col];
    }

    bool MovePiece(int CurRow, int CurCol, int NextRow, int NextCol) {
        Piece* current = GetPiece(CurRow, CurCol);
        if(Board[CurRow][CurCol] == nullptr){
            return false;
        }
        if(NextRow < 0 || NextRow > 8 || NextCol < 0 || NextCol > 8) return false;
        if(CurRow == NextRow && CurCol == NextCol) return false;

        if (!current->CheckMove(CurRow,CurCol,NextRow,NextCol)) {
            bool canMove = current->CheckMove(CurRow,CurCol,NextRow,NextCol);
            return false;
        }

        if(!((Board[NextRow][NextCol] != nullptr && Board[NextRow][NextCol]->GetColor() != Board[CurRow][CurCol]->GetColor()) || (Board[NextRow][NextCol] == nullptr))) return false;

        Board[NextRow][NextCol] = current;
        if(NextRow == 7 || NextRow == 0) CheckPhongHau(NextRow,NextCol);
        Board[CurRow][CurCol] = nullptr;
        return true;
    }
};