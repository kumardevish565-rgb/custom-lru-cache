#include <iostream>
#include <limits>
#include <string>
#include <climits>
#include <stdexcept>
#include "lruCache.h"

const char* commands[]={"GET","PUT","EXIT","DISPLAYD","DISPLAYM"};
const int noOfCommands=5;

inline void cleanBuffer() {
    if(!std::cin.fail()) {
        return ;
    }
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
}

struct Command {
    const std::string com;
    int v1;
    int v2;
    Command(const std::string& c, int a=-1, int b=-1): com(c), v1(a), v2(b) {}
};

std::string toUpper(const std::string& s) {
    std::string out=s;
    for(size_t i=0;i<out.size();i++) {
        if(out[i]>='a' && out[i]<='z') {
            out[i]=static_cast<char>(out[i]-('a'-'A'));
        }
    }
    return out;
}

bool parseIntStrict(const std::string& token, int& out) {
    if(token.empty()) {
        return false;
    }
    size_t pos=0;
    try {
        long long val=std::stoll(token,&pos,10);
        if(pos!=token.size() || val<std::numeric_limits<int>::min() || val>std::numeric_limits<int>::max()) {
            return false;
        }
        out=static_cast<int>(val);
        return true;
    } 
    catch(...) {
        return false;
    }
}

Command parseCommand(const std::string& input) {
    if(input.empty()) {
        return Command("INVALID");
    }

    size_t firstSpace=input.find(' ');
    std::string cm=(firstSpace==std::string::npos)? input : input.substr(0,firstSpace);
    cm=toUpper(cm);

    bool validName=false;
    for(int a=0;a<noOfCommands;a++) {
        if(cm==commands[a]) {
            validName=true;
            break;
        }
    }
    if(!validName) {
        return Command("INVALID");
    }

    if(cm=="EXIT" || cm=="DISPLAYD" || cm=="DISPLAYM") {
        if(firstSpace!=std::string::npos) {
            return Command("INVALID");
        }
        return Command(cm);
    }

    if(firstSpace==std::string::npos) {
        return Command("INVALID");
    }

    std::string rest=input.substr(firstSpace+1);
    if(rest.empty() || rest[0]==' ') {
        return Command("INVALID");
    }

    if(cm=="GET") {
        int key=0;
        if(!parseIntStrict(rest,key)) {
            return Command("INVALID");
        }
        return Command("GET",key);
    }

    size_t secondSpace=rest.find(' ');
    if(secondSpace==std::string::npos) {
        return Command("INVALID");
    }

    std::string keyStr=rest.substr(0,secondSpace);
    std::string valStr=rest.substr(secondSpace+1);
    if(valStr.empty() || valStr.find(' ')!=std::string::npos) {
        return Command("INVALID");
    }

    int key=0;
    int val=0;
    if(!parseIntStrict(keyStr,key) || !parseIntStrict(valStr,val)) {
        return Command("INVALID");
    }

    return Command("PUT",key,val);
}

void printMenu() {
    std::cout << "\n--- Available Commands ---\n";
    std::cout << "  PUT <key> <val>  - Insert or update key with value\n";
    std::cout << "  GET <key>        - Retrieve value for key (or MISS)\n";
    std::cout << "  DISPLAYD         - Display cache data\n";
    std::cout << "  DISPLAYM         - Display cache metrics\n";
    std::cout << "  EXIT             - Exit the program\n";
    std::cout << "--------------------------\n";
}

int main() {
    int cap=0;
    std::cout << "Enter cache capacity: ";
    while(!(std::cin >> cap) || cap <= 0) {
        if(std::cin.eof()) return 1;   
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Enter a positive integer: ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    try {
        LRUCache cache(cap);
        std::string line;

        printMenu();

        while(true) {
            std::cout << "> ";
            if(!std::getline(std::cin,line)) {
                break;
            }
            Command cmd=parseCommand(line);
            if(cmd.com=="INVALID") {
                std::cout << "Invalid command\n";
                continue;
            }
            if(cmd.com=="EXIT") {
                break;
            }
            if(cmd.com=="PUT") {
                cache.put(cmd.v1,cmd.v2);
                std::cout << "OK\n";
                continue;
            }
            if(cmd.com=="GET") {
                int res=cache.get(cmd.v1);
                if(res==INT_MIN) {
                    std::cout << "MISS\n";
                }
                else {
                    std::cout << "HIT: " << res << "\n";
                }
                continue;
            }
            if(cmd.com=="DISPLAYD") {
                cache.displayData();
                continue;
            }
            if(cmd.com=="DISPLAYM") {
                cache.displayStats();
                std::cout << "\n";
                continue;
            }
        }
    } catch(const std::invalid_argument& e) {
        std::cerr << e.what();
        return 1;
    }

    return 0;
}