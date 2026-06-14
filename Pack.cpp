#include <array>
#include <string>
#include "Pack.h"
#include <iostream>

Pack::Pack(std::istream& pack_input){
    next = 0;
    std::string spell;

    for(int i = 0; i < PACK_SIZE; ++i){
        pack_input >> spell;

        cards.at(i) = spell;
    }
}

std::string Pack::deal_one(){
    std::string ret = cards.at(next);
    next += 1;
    return ret;
}

void Pack::reset(){
    next = 0;
}

void Pack::shuffle(){
    int const half = PACK_SIZE / 2;
    std::array<std::string, half> tops;
    std::array<std::string, half> bottoms;
    for (int count = 0; count < 7;){
        for (int i = 0; i < half; i++){
            tops.at(i) = cards.at(i);
        }
        int place = 0;
        for (int j = half; j < PACK_SIZE; j++){
            bottoms.at(place) = cards.at(j);
            place++;
        }
        int place2 = 0;
        for (int k = 0; k < PACK_SIZE;){
            cards.at(k) = bottoms.at(place2);
            cards.at(k + 1) = tops.at(place2);
            k += 2;
            place2++;
        }
        count++;
    }
    next = 0;
}

bool Pack::empty() const {
    if(next == 20){
        return true;
    }
    else{
        return false;
    }
}
