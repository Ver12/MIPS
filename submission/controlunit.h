//
// Created by vernonkoohx on 08/04/2023.
//

#include <bitset>
using namespace std;

class controlUnit {
public:
    int IorD=0;
    int MemRead=0;
    int MemWrite=0;
    int IRWrite=0;
    int RegDst=0;
    int RegWrite=0;
    int ALUSrcA=0;
    int ALUSrcB=0;
    int MemtoReg=0;

    void clearControlSignal(){
         IorD=0;
         MemRead=0;
         MemWrite=0;
         IRWrite=0;
         RegDst=0;
         RegWrite=0;
         ALUSrcA=0;
         ALUSrcB=0;
         MemtoReg=0;
    }

    void setControlSignal(string opcode){
        //add
        if(opcode == "000000"){
            RegDst=1;
            ALUSrcA=1;
            ALUSrcB=0;
            RegWrite=1;
        }
        //addi
        else if (opcode == "001000"){
            RegDst=0;
            ALUSrcA=1;
            ALUSrcB=2;
            RegWrite=1;
        }
        //lw
        else if(opcode == "100011"){
            RegDst=0; //rt
            ALUSrcA=1;
            ALUSrcB=2;
            MemRead=1;
        }
        //sw
        else if(opcode == "101011"){
            RegDst=0;
            ALUSrcA=1;
            ALUSrcB=2;
            MemWrite=1;
        }
        //beq
        else if(opcode == "000100"){
            RegDst=0;
            ALUSrcA=1;
            ALUSrcB=0;
        }
    }
};


