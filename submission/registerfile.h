//
// Created by vernonkoohx on 08/04/2023.
//

#include <vector>
#include <unordered_map>
#include <map>
#include <string>
#include <iostream>
#include <bitset>

using namespace std;

string registerName [32] = {
        "$zero",
        "$at",
        "$v0",
        "$v1",
        "$a0",
        "$a1",
        "$a2",
        "$a3",
        "$t0",
        "$t1",
        "$t2",
        "$t3",
        "$t4",
        "$t5",
        "$t6",
        "$t7",
        "$s0",
        "$s1",
        "$s2",
        "$s3",
        "$s4",
        "$s5",
        "$s6",
        "$s7",
        "$t8",
        "$t9",
        "$k0",
        "$k1",
        "$gp",
        "$sp",
        "$fp",
        "$ra"
};

/*string registerContent [32] = {"0x00000000","0x00000000","0x00000000","0x00000000","0x00000000","0x00000000",
"0x00000000","0x00000000","0x00000000","0x00000000","0x00000000","0x00000000",
"0x00000000","0x00000000","0x00000000","0x00000000","0x00000000","0x00000000",
"0x00000000","0x00000000","0x00000000","0x00000000","0x00000000","0x00000000",
"0x00000000","0x00000000","0x00000000","0x00000000","0x00001800","0x00003ffc",
"0x00000000","0x00000000"};*/

unordered_map<std::string, char> hex_dict = {
        {"0000", '0'}, {"0001", '1'}, {"0010", '2'}, {"0011", '3'},
        {"0100", '4'}, {"0101", '5'}, {"0110", '6'}, {"0111", '7'},
        {"1000", '8'}, {"1001", '9'}, {"1010", 'a'}, {"1011", 'b'},
        {"1100", 'c'}, {"1101", 'd'}, {"1110", 'e'}, {"1111", 'f'}
};

string bintohex(string binarynum) {
    string machineCode_hex="0x";
    int startpos=0;

    int jump=4;
    while(startpos < binarynum.length()){
        string num=binarynum.substr(startpos,jump);
        machineCode_hex += hex_dict.at(num);
        startpos+=4;
    }
    return machineCode_hex;
}

class registerFile {

public:

    string registerContent [32] = {"0x00000000","0x00000000","0x00000000","0x00000000","0x00000000","0x00000000",
                                   "0x00000000","0x00000000","0x00000000","0x00000000","0x00000000","0x00000000",
                                   "0x00000000","0x00000000","0x00000000","0x00000000","0x00000000","0x00000000",
                                   "0x00000000","0x00000000","0x00000000","0x00000000","0x00000000","0x00000000",
                                   "0x00000000","0x00000000","0x00000000","0x00000000","0x00001800","0x00003ffc",
                                   "0x00000000","0x00000000"};

    void setregisterContent(int regAddr,bitset<32> newvalue){
        string hexValue = bintohex(newvalue.to_string());
        registerContent[regAddr] = hexValue;
       /* string registerName = registerMapping.at(regAddr);
        string hexValue = bintohex(newvalue.to_string());
        registerContent.at(registerName)=hexValue;*/
       // registerFileContent[regAddr]=newvalue;
    }

    bitset<32> getregisterContent(int regAddr){
       // cout<<regAddr<<endl;
        bitset<32>registerFileContent ( stoll(registerContent[regAddr],0,16));
        return registerFileContent;
       /* string registerName = registerMapping.at(regAddr);
        bitset<32>registerFileContent (stoi(registerContent.at(registerName),0,16));
        return registerFileContent;*/
      //  cout<<"Register value is "<<registerFileContent[regAddr]<<endl;
      //  return registerFileContent[regAddr];
    }

    void clearRegisterFile(){
        for(int i=0;i<32;i++) {
            if(registerName[i]=="$sp"){
                registerContent[i]="0x00003ffc";
            }
            else if(registerName[i] == "$gp"){
                registerContent[i]="0x00001800";
            }
            else{
                registerContent[i]="0x00000000";
            }

        }
    }




private:
   // bitset<32> registerFileContent[32] = {0}; //32 x 32 register files

};


