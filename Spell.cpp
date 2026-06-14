#include "Player.h"
#include <cassert>
#include <iostream>
#include <string>
#include "Spell.h"

class Player; // forward declaration
class Monster; // forward declaration

class BasicHeal : public Spell {
public:
    int heal = 2;
    int cost = 2;
    int fizzle = 9;
    int range = 2;
    
    BasicHeal() : Spell() {}
    
    int & get_cost() override{
        return cost;
    }
    
    bool cast(Player* castor, std::vector<Player*> players, std::map<std::string, Monster*> monsters, size_t mapsize, int round_count) override {
        int prob = rand()%10+1;
        std::pair<int,int> cloc = castor->get_location();
        std::string target_name;
        std::pair<int,int> tloc;
        
        std::cout << "what friend is your target?" << std::endl;
        std::cin >> target_name;
        std::cout << "casting..." << std::endl;
        
        for(int i = 0; i < players.size(); i ++){
            if(players.at(i)->get_name() == target_name){
                tloc = players.at(i)->get_location();
                
                    for(size_t row = 0; row < mapsize; row++){
                        for(size_t col = 0; col < mapsize; col++){
                            if(!(abs(int(cloc.first - row)) + abs(int(cloc.second - col)) > range)){
                                if(row == tloc.first && col == tloc.second){
                                    goto fizzle;
                                }
                            }
                            else if((abs(int(cloc.first - row)) + abs(int(cloc.second - col)) > range)){
                                if(row == tloc.first && col == tloc.second){
                                    std::cout << "your target is not in this spell's range" << std::endl;
                                    return false;
                                }
                            }
                        } // end of cols
                } // end of nested loops
                
                fizzle:
                if(prob > fizzle){
                    std::cout << "... and your spell fizzles out. that happens sometimes :(" << std::endl;
                    return true;
                }
                players.at(i)->set_hp(std::min(players.at(i)->get_hp() + 2, players.at(i)->get_starthp()));
                std::cout << "heal is: " << heal << " to " << target_name << std::endl;
                return true;
            }
        }
        std::cout << "maybe check if that player exist in this realm, for now this action is voided" << std::endl;
        return false;
    }
    
    void effects(Player* player, std::string action) override{
        // do nothing
    }

    void effects(Monster* monster, std::string action) override{
        // do nothing
    }
    
    void print_stats() override{
        std::cout << "BasicHeal is a healing spell that will heal your target 2 hitpoints." << std::endl;
        std:: cout << "its range is up to 2 rooms, it costs 2 focus and has a 10% chance of fizzling out." << std::endl;
    }
};

class Fireball : public Spell {
public:
    int damage = 2;
    int cost = 2;
    int fizzle = 9;
    
    Fireball() : Spell() {}
    
    int & get_cost() override{
        return cost;
    }
    
    bool cast(Player* castor, std::vector<Player*> players, std::map<std::string, Monster*> monsters, size_t mapsize, int round_count) override {
        // TODO: ask which monster if multiple in the room
        int prob = rand()%10+1;
        std::pair<int,int> cloc = castor->get_location();
        std::pair<int,int> tloc;
        
        std::string direction;
        std::cout << "which direction are you sending your fireball? right, left, up, down, or room" << std::endl;
        std::cin >> direction;
        if(direction == "up"){
            if(cloc.first == 0){
                std::cout << "you are casting at the wall, action voided for now" << std::endl;
                return false;
            }
            tloc = {cloc.first - 1, cloc.second};
        }
        if(direction == "down"){
            if(cloc.first == mapsize - 1){
                std::cout << "you are casting at the wall, action voided for now" << std::endl;
                return false;
            }
            tloc = {cloc.first + 1, cloc.second};
        }
        if(direction == "left"){
            if(cloc.second == 0){
                std::cout << "you are casting at the wall, action voided for now" << std::endl;
                return false;
            }
            tloc = {cloc.first, cloc.second - 1};
        }
        if(direction == "right"){
            if(cloc.second == mapsize - 1){
                std::cout << "you are casting at the wall, action voided for now" << std::endl;
                return false;
            }
            tloc = {cloc.first, cloc.second + 1};
        }
        if(direction == "room"){
            tloc = {cloc.first, cloc.second};
        }

        for(auto & m : monsters){
            if(m.second->get_location() == tloc){
                if(prob > fizzle){
                    std::cout << "... and your spell fizzles out. that happens sometimes :(" << std::endl;
                    return true;
                }
                // effect target
                int target_hp = m.second->get_hp();
                if((target_hp - damage) <= 0){
                    std::cout << "monster hit for " << damage << std::endl;
                    std::cout << "monster killed, check the body for loot!" << std::endl;
                }
                else if((target_hp - damage) > 0){
                    std::cout << "monster hit for " << damage << std::endl;
                    m.second->set_hp(target_hp - damage);
                
                // check if magical monster for counter attack
                int mdmg = m.second->monster_attack(*castor, "magical");
                std::cout << "monster counters for " + std::to_string(mdmg) << std::endl;
                castor->set_hp(castor->get_hp() - mdmg);
                }
                return true;
            }
        }
        std::cout << "no enemies at that location...might need to recalibrate" << std::endl;
        return false;
    }
    
    void effects(Player* player, std::string action) override{
        // do nothing
    }

    void effects(Monster* monster, std::string action) override{
        // do nothing
    }
    
    void print_stats() override{
        std::cout << "Fireball is a damage spell that will hit your target 2 hitpoints, ignoring armor." << std::endl;
        std:: cout << "its range is up to 1 room, it costs 2 focus, and has a 10% chance of fizzling out." << std::endl;
    }
};

class Thunderstorm : public Spell {
public:
    int damage = 3;
    int cost = 4;
    int fizzle = 9;

    Thunderstorm() : Spell() {}

    int & get_cost() override{
        return cost;
    }

    bool cast(Player* castor, std::vector<Player*> players, std::map<std::string, Monster*> monsters, size_t mapsize, int round_count) override {
        int prob = rand()%10+1;
        for(auto & m : monsters)
            if(m.second->get_location() == castor->get_location()){
                if(prob > fizzle){
                    std::cout << "... and your spell fizzles out. that happens sometimes :(" << std::endl;
                    return true;
                }
                int target_hp = m.second->get_hp();
                if((target_hp - damage) <= 0){
                    std::cout << "monster hit for " << damage << std::endl;
                    std::cout << "monster killed, check the body for loot!" << std::endl;
                }
                else if((target_hp - damage) > 0){
                    std::cout << "monster hit for " << damage << std::endl;
                    m.second->set_hp(target_hp - damage);
                
                // check if magical monster for counter attack
                int mdmg = m.second->monster_attack(*castor, "magical");
                std::cout << "monster counters for " + std::to_string(mdmg) << std::endl;
                castor->set_hp(castor->get_hp() - mdmg);
                }
                return true;
            }
        std::cout << "there are no monsters in the range of this spell, for now voiding action" << std::endl;
        return false;
    }
    
    void effects(Player* player, std::string action) override{
        // do nothing
    }

    void effects(Monster* monster, std::string action) override{
        // do nothing
    }

    void print_stats() override{
        std::cout << "Thunderstorm is a damage spell that will hit everyone in the room 3 hitpoints, ignoring armor." << std::endl;
        std:: cout << "it costs 3 focus and has a 10% chance of fizzling out." << std::endl;
    }
};

class Lightning : public Spell {
public:
    int damage1 = 2;
    int damage2 = 1;
    int cost = 3;
    int fizzle = 8;

    Lightning() : Spell() {}

    int & get_cost() override{
        return cost;
    }
    
    std::pair<bool, std::pair<int, int>> check_path(char amt, char direction, std::pair<int,int> cloc, size_t mapsize, int round_count) const{
        std::pair<int, int> tloc = cloc;
        bool passed = true;

        if(direction == 'N'){
            tloc.first = cloc.first - (amt - '0');
            if(tloc.first < 0){
                std::cout << "you are sending lightning at the wall" << std::endl;
                passed = false;
            }
        } // end of north
        if(direction == 'S'){
            tloc.first = cloc.first - (amt - '0');
            if(tloc.first == mapsize){
                std::cout << "you are sending lightning at the wall" << std::endl;
                passed = false;
            }
        } // end of south
        if(direction == 'W'){
            tloc.second = cloc.second - (amt - '0');
            if(tloc.second < 0){
                std::cout << "you are sending lightning at the wall" << std::endl;
                passed = false;
            }
        } // end of west
        if(direction == 'E'){
            tloc.second = cloc.second + (amt - '0');
            if(tloc.second == mapsize){
                std::cout << "you are sending lightning at the wall" << std::endl;
                passed = false;
            }
        } // end of east
        return std::make_pair(passed, tloc);
    }

    bool cast(Player* castor, std::vector<Player*> players, std::map<std::string, Monster*> monsters, size_t mapsize, int round_count) override {
        bool none = false;
        char direction;
        char amt;
        int prob = rand()%10+1;
        std::pair<int,int> cloc = castor->get_location();
        std::pair<int,int> tloc;
        std::string path;
        
        while(!none){
            std::cout << "specify the first path part or type 'more info' for information on path specification." << std::endl;
            std::cin >> std::ws;
            std::getline (std::cin, path);
            if(path == "more info"){
                none = false;
                std::cout << "paths are two parts. the first directs the lightning from you to target 1, the second " << std::endl;
                std::cout << "directs the lightning from target 1 to target 2. directions are two parts. first the " << std::endl;
                std::cout << "amount to move and second the direction (N, E, S, W). the amounts must add to 3 (the " << std::endl;
                std::cout << "spell's range) and if you are only targeting 1 monster, the second path is 'none'. " << std::endl;
                std::cout << "type room for the first path if the target is in your room, and type room for the " << std::endl;
                std::cout << "second path if the targets are in the same room." << std::endl;
                std::cout << std::endl;
                std::cout << "an example: 1 N 2 E. to hit the monster 1 space above you for 2 points and hit the " << std::endl;
                std::cout << "monster 1 space above and 2 to the right of you 1 point." << std::endl;
                std::cout << std::endl;
            }
            else if(path == "room"){
                tloc = cloc;
                for(auto & m : monsters){
                    if(m.second->get_location() == tloc){
                        none = true;
                        if(prob > fizzle){
                            std::cout << "... and your spell fizzles out. that happens sometimes :(" << std::endl;
                            return true;
                        }
                        int target_hp = m.second->get_hp();
                        if((target_hp - damage1) <= 0){
                            std::cout << "monster hit for " << damage1 << std::endl;
                            std::cout << "monster killed, check the body for loot!" << std::endl;
                        }
                        else if((target_hp - damage1) > 0){
                            std::cout << "monster hit for " << damage1 << std::endl;
                            m.second->set_hp(target_hp - damage1);
                            
                            // check if magical monster for counter attack
                            int mdmg = m.second->monster_attack(*castor, "magical");
                            std::cout << "monster counters for " + std::to_string(mdmg) << std::endl;
                            castor->set_hp(castor->get_hp() - mdmg);
                        }
                        goto nextpath;
                    } // not the monster keep looking
                } // end of for loop, no monster
                none = false;
                std::cout << "there are no monsters there???" << std::endl;
            } // end of room
            else{
                amt = path[0];
                direction = path[2];
                
                if(direction != 'N' && direction != 'S' && direction != 'E' && direction != 'W'){
                    none = false;
                    std::cout << "invalid path specification" << std::endl;
                }
                else if(check_path(amt, direction, cloc, mapsize, round_count).first){
                    none = true;
                    tloc = check_path(amt, direction, cloc, mapsize, round_count).second;
                    for(auto & m : monsters)
                        if(m.second->get_location() == tloc){
                            if(prob > fizzle){
                                std::cout << "... and your spell fizzles out. that happens sometimes :(" << std::endl;
                                return true;
                            }
                            int target_hp = m.second->get_hp();
                            if((target_hp - damage1) <= 0){
                                std::cout << "monster hit for " << damage1 << std::endl;
                                std::cout << "monster killed, check the body for loot!" << std::endl;
                            }
                            else if((target_hp - damage1) > 0){
                                std::cout << "monster hit for " << damage1 << std::endl;
                                m.second->set_hp(target_hp - damage1);
                            
                            // check if magical monster for counter attack
                            int mdmg = m.second->monster_attack(*castor, "magical");
                            std::cout << "monster counters for " + std::to_string(mdmg) << std::endl;
                            castor->set_hp(castor->get_hp() - mdmg);
                            }
                        }
    
                    // second path
                    nextpath:
                    bool none2 = false;
                    while(!none2){
                        std::cout << "specify the second part of your path or type none if no other targets." << std::endl;
                        std::getline (std::cin, path);
                        if(path == "none"){
                            none2 = true;
                            return true;
                        }
                        if(path == "room"){
                            std::cout << "there are not two different monsters in this room." << std::endl;
                            none2 = false;
                            
                        }
                        amt = path[0];
                        direction = path[2];

                        if(direction != 'N' && direction != 'S' && direction != 'E' && direction != 'W'){
                            none2 = false;
                            std::cout << "invalid path specification" << std::endl;
                        }
                        else if(check_path(amt, direction, tloc, mapsize, round_count).first){
                            none2 = true;
                            tloc = check_path(amt, direction, tloc, mapsize, round_count).second;
                            for(auto & m : monsters)
                                if(m.second->get_location() == tloc){
                                    if(prob > fizzle){
                                        std::cout << "... and your spell fizzles out. that happens sometimes :(" << std::endl;
                                        return true;
                                    }
                                    int target_hp = m.second->get_hp();
                                    if((target_hp - damage2) <= 0){
                                        std::cout << "monster hit for " << damage2 << std::endl;
                                        std::cout << "monster killed, check the body for loot!" << std::endl;
                                    }
                                    else if((target_hp - damage2) > 0){
                                        std::cout << "monster hit for " << damage2 << std::endl;
                                        m.second->set_hp(target_hp - damage2);
                                    
                                    // check if magical monster for counter attack
                                    int mdmg = m.second->monster_attack(*castor, "magical");
                                    std::cout << "monster counters for " + std::to_string(mdmg) << std::endl;
                                    castor->set_hp(castor->get_hp() - mdmg);
                                    }
                                }
                            return true;
                        }
                        else{
                            none2 = false;
                            std::cout << "there are no monsters there???" << std::endl;
                        }
                    } // end of second path while loop
                } // end of valid first path
                else{
                    none = false;
                    std::cout << "there are no monsters there???" << std::endl;
                }
            }
        }
        return false;
    }
    
    void effects(Player* player, std::string action) override{
        // do nothing
    }

    void effects(Monster* monster, std::string action) override{
        // do nothing
    }

    void print_stats() override{
        std::cout << "Lightning is a damage spell that will hit your first target 2 hitpoints and " << std::endl;
        std::cout << "your second target 1 hitpoint, both ignoring armor. its path can be up to 3 rooms, " << std::endl;
        std:: cout << "it costs 3 focus and has a 20% chance of fizzling out." << std::endl;
    }
};

class MajorHeal : public Spell {
public:
    int heal = 4;
    int cost = 3;
    int fizzle = 8;
    int range = 2;
    
    MajorHeal() : Spell() {}
    
    int & get_cost() override{
        return cost;
    }
    
    bool cast(Player* castor, std::vector<Player*> players, std::map<std::string, Monster*> monsters, size_t mapsize, int round_count) override {
        int prob = rand()%10+1;
        std::pair<int,int> cloc = castor->get_location();
        std::string target_name;
        std::pair<int,int> tloc;
        
        std::cout << "what friend is your target?" << std::endl;
        std::cin >> target_name;
        std::cout << "casting..." << std::endl;
        
        for(int i = 0; i < players.size(); i ++){
            if(players.at(i)->get_name() == target_name){
                tloc = players.at(i)->get_location();
                
                    for(size_t row = 0; row < mapsize; row++){
                        for(size_t col = 0; col < mapsize; col++){
                            if(!(abs(int(cloc.first - row)) + abs(int(cloc.second - col)) > range)){
                                std::cout << "can reach " << row << " , " << col << std::endl;
                                if(row == tloc.first && col == tloc.second){
                                    goto fizzle;
                                }
                            }
                            else if((abs(int(cloc.first - row)) + abs(int(cloc.second - col)) > range)){
                                std::cout << "can't reach " << row << " , " << col << std::endl;
                                if(row == tloc.first && col == tloc.second){
                                    std::cout << "your target is not in this spell's range" << std::endl;
                                    return false;
                                }
                            }
                        } // end of cols
                } // end of nested loops
                
                fizzle:
                if(prob > fizzle){
                    std::cout << "... and your spell fizzles out. that happens sometimes :(" << std::endl;
                    return true;
                }
                players.at(i)->set_hp(std::min(players.at(i)->get_hp() + 2, players.at(i)->get_starthp()));
                std::cout << "heal is: " << heal << " to " << target_name << std::endl;
                return true;
            }
        }
        std::cout << "maybe check if that player exist in this realm, for now this action is voided" << std::endl;
        return false;
    }
    
    void effects(Player* player, std::string action) override{
        // do nothing
    }

    void effects(Monster* monster, std::string action) override{
        // do nothing
    }
    
    void print_stats() override{
        std::cout << "MajorHeal is a healing spell that will heal your target 4 hitpoints." << std::endl;
        std:: cout << "its range is up to 2 rooms, it costs 3 focus and has a 20% chance of fizzling out." << std::endl;
    }
};

class Antibiotic : public Spell {
public:
    int damage = 1;
    int cost = 1;
    int fizzle = 9;
    int range = 3;
    
    Antibiotic() : Spell() {}
    
    int & get_cost() override{
        return cost;
    }
    
    bool cast(Player* castor, std::vector<Player*> players, std::map<std::string, Monster*> monsters, size_t mapsize, int round_count) override {
        int prob = rand()%10+1;
        std::pair<int,int> cloc = castor->get_location();
        std::string target_name;
        std::pair<int,int> tloc;
        
        std::cout << "what friend is your target?" << std::endl;
        std::cin >> target_name;
        std::cout << "casting..." << std::endl;
        
        for(int i = 0; i < players.size(); i ++){
            if(players.at(i)->get_name() == target_name){
                tloc = players.at(i)->get_location();
                
                    for(size_t row = 0; row < mapsize; row++){
                        for(size_t col = 0; col < mapsize; col++){
                            if(!(abs(int(cloc.first - row)) + abs(int(cloc.second - col)) > range)){
                                std::cout << "can reach " << row << " , " << col << std::endl;
                                if(row == tloc.first && col == tloc.second){
                                    goto fizzle;
                                }
                            }
                            else if((abs(int(cloc.first - row)) + abs(int(cloc.second - col)) > range)){
                                std::cout << "can't reach " << row << " , " << col << std::endl;
                                if(row == tloc.first && col == tloc.second){
                                    std::cout << "your target is not in this spell's range" << std::endl;
                                    return false;
                                }
                            }
                        } // end of cols
                } // end of nested loops
                
                fizzle:
                if(prob > fizzle){
                    std::cout << "... and your spell fizzles out. that happens sometimes :(" << std::endl;
                    return true;
                }
                players.at(i)->add_effect("antibiotic", std::make_pair(round_count, round_count + 3));
                std::cout << "heal is: 1 to " << target_name << " for 3 rounds" << std::endl;
                return true;
            }
        }
        std::cout << "maybe check if that player exist in this realm, for now this action is voided" << std::endl;
        return false;
    }
    
    void effects(Player* player, std::string action) override{
        if(action == "make"){
            player->set_hp(std::min(player->get_hp() + 1, player->get_starthp()));
        }
    }

    void effects(Monster* monster, std::string action) override{
        // do nothing
    }
    
    void print_stats() override{
        std::cout << "Antibiotic is a healing spell that will heal your target 1 hitpoint for 3 rounds" << std::endl;
        std:: cout << "its range is up to 3 rooms, it costs 1 focus, and has a 10% chance of fizzling out." << std::endl;
    }
};

class Poison : public Spell {
public:
    int damage = 1;
    int cost = 1;
    int fizzle = 9;
    
    Poison() : Spell() {}
    
    int & get_cost() override{
        return cost;
    }
    
    bool cast(Player* castor, std::vector<Player*> players, std::map<std::string, Monster*> monsters, size_t mapsize, int round_count) override {
        int prob = rand()%10+1;
        std::pair<int, int> tloc = castor->get_location();
        for(auto & m : monsters){
            if(m.second->get_location() == tloc){
                if(prob > fizzle){
                    std::cout << "... and your spell fizzles out. that happens sometimes :(" << std::endl;
                    return true;
                }
                m.second->add_effect("poison", std::make_pair(round_count, round_count + 3));
                std::cout << "Target has been poisoned! Damage is 1 hitpoint for three rounds" << std::endl;
            }
        }
        return false;
    }
    
    void effects(Player* player, std::string action) override{
        // do nothing
    }

    void effects(Monster* monster, std::string action) override{
        if(action == "make"){
            monster->set_hp(monster->get_hp() - 1);
        }
    }
    
    void print_stats() override{
        std::cout << "Poison is a damage spell that will hit your target 1 hitpoint for 3 rounds" << std::endl;
        std:: cout << "its range is the room, it costs 1 focus, and has a 10% chance of fizzling out." << std::endl;
    }
};

Spell * Spell_factory(const std::string &type){
    if(type== "BasicHeal"){
        return new BasicHeal();
    }
    if(type== "MajorHeal"){
        return new MajorHeal();
    }
    if(type == "Fireball"){
        return new Fireball();
    }
    if(type == "Thunderstorm"){
        return new Thunderstorm();
    }
    if(type == "Lightning"){
        return new Lightning();
    }
    if(type == "Antibiotic"){
        return new Antibiotic();
    }
    if(type == "Poison"){
        return new Poison();
    }
    assert(false);
    return nullptr;
    
}
