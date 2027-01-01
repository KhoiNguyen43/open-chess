#pragma once
#include <iostream>
#include "Board.h"
#include "Piece.h"

int PlayingChess();

int Start(){
    while(true){
        int select = 0;
        std::cout << "-------------------------Chess Board--------------------------\n";
        std::cout << "1.Bat Dau Danh Co\n";
        std::cout << "2.Ket thuc tro choi\n";
        std::cout << "--------------------------------------------------------------\n";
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
        case 1:{
            PlayingChess();
            break;
        }
        case 2:
            std::cout << "Cam on ban da choi!\n";
            return 0;
        }
    }
}

int PlayingChess(){
    BoardChess board;
    int CountTurn = 1;
    
    while(true){
        int Select = 0;
        bool LuotQuanTrang = (CountTurn % 2 != 0);
        std::cout << "--------------------------------------------------------------\n"; 
        if(LuotQuanTrang) std::cout << "Luot " << CountTurn << " - Quan Trang Di\n";
        else std::cout << "Luot " << CountTurn << " - Quan Den Di\n";
        board.ShowChessBoard();
        std::cout << "\n1.Choi Tiep\n";
        std::cout << "2.Dau Hang\n";
        std::cout << "Nhap Lua Chon Cua Ban: ";
        std::cin >> Select;
        int cr = 0, cc = 0 , nr = 0 , nc = 0;
        switch (Select)
            {
            case 1:{
                while(true){
                std::cout << "--------------------------------------------------------------\n";
                std::cout << "Nhap vi tri Quan ban muon di(Nhap Dong Cot): ";
                std::cin >> cr >> cc;
                Piece* CurTurn = board.GetPiece((cr-1),(cc-1));
                if(CurTurn == nullptr){
                    std::cout << "Vi tri dang bi trong\n";
                    break;
                }
                bool DungMau = (LuotQuanTrang && CurTurn->GetColor() == Color::WHITE) || (!LuotQuanTrang && CurTurn->GetColor() == Color::BLACK);
                if(DungMau){
                    std::cout << "Ban dang chon quan: " << CurTurn->GetName() << " - " << cr << "/" << cc << std::endl;
                    std::cout << "Nhap vi tri ban muon di(Nhap so Dong-Cot): ";
                    std::cin >> nr >> nc;
                    if(board.MovePiece(cr-1,cc-1,nr-1,nc-1)){
                        CountTurn++;
                        break;
                    }else std::cout << "Vi tri khong hop le!\n";
                }else{
                    std::cout << "Vui Long Chon Dung Quan Cua Ban!\n";
                }
            }        
            break;
            }
            case 2:
                if(LuotQuanTrang) std::cout << "Quan Trang Dau Hang\n";
                else std::cout << "Quan Den Dau Hang\n";
                return 0;
            default:
                std::cout << "Vui Long Nhap Dung!\n";;
                break;
            }                   
    } 
    return 0;
}