//
// Created by vernonkoohx on 04/04/2023.
//
#include <iostream>
#include <bitset>
using namespace std;
class programCounter {

private:
    bitset<32> address =0;
    bitset<32> incrementSize = 4;

public:
    void increment() {
        address = address.to_ulong() + incrementSize.to_ulong();
    }

    void setaddress(bitset<32> newaddress){
        address= newaddress;
    }

    bitset<32> getaddress(){
        return address;
    }

    void resetPC(){
        address = 0;
    }

};
