#include <string>
#include <iostream>
#include <fstream>
#include "submission.h"
#include <string.h>
#include <vector>
#include <cstring>
#include <unordered_map>
#include <algorithm>
#include <sstream>
#include <bitset>
#include "pc.h"
#include "registerfile.h"
#include "Memory.h"
#include "alu.h"
#include "controlunit.h"

using namespace std;

unordered_map<string, char> instructionSet{
        {"addi", 'I'},
        {"add",  'R'},
        {"sub",  'R'},
        {"or",   'R'},
        {"xor",  'R'},
        {"nor",  'R'},
        {"and",'R'},
        {"j",    'J'},
        {"jr",   'R'},
        {"beq",  'I'},
        {"lw",   'I'},
        {"sw",   'I'},
        {"slt", 'R'},
        {"bne",  'I'}
};

unordered_map<string, string> registerTable{
        {"$zero", "00000"},
        {"$at", "00001"},
        {"$v0", "00010"},
        {"$v1", "00011"},
        {"$a0", "00100"},
        {"$a1", "00101"},
        {"$a2", "00110"},
        {"$a3", "00111"},

        {"$t0", "01000"},
        {"$t1", "01001"},
        {"$t2", "01010"},
        {"$t3", "01011"},
        {"$t4", "01100"},
        {"$t5", "01101"},
        {"$t6", "01110"},
        {"$t7", "01111"},

        {"$s0",   "10000"},
        {"$s1",   "10001"},
        {"$s2",   "10010"},
        {"$s3",   "10011"},
        {"$s4",   "10100"},
        {"$s5",   "10101"},
        {"$s6",   "10110"},
        {"$s7",   "10111"},

        {"$t8", "11000"},
        {"$t9", "11001"},

        {"$k0", "11010"},
        {"$k1", "11011"},

        {"$gp", "11100"},
        {"$sp", "11101"},

        {"$fp", "11110"},
        {"$ra", "11111"}

};

unordered_map<string, string> opcodeTable{
        {"addi", "001000"},
        {"add",  "000000"},
        {"sub",  "000000"},
        {"or",   "000000"},
        {"xor",  "000000"},
        {"nor",  "000000"},
        {"and","000000"},
        {"j",    "000010"},
        {"jr",   "000000"},
        {"beq",  "000100"},
        {"bne",  "000101"},
        {"lw",   "100011"},
        {"sw",   "101011"},
        {"slt","000000"}
};
unordered_map<string,string>funcFieldTable{
        {"addi", "001000"},
        {"add",  "100000"},
        {"sub",  "100010"},
        {"or",   "100101"},
        {"xor",  "100110"},
        {"nor",  "100111"},
        {"and","100100"},
        {"j",    "000010"},
        {"jr",   "001000"},
        {"beq",  "001000"},
        {"bne",  "001000"},
        {"lw",   "001000"},
        {"sw",   "001000"},
        {"slt","101010"}
};

unordered_map<string,string>ALUControlTable{
        {"100100","0000"}, //and
        {"100101","0001"}, //or
        { "100000","0010"}, //add
        {"100010","0110"}, //sub
        {"101010","0111"}, //set less than
        {"100111","1100"}, //nor
        {"100110","0011"} //xor

};


vector<string> AssemblyLine;
vector <bitset<32>> instructionsLine;

bitset<32> signextend(bitset<16> immediate){
    bitset <32> temp =(immediate.to_ulong());
    if(immediate[31-16]==1) { //if the MSB of 16 bit is 1
        string extension;
        for (int i = 0; i < 16; i++) {
            extension += "1";
        }
        bitset<32> extensionbit(extension);
        extensionbit = extensionbit << 16;
        temp = temp | extensionbit;
    }
    return temp;
}

//the four registers for multicycle
bitset<32> A;
bitset<32> B;
bitset<32> IR;
bitset<32>MDR;
bitset<32> ALU_out;

bitset<5> RegDst[2];
bitset<32> ALUSrcA[2];
bitset<32> ALUSrcB[4];

registerFile rf; //initialise register file
ALU alu;
controlUnit cu;
programCounter pc;
Memory m;

string ALU_control_input;

int numberofCycle=5;

void writeBack(){
    rf.setregisterContent(RegDst[cu.RegDst].to_ulong(),MDR);//rt,MDR
}

void memory(bitset<32>result){
    bitset<5> destinationRegister = RegDst[cu.RegDst]; //select between rt or rd as destination register
    //R-type
    if(cu.RegDst==1 && cu.RegWrite==1){
        rf.setregisterContent(destinationRegister.to_ulong(),ALU_out); //set rd to ALU result
    }
        //addi
    else if(cu.RegDst==0 && cu.RegWrite==1){
        rf.setregisterContent(destinationRegister.to_ulong(),ALU_out);
    }
        //sw
    else if(cu.MemWrite==1){
        m.storetoMemory(ALU_out,B);
    }
        //lw
    else if (cu.MemRead==1 ){
        MDR=m.loadFromMemory(ALU_out);
    }
}


void execute(bitset<32> A,bitset<32>B) {
    string opcode = IR.to_string().substr(0, 6); //get opcode
    string funct = IR.to_string().substr(26,6);
    //  cout << "Opcode is " << opcode << endl;

    //R-type jump (jr)
    if(opcode == "000000" && funct == "001000"){
        pc.setaddress(ALUSrcA[cu.ALUSrcA]);
        numberofCycle = 3;
    }

    //if R-type
    else if (opcode == "000000") {
        // cout << "R-type " << endl;
        bitset<5> rd(IR.to_string().substr(16, 5));
        // regdest = rd;
        bitset<5> shamt(IR.to_string().substr(21, 5));
        bitset<6> funct(IR.to_string().substr(26, 6)); //get the function bits in R-type instructions
        //   cout<<"func is "<<funct<<endl;
        ALU_control_input = ALUControlTable.at(funct.to_string()); // based on the function bits, the ALU control input is selected
        ALU_out = alu.get_result(ALU_control_input, ALUSrcA[cu.ALUSrcA], ALUSrcB[cu.ALUSrcB],shamt);
        //  cout << "ALU result is " << ALU_out << endl;
        numberofCycle = 4;
    }
        //addi
    else if (opcode == "001000") {
        //   cout << "I type" << endl;
        ALU_control_input = "0010"; //perform addition
        ALU_out = alu.get_result(ALU_control_input, ALUSrcA[cu.ALUSrcA], ALUSrcB[cu.ALUSrcB],0);
        //   cout << "ALU result is " << ALU_out << endl;
        numberofCycle = 4;
    }

        //lw
    else if (opcode == "100011"){
        //   cout<<"I-type load word"<<endl;
        ALU_control_input = "0010";
        ALU_out=alu.get_result(ALU_control_input,ALUSrcA[cu.ALUSrcA],ALUSrcB[cu.ALUSrcB],0);
        //  cout << "ALU result is " << ALU_out << endl;
        numberofCycle = 5;
    }

        //sw
    else if (opcode == "101011"){
        //    cout<<"I-type store word"<<endl;
        ALU_control_input = "0010";
        ALU_out=alu.get_result(ALU_control_input,ALUSrcA[cu.ALUSrcA],ALUSrcB[cu.ALUSrcB],0);
        //   cout << "ALU result is " << ALU_out << endl;
        numberofCycle = 4;
    }

        //beq
    else if (opcode == "000100"){
        // cout<<"I-type branch equal"<<endl;
        //  cout << "ALU result is " << ALU_out << endl;
        if(A==B){
            pc.setaddress(ALU_out.to_ulong());
        }
        numberofCycle = 3;
    }

        //bne
    else if (opcode == "000101"){
        //cout<<"I-type branch not equal"<<endl;
        //  cout << "ALU result is " << ALU_out << endl;
        if(A != B){
            pc.setaddress(ALU_out.to_ulong());
        }
        numberofCycle = 3;
    }

        //jump
    else if (opcode == "000010"){
      //  cout<<"Jump "<<endl;
        bitset<32>pcAddress(pc.getaddress());
        string pcAddressMSB = pcAddress.to_string().substr(0,4);
        bitset<32>pcAddressMSB_bit (pcAddressMSB) ;
        pcAddressMSB_bit = pcAddressMSB_bit << 28;
        string instruction_str=IR.to_string().substr(6,26);
        bitset<32> instruction_bit (instruction_str);
        instruction_bit = instruction_bit << 2;
        bitset<32> jumpAddress = pcAddressMSB_bit | instruction_bit;
        pc.setaddress(jumpAddress.to_ulong());
        numberofCycle=3;
    }


}

void decode (){
    bitset<5>rs(IR.to_string().substr(6,5)); //address of rs
    bitset<5>rt(IR.to_string().substr(11,5)); //address of rt
    bitset<5>rd (IR.to_string().substr(16,5));
    bitset<16>immediate(IR.to_string().substr(16,16));

    //set control unit control signal
    cu.clearControlSignal();
    cu.setControlSignal(IR.to_string().substr(0,6));

    A=rf.getregisterContent(rs.to_ulong()); //read rs from register file
    B=rf.getregisterContent(rt.to_ulong()); //read rt from register file

    bitset<32> pcAddress(pc.getaddress());
    bitset<32> relativeBranch = signextend(immediate) << 2;

    RegDst[0]=rt;
    RegDst[1]=rd;

    ALUSrcA[0]=bitset<32>(pc.getaddress());
    ALUSrcA[1]=A;

    ALUSrcB[0]=B;
    ALUSrcB[1]=bitset<32>(4);
    ALUSrcB[2]= signextend(immediate);
    ALUSrcB[3]= signextend(immediate)<<2;

    ALU_out=alu.get_result("0010",pcAddress,relativeBranch,0); //Compute the branch address

#ifdef DEBUGDECODE
    cout<<"rs is "<<rs<<endl;
    cout<<"rt is "<<rt<<endl;
    cout<<"Immediate is "<<immediate<<endl;
    cout<<"A is "<<A <<endl;
    cout<<"B is "<<B <<endl;
    cout<<"pcAddress is "<<pcAddress<<endl;
    cout<<"relative brach is "<<relativeBranch <<endl;
#endif

}

void fetch(){
    IR = m.getInstruction(pc.getaddress());
    //  cout<<"Current pc address is "<<pc.getaddress()<<endl;
    // cout<<"Current Instruction is "<<IR<<endl;
    pc.increment();
}

void runController(){
    // string curInstruction_str=curInstruction.to_string();
    int stage=0;
    int next_stage;
    int i=0;
    int k=0;
    //int j=0;
    // bitset<32> ALUresult;
    //  fetch(curInstruction);
    if(instructionsLine.size()==0){

    }
    else {
        while ((pc.getaddress().to_ulong()+k ) <= (instructionsLine.size() - 1) * 4) {
            if (m.getInstruction(pc.getaddress()).to_ulong() == 0) {
                //do nothing for nop
                k+=4;
                pc.increment();
            } else {
                i = 0;
                numberofCycle = 5;
                stage = 0;
                while (i < numberofCycle) {
                    switch (stage) {
                        case 0: {
                            fetch();
                            i++;
                            stage = 1;
                            break;
                        }
                        case 1: {
                            decode();
                            i++;
                            stage = 2;
                            //   cout<<"Number of cycle is "<<numberofCycle<<endl;
                            break;
                        }
                        case 2: {
                            execute(A, B);
                            i++;
                            stage = 3;
                            break;
                        }
                        case 3: {
                            memory(ALU_out);
                            i++;
                            stage = 4;
                            break;
                        }
                        case 4: {
                            writeBack();
                            i++;
                            stage = 1;
                            break;
                        }
                    }
                }
            }
        }
    }
}

string getRegisterResult(){
    string result;
    for(int i=0;i<32;i++){
        result = result + registerName[i] + ":" + rf.registerContent[i] + "\n";
    }
    string pcValue = bintohex(pc.getaddress().to_string());
    result = result +"pc" + ":" + pcValue;
   //cout<<result;
   return result;
}

//tokenise
vector<string> tokenise(string assemblyCode) {
    char *char_arr = &assemblyCode[0];
    char *p;
    vector<string> splitCode;
    p = strtok(char_arr, " ");
    while (p != NULL) {
        string s = p;
        splitCode.push_back(s);
        p = strtok(NULL, " ");
    }
    return splitCode;
}

string dectobin(int num, int len) {
    string str;
    while (num) {
        if (num & 1)
            str += '1';
        else // 0
            str += '0';
        num >>= 1; // Right Shift by 1
    }
    while (str.length() < len) {
        str += '0';
    }
    reverse(str.begin(), str.end());
    return str;
}

string makeR_type(string opcode, string rs, string rt, string rd) {
   // bitset<32> machineCode_bin;
    string machineCode_hex;
    bitset<6>opcode_bin(opcodeTable.at(opcode));
    bitset<5> rs_bin (registerTable.at(rs));
    bitset<5> rt_bin(registerTable.at(rt));
    bitset<5> rd_bin(registerTable.at(rd));

    bitset<5> shamt;
    bitset<6> funct(funcFieldTable.at(opcode));


   // machineCode_bin = machineCode_bin | opcode_bin<<26 | rs_bin << 21 | rt_bin <<16 |rd_bin <<11 |shamt <<6 |funct;
    bitset<32>machineCode_bin(opcode_bin.to_string()+rs_bin.to_string()+rt_bin.to_string()+rd_bin.to_string()+shamt.to_string()+funct.to_string());
    machineCode_hex = bintohex(machineCode_bin.to_string());
    return machineCode_hex;
}

string makeI_type(string opcode, string rs, string rt, string immediate) {
    string machineCode_hex;
    bitset<6>opcode_bin(opcodeTable.at(opcode));
    bitset<5> rs_bin (registerTable.at(rs));
    bitset<5> rt_bin (registerTable.at(rt));
    int base = immediate.substr(0,2)=="0x"? 16:10;
    bitset<16> immediate_bin (stoi(immediate,0,base)); // stoi (const string&  str, [size_t* idx], [int base]);
    bitset<32> machineCode_bin(opcode_bin.to_string() + rs_bin.to_string() + rt_bin.to_string() + immediate_bin.to_string());
    machineCode_hex = bintohex(machineCode_bin.to_string());
    return machineCode_hex;
}

string makeJ_type(string opcode, string addr) {
    string machineCode_hex;
    bitset<6>opcode_bin(opcodeTable.at(opcode));
    int base = addr.substr(0,2)=="0x"? 16:10; //check whether is hex or decimal
    bitset<26> addr_bin (stoi(addr,0,base));
    bitset<32>machineCode_bin (opcode_bin.to_string() + addr_bin.to_string());
    machineCode_hex = bintohex(machineCode_bin.to_string());
    return machineCode_hex;
}

string getMachineCode(vector<string> instructionsLine) {
    string finalResult;
    char instructionType;
    string opcode;
    vector<string> splitCode;
    //get assembly code line from vector
    for (string line: AssemblyLine) {
        if(line.substr(0,1)=="#"){

        }
        else if (line == "nop") {
            finalResult = finalResult + "0x00000000" + '\n';
        } else {
            //split strings into tokens
            splitCode = tokenise(line);
            //psedo instruction
            if (splitCode.at(0) == "blt") {
                string rs = splitCode.at(1);
                rs.erase(remove(rs.begin(), rs.end(), ','), rs.end());
                string rt = splitCode.at(2);
                rt.erase(remove(rt.begin(), rt.end(), ','), rt.end());

                string R_code = makeR_type("slt", rs, rt, "$t0");
                string I_code = makeI_type("bne", "$t0", "$zero", splitCode.at(3));
                finalResult = finalResult + R_code + '\n' + I_code + '\n';
            } else if (splitCode.at(0) == "bgt") {
                string rs = splitCode.at(2);
                rs.erase(remove(rs.begin(), rs.end(), ','), rs.end());
                string rt = splitCode.at(1);
                rt.erase(remove(rt.begin(), rt.end(), ','), rt.end());

                string R_code = makeR_type("slt", rs, rt, "$t0");
                string I_code = makeI_type("bne", "$t0", "$zero", splitCode.at(3));
                finalResult = finalResult + R_code + '\n' + I_code + '\n';
            } else if (splitCode.at(0) == "move") {
                string rs = splitCode.at(2);
                rs.erase(remove(rs.begin(), rs.end(), ','), rs.end());
                string rt = "$zero";
                string rd = splitCode.at(1);
                rd.erase(remove(rd.begin(), rd.end(), ','), rd.end());
                string R_code = makeR_type("add", rs, rt, rd);
                finalResult = finalResult + R_code + '\n';

            } else {
                instructionType = instructionSet.at(splitCode.at(0)); //get instruction type
                //switch instruction type
                switch (instructionType) {
                    case 'R': {
                        string opcode = splitCode.at(0);
                        if (opcode == "jr") {
                            string rs = splitCode.at(1);
                            rs.erase(remove(rs.begin(), rs.end(), ','), rs.end());

                            string R_code = makeR_type(opcode, rs, "$zero", "$zero");
                            finalResult = finalResult + R_code + '\n';
                            break;
                        } else {
                            string rs = splitCode.at(2);
                            //remove comma
                            rs.erase(remove(rs.begin(), rs.end(), ','), rs.end());
                            string rt = splitCode.at(3);
                            rt.erase(remove(rt.begin(), rt.end(), ','), rt.end());
                            string rd = splitCode.at(1);
                            rd.erase(remove(rd.begin(), rd.end(), ','), rd.end());

                            string R_code = makeR_type(opcode, rs, rt, rd);
                            finalResult = finalResult + R_code + '\n';
                            break;
                        }
                    }

                    case 'I': {
                        string opcode = splitCode.at(0);
                        if (opcode == "lw" | opcode == "sw") {
                            string baseregAndOffset = splitCode.at(2);
                            int startbracket = baseregAndOffset.find("(");
                            int endbracket = baseregAndOffset.find(")");
                            string base_reg = baseregAndOffset.substr(startbracket + 1, endbracket - startbracket - 1);;
                            string offset = baseregAndOffset.substr(0, startbracket);
                            //     cout<<base_reg<<endl;
                            //    cout<<offset<<endl;
                            // cout<<rs<<" ";
                            string rt = splitCode.at(1);
                            rt.erase(remove(rt.begin(), rt.end(), ','), rt.end());

                            string I_code = makeI_type(opcode, base_reg, rt, offset);
                            finalResult = finalResult + I_code + '\n';
                            break;
                        } else if (opcode == "beq" | opcode == "bne") {
                            string rs = splitCode.at(1);
                            rs.erase(remove(rs.begin(), rs.end(), ','), rs.end());
                            // cout<<rs<<" ";
                            string rt = splitCode.at(2);
                            rt.erase(remove(rt.begin(), rt.end(), ','), rt.end());
                            // cout<<rt<< " ";
                            string immediate = splitCode.at(3);
                            string I_code = makeI_type(opcode, rs, rt, immediate);
                            finalResult = finalResult + I_code + '\n';
                            break;
                        } else {
                            string rs = splitCode.at(2);
                            rs.erase(remove(rs.begin(), rs.end(), ','), rs.end());
                            // cout<<rs<<" ";
                            string rt = splitCode.at(1);
                            rt.erase(remove(rt.begin(), rt.end(), ','), rt.end());
                            // cout<<rt<< " ";
                            string immediate = splitCode.at(3);
                            string I_code = makeI_type(opcode, rs, rt, immediate);
                            //  cout<<"yes";
                            finalResult = finalResult + I_code + '\n';
                            break;
                        }
                    }
                    case 'J': {
                        string opcode = splitCode.at(0);
                        string addr = splitCode.at(1);
                        string J_code = makeJ_type(opcode, addr);
                        finalResult = finalResult + J_code + '\n';
                        break;
                    }
                }
            }
        }
    }
    return finalResult;
}
/**
 * Takes in a path to an assembly code as an input and returns the corresponding machine code.
 * Make sure to follow the syntax provided.
 * - exampleInput: "input.asm"
 * - exampleOutput: *******
*/
void asmToCode(string inputFilename, string outputFilename) {
    // TODO: Implement asmToCode function
    AssemblyLine.clear();
    readAssemblyFromFile(inputFilename);
    string machineCode = getMachineCode(AssemblyLine);
    //cout<<endl<<machineCode;
    writeToFile(outputFilename, machineCode);
}

/**
 * Takes in a string of machine code as an input and outputs to the specified path the final state of all registers.
 * Make sure to follow the syntax provided.
 * - exampleInput: *******
 * - exampleOutput: "output.txt"
*/
void codeToRegisters(string inputFilename, string outputFilename) {
    // TODO: Implement codeToRegisters function
    instructionsLine.clear(); //clear contents inside instructionsLine vector
    pc.resetPC(); //reset Program Counter to 0;
    m.clearMemory(); // clear Memory
    rf.clearRegisterFile(); //clear register file content
    cu.clearControlSignal(); //clear control signals
    readHexFromFile(inputFilename);
    runController();
    string registers = getRegisterResult();
    //cout<<registers<<endl;
    writeToFile(outputFilename, registers);

}

void readAssemblyFromFile(string filename){
    ifstream stream;
    stream.open(filename);
    string line;
    while (getline(stream, line)) {
        AssemblyLine.push_back(line);
    }
    stream.close();
}

void readHexFromFile(string filename) {
    ifstream stream;
    stream.open(filename);
    string line;
    while (getline(stream, line)) {
        bitset <32> line_bin (stoll(line,0,16)); //convert hex to bin
        instructionsLine.push_back(line_bin); //push to vector
    }
    m.loadInstruction(instructionsLine);
}

string readFromFile(string filename) {
    ifstream stream;
    stream.open(filename);
    string buffer;
    string line;
    while (getline(stream, line)) {
        buffer += line;
    }
    stream.close();
    return buffer;
}


void writeToFile(string filename, string text) {
    ofstream outputFile;
    outputFile.open(filename);
    outputFile << text;
    outputFile.close();
}