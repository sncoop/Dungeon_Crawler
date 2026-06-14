#include "Monster.h"
#include "Player.h"

#include <string>
#include <vector>
#include <iostream>
#include <cassert>
#include <string>
#include <algorithm>
#include <map>

class Goblin : public Monster {
public:
    int strength = 10;
    int dexterity = 10;
    int charisma = 8;
    int intellect = 8;
    int wisdom = 8;
    int endurance = 8;
    int hp = 6;
    int armor = 9;
    
    std::pair<int,int> location = {0,0};
    std::vector<std::pair<std::string, std::pair<int, int>>> effects = {};
    
    Goblin() : Monster() {}
    
    int & get_hp() override{
        return hp;
    }
    
    void set_hp(int hitpts) override{
        hp = hitpts;
    }
    
    int & get_armor() override{
        return armor;
    }
    
    std::pair<int,int> & get_location() override{
        return location;
    }
    
    void change_location(std::pair<int, int> newlocation) override{
        location = newlocation;
    }
    
    void add_effect(std::string name, std::pair<int, int> rounds) override{
        effects.push_back(std::make_pair(name, rounds));
    }
    
    void monster_effects(int round_count) override{
        for(int i = 0; i < effects.size(); i ++){
            Spell *spell = Spell_factory(effects.at(i).first);
            if(round_count == effects.at(i).second.second){
                spell->effects(this, "remove");
                effects.erase(effects.begin() + i);
            }
            else{
                spell->effects(this, "make");
            }
        }
    }
    
    int die_four(){
        srand(static_cast<unsigned int>(time(0)));
        int randomNumber = rand();
        int die = (randomNumber % 4) + 1;
        return die;
    }
    
    int & get_ability(std::string ability) override{
        if(ability == "strength"){
            return strength;
        }
        else if(ability == "dexterity"){
            return dexterity;
        }
        else if(ability == "intellect"){
            return intellect;
        }
        else if(ability == "wisdom"){
            return wisdom;
        }
        else if(ability == "endurance"){
            return endurance;
        }
        else{
            return charisma;
        }
    }
    
    int die_twenty(){
        srand(static_cast<unsigned int>(time(0)));
        int randomNumber = rand();
        int die = (randomNumber % 20) + 1;
        return die;
    }
    
    int monster_attack(Player& target, std::string attack_type) override{
        int dmg = 0, mod, roll = 0;
        if(attack_type == "magical"){
            std::cout << "monster isn't magical so" << std::endl;
        }
        else if(attack_type == "melee"){
            mod = MODS.at(get_ability("strength"));
            roll = die_twenty();
            if(roll + mod - target.get_armor() > 0){
                dmg = die_four();
            }
        }
        else{
            mod = MODS.at(get_ability("dexterity"));
            roll = die_twenty();
            if(roll + mod - target.get_armor() > 0){
                dmg = die_four();
            }
        }
        return dmg;
    }

};

class GiantRat : public Monster {
public:
    int strength = 10;
    int dexterity = 10;
    int charisma = 4;
    int intellect = 4;
    int wisdom = 4;
    int endurance = 5;
    int hp = 4;
    int armor = 6;

    std::pair<int,int> location = {0,0};
    std::vector<std::pair<std::string, std::pair<int, int>>> effects = {};

    GiantRat() : Monster() {}

    int & get_hp() override{
        return hp;
    }

    void set_hp(int hitpts) override{
        hp = hitpts;
    }

    int & get_armor() override{
        return armor;
    }

    std::pair<int,int> & get_location() override{
        return location;
    }

    void change_location(std::pair<int, int> newlocation) override{
        location = newlocation;
    }
    
    void add_effect(std::string name, std::pair<int, int> rounds) override{
        effects.push_back(std::make_pair(name, rounds));
    }
    
    void monster_effects(int round_count) override{
        for(int i = 0; i < effects.size(); i ++){
            Spell *spell = Spell_factory(effects.at(i).first);
            if(round_count == effects.at(i).second.second){
                spell->effects(this, "remove");
                effects.erase(effects.begin() + i);
            }
            else{
                spell->effects(this, "make");
            }
        }
    }

    int & get_ability(std::string ability) override{
        if(ability == "strength"){
            return strength;
        }
        else if(ability == "dexterity"){
            return dexterity;
        }
        else if(ability == "intellect"){
            return intellect;
        }
        else if(ability == "wisdom"){
            return wisdom;
        }
        else if(ability == "endurance"){
            return endurance;
        }
        else{
            return charisma;
        }
    }

    int die_four(){
        srand(static_cast<unsigned int>(time(0)));
        int randomNumber = rand();
        int die = (randomNumber % 4) + 1;
        return die;
    }

    int die_twenty(){
        srand(static_cast<unsigned int>(time(0)));
        int randomNumber = rand();
        int die = (randomNumber % 20) + 1;
        return die;
    }

    int monster_attack(Player& target, std::string attack_type) override{
        int dmg = 0, mod, roll = 0;
        if(attack_type == "magical"){
            std::cout << "monster isn't magical so";
        }
        else if(attack_type == "melee"){
            mod = MODS.at(get_ability("strength"));
            roll = die_twenty();
            if(roll + mod - target.get_armor() > 0){
                dmg = die_four() + 1;
            }
        }
        else{
            mod = MODS.at(get_ability("dexterity"));
            roll = die_twenty();
            if(roll + mod - target.get_armor() > 0){
                dmg = die_four() - 1;
            }
        }
        return dmg;
    }

};

class SpiritSkeleton : public Monster {
public:
    int strength = 10;
    int dexterity = 12;
    int charisma = 4;
    int intellect = 10;
    int wisdom = 10;
    int endurance = 5;
    int hp = 6;
    int armor = 12;

    std::pair<int,int> location = {0,0};
    std::vector<std::pair<std::string, std::pair<int, int>>> effects = {};

    SpiritSkeleton() : Monster() {}

    int & get_hp() override{
        return hp;
    }

    void set_hp(int hitpts) override{
        hp = hitpts;
    }

    int & get_armor() override{
        return armor;
    }

    std::pair<int,int> & get_location() override{
        return location;
    }

    void change_location(std::pair<int, int> newlocation) override{
        location = newlocation;
    }
    
    void add_effect(std::string name, std::pair<int, int> rounds) override{
        effects.push_back(std::make_pair(name, rounds));
    }
    
    void monster_effects(int round_count) override{
        for(int i = 0; i < effects.size(); i ++){
            Spell *spell = Spell_factory(effects.at(i).first);
            if(round_count == effects.at(i).second.second){
                spell->effects(this, "remove");
                effects.erase(effects.begin() + i);
            }
            else{
                spell->effects(this, "make");
            }
        }
    }

    int & get_ability(std::string ability) override{
        if(ability == "strength"){
            return strength;
        }
        else if(ability == "dexterity"){
            return dexterity;
        }
        else if(ability == "intellect"){
            return intellect;
        }
        else if(ability == "wisdom"){
            return wisdom;
        }
        else if(ability == "endurance"){
            return endurance;
        }
        else{
            return charisma;
        }
    }

    int die_four(){
        srand(static_cast<unsigned int>(time(0)));
        int randomNumber = rand();
        int die = (randomNumber % 4) + 1;
        return die;
    }

    int die_twenty(){
        srand(static_cast<unsigned int>(time(0)));
        int randomNumber = rand();
        int die = (randomNumber % 20) + 1;
        return die;
    }

    int monster_attack(Player& target, std::string attack_type) override{
        int dmg = 0, mod, roll = 0;
        if(attack_type == "magical"){
            mod = MODS.at(get_ability("intellect"));
            roll = die_twenty();
            if(roll + mod - target.get_armor() > 0){
                dmg = die_four() + 1;
            }
        }
        else if(attack_type == "melee"){
            mod = MODS.at(get_ability("strength"));
            roll = die_twenty();
            if(roll + mod - target.get_armor() > 0){
                dmg = die_four();
            }
        }
        else{
            mod = MODS.at(get_ability("dexterity"));
            roll = die_twenty();
            if(roll + mod - target.get_armor() > 0){
                dmg = die_four() + 1;
            }
        }
        return dmg;
    }

};

Monster * Monster_factory(const std::string &type){
    if(type== "Goblin"){
        return new Goblin();
    }
    if(type == "GiantRat"){
        return new GiantRat();
    }
    if(type== "SpiritSkeleton"){
        return new SpiritSkeleton();
    }
    assert(false);
    return nullptr;
    
}
