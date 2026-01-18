//
// Created by vernonkoohx on 08/04/2023.
//
#include <iostream>
#include <bitset>
#include <unordered_map>
using namespace std;

class ALU
{
public:

    bitset<32> get_result (string ALU_control_input, bitset<32> A, bitset<32> B,bitset<5>shamt)
    {
        int num1,num2;

        if(ALU_control_input == "0010"){ //add
            num1=stoll(A.to_string(),0,2); //convert bitset to integer while preserving sign
            num2=stoll(B.to_string(),0,2);// convert bitset to integer while preserving sign
            result=num1 + num2; //do addition and convert the result into bitset type
        }

        else if (ALU_control_input=="0110"){ //subtract

            num1=stoll(A.to_string(),0,2); //convert bitset to integer while preserving sign
            num2=stoll(B.to_string(),0,2);// convert bitset to integer while preserving sign
            result=num1 - num2; //do addition and convert the result into bitset type

            if(result == 0){
                 zeroFlag=1;
            }
        }

        else if (ALU_control_input == "0000"){ //AND
            result = A&B;
        }

        else if (ALU_control_input=="0001"){ //OR
            result=A|B;
        }

        else if (ALU_control_input=="0111"){ //set-on-less-than

            num1=stoll(A.to_string(),0,2); //convert bitset to integer while preserving sign
            num2=stoll(B.to_string(),0,2);// convert bitset to integer while preserving sign
            result = num1<num2;
        }

        else if (ALU_control_input == "1100"){ //NOR
            result = ~(A|B);
        }

        else if (ALU_control_input == "0011"){ //XOR
            result = A^B;
        }

        return result;
    }
private:
    bitset<32> result;
    bool zeroFlag=0;

};
