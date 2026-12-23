#pragma once
#include <iostream>
#include "Board.h"
#include "Piece.h"

int Start(){
    while(true){
        int select = 0;
        std::cout << "----------------------Chess Board-----------------------------" << std::endl;
        std::cout << "1.Bat Dau Danh Co" << std::endl;
        std::cout << "2.Ket thuc tro choi" << std:: endl;
        std::cout << "--------------------------------------------------------------" << std::endl;
        std::cout << "Nhap Lua Chon cua ban :";
        std::cin >> select;
        int c = 0;
        while(select < 1 && select > 2){
            std::cout << "Vui long nhap lai: ";
            std::cin >> select;
            c++;
            if(c == 3){
                std::cout << "Cam on ban da choi!";
                return 0;
            }
        }

        switch (select)
        {
        case 1:
            int CountTurn = 1;
            while(true){
                BoardChess().ShowChessBoard();
            } 
        case 2:
            std::cout << "Cam on ban da choi!";
            return 0;
        }
    }
}