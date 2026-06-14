#ifndef PACK_H
#define PACK_H

#include <array>
#include <string>

class Pack {
public:
    Pack(std::istream& pack_input);
    
    std::string deal_one();
    void reset();
    void shuffle();
    bool empty() const;
    
private:
    static const int PACK_SIZE = 20;
    std::array<std::string, PACK_SIZE> cards;
    int next; //index of next card to be dealt

};

#endif
