//
// Created by vernonkoohx on 08/04/2023.
//
#include <vector>
#include <bitset>
//#define  instructionMemorySize 12288
//#define dynamicMemorySize 4096
#define MemorySize 16384
using namespace std;

class Memory {

public:

    int subsize=8;

    Memory(){
        MemorySpace.resize(MemorySize);

        //initialise memory content
        int i = 5;
        bitset<32> address = 12288; //0x3000
        bitset<32> value = 1;

        while(i != 0){
            storetoMemory(address,value);
            address = address.to_ulong() +4;
            value = value.to_ulong() + 1;
            i--;
        }

    }

    //load instructions into instruction Memory
    //instruction is 32 bits, but memory is 8 bits, so need to break down 32 bits into 4 bits
    void loadInstruction(vector<bitset<32>>instructionsLine){
        // instructionMemory.resize(instructionMemorySize);
        //instructionMemory.clear();
        MemorySpace.clear();

        //Instruction is 32 bits but memory is only 8 bits
        for (bitset<32> instruction: instructionsLine) {
            string instruc = instruction.to_string();
            int i = 0;
            while (i < 32) {
                string substring = instruc.substr(i, subsize);
                bitset<8> substring_bin(substring);
                //stor substring of 8 bits in memory
                MemorySpace.push_back(substring_bin);
                i += subsize;
            }
        }
    }

    bitset<32> getInstruction (bitset<32> pcAddr)
    {
        // Combine four 8 bits sub instruction into a 32 bits instruction
        // 1 word is 32 bits
        //return result as 32 bits
        bitset<32> Instruction(0);
        for (int i = 0; i < 4; i++) {
            Instruction <<= 8;                    //a instruction have 32 bit
            Instruction =Instruction.to_ulong()+ MemorySpace[pcAddr.to_ulong()+i].to_ulong() ;
        }
        return Instruction;
    }

    bitset<32> loadFromMemory(bitset <32> memAddr){
        //  bitset<32> dataMemAddr = memAddr.to_ulong()-4096;
        bitset<32> memData(0);
        for (int i = 0; i < 4; i++) {
            memData <<= 8;                    //a instruction have 32 bit
            memData =memData.to_ulong()+ MemorySpace[memAddr.to_ulong()+i].to_ulong() ;
        }
        return memData;
    }

    void storetoMemory(bitset<32> memAddr,bitset<32> newData){
        string instruc = newData.to_string();
        int i = 0;
        int j=0;
        while (i < 32) {
            string substring = instruc.substr(i, subsize);
            bitset<8> substring_bin(substring);
            MemorySpace[memAddr.to_ulong()+j]=substring_bin;
            i += subsize;
            j++;
        }
    }

    void clearMemory(){
        MemorySpace.clear();
    }


private:
    vector <bitset<8> > MemorySpace;

};


