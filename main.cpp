#include <iostream>
#include <fstream>
#include <stdio.h>
#include <cstdlib>
#include <ctime>
#include <string> 
#define WORDCOUNT 10
#define FILESIZE 10424
#define LENGTH 4

int getRandomInt(int min, int max) {
    return min + rand() % (max - min + 1);
}

std::string getLine(const std::string& filePath, int lineTargetNum){
    std::ifstream file(filePath);
    std::string line;
    int lineCount = 0;

    if(!file.is_open()){
        std::cerr<<"Error while opening the file"<<std::endl;
        return "Empty string";
    }
    while (std::getline(file, line)){
        lineCount++;
        if(lineCount==lineTargetNum){
            return line;
        }
    }
    file.close();
    return "Empty string";
}

int compareLines(std::string candidateLine, std::string ethalonLine){
    int matchCount = 0;
    for (int i = 0; i < LENGTH; i++)
    {
        if(candidateLine[i]==ethalonLine[i]){
            matchCount++;
        }
    }
    return matchCount;
}


int main(){
    srand((unsigned)time(0));
    std::string filePath = "words/4.txt";
    int lineNums[WORDCOUNT];

    for (int i = 0; i < WORDCOUNT; i++)
    {
        int randomLineNum = getRandomInt(0, FILESIZE);
        lineNums[i] = randomLineNum;
        std::string randomLine = getLine(filePath, randomLineNum);
        std::cout<<i<<": "<<randomLine<<std::endl;
    }

    int secretNum = lineNums[getRandomInt(0, WORDCOUNT)];
    std::string secretLine = getLine(filePath, secretNum);
    //std::cout<<secretLine<<std::endl;
    int userBet;
    int matchCount = 0;
    while(matchCount != LENGTH){
        std::cout<<"Select word: ";
        std::cin>>userBet;
        matchCount = compareLines(getLine(filePath, lineNums[userBet]), secretLine);
        std::cout<<"Match count: "<<matchCount<<std::endl;
        if(matchCount==LENGTH){
            std::cout<<"Unlocked!"<<std::endl;
        }
    }
    
    return 0;
}