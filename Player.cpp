#include "Spell.h"
#include "Item.h"
#include <string>
#include <vector>
#include "Player.h"
#include <iostream>
#include <cassert>
#include <string>
#include <algorithm>
#include <map>

class HumanPlayer : public Player {
public:
    // Traits
    std::string name;
    std::string pclass; // Cleric, Mage, Ranger, Warrior
    std::string race; // Dwarf, Elf, Halfling, Human
    
    // Attributes
    int strength = 12; // Natural athleticism, bodily power
    int dexterity = 12; // Physical agility, reflexes, balance, poise
    int charisma = 12; // Confidence, eloquence, leadership
    int intellect = 12; // Mental acuity, information recall, analytical skill
    int wisdom = 12; // Awareness, intuition, insight
    int endurance = 12; // Health, stamina, vital force
    int start_hp = 10; // Can't go over starting hp
    int hp = 10; // If reduced to 0, knocked out
    int start_focus = 0; // Can't go over starting hp
    int focus = 0; // Used for casting spells
    int armor = 10; // Protects from attacks
    
    std::pair<int,int> location = {0,0};
    
    std::vector<std::string> gear_list = {};
    std::vector<std::string> spell_deck = {};
    std::vector<std::pair<std::string, std::pair<int, int>>> effects = {};
    
    HumanPlayer(std::string name_in, std::string race_in, std::string pclass_in)
    : name(name_in), race(race_in), pclass(pclass_in) {
        if(pclass == "Cleric"){
            strength = 13;
            dexterity = 10;
            charisma = 12;
            intellect = 12;
            wisdom = 15;
            endurance = 10;
            hp = 8;
            focus = 6;
        }
        if(pclass == "Mage"){
            strength = 8;
            dexterity = 12;
            charisma = 13;
            intellect = 15;
            wisdom = 14;
            endurance = 10;
            hp = 6;
            focus = 8;
        }
        if(pclass == "Ranger"){
            strength = 12;
            dexterity = 15;
            charisma = 14;
            intellect = 13;
            wisdom = 8;
            endurance = 10;
            hp = 8;
        }
        if(pclass == "Warrior"){
            strength = 15;
            dexterity = 13;
            charisma = 10;
            intellect = 8;
            wisdom = 12;
            endurance = 14;
            hp = 10;
        }
        if(race == "Dwarf"){
            strength += 2;
            endurance += 2;
            wisdom += 1;
        }
        if(race == "Elf"){
            dexterity += 2;
            intellect += 2;
            wisdom += 1;
            focus += 2;
        }
        if(race == "Halfling"){
            dexterity += 2;
            endurance += 2;
            charisma += 1;
            focus += 1;
        }
        if(race == "Human"){
            strength += 1;
            dexterity += 1;
            intellect += 1;
            wisdom += 1;
            charisma += 1;
        }
        hp += MODS.at(endurance);
        start_hp = hp;
        armor += MODS.at(dexterity);
        start_focus = focus;
    }
    
    const std::string & get_name() const override{
        return name;
    }
    
    int & get_hp() override{
        return hp;
    }
    int & get_starthp() override{
        return start_hp;
    }
    void set_hp(int hitpts) override{
        if(hitpts <= 0){
            hp = 0;
        }
        else{
            hp = hitpts;
        }
    }
    void set_starthp(int hitpts) override{
        if(hitpts <= 0){
            start_hp = 0;
        }
        else{
            start_hp = hitpts;
        }
    }
    
    int & get_focus() override{
        return focus;
    }
    int & get_startfocus() override{
        return start_focus;
    }
    void set_focus(int focuspts) override{
        if(focuspts <= 0){
            focus = 0;
        }
        else{
            focus = focuspts;
        }
    }
    void set_startfocus(int focuspts) override{
        if(focuspts <= 0){
            start_focus = 0;
        }
        else{
            start_focus = focuspts;
        }
    }
    
    int & get_armor() override{
        return armor;
    }
    void set_armor(int armorpts) override{
        if(armorpts <= 0){
            armor = 0;
        }
        else{
            armor = armorpts;
        }
    }
    int & get_ability(std::string ability) override {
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
    void set_ability(std::string ability, int abilitypts) override{
        if(ability == "strength"){
            if(abilitypts <= 0){
                strength = 0;
            }
            else{
                strength = abilitypts;
            }
        }
        else if(ability == "dexterity"){
            if(abilitypts <= 0){
                dexterity = 0;
            }
            else{
                dexterity = abilitypts;
            }
        }
        else if(ability == "intellect"){
            if(abilitypts <= 0){
                intellect = 0;
            }
            else{
                intellect = abilitypts;
            }
        }
        else if(ability == "wisdom"){
            if(abilitypts <= 0){
                wisdom = 0;
            }
            else{
                wisdom = abilitypts;
            }
        }
        else if(ability == "endurance"){
            if(abilitypts <= 0){
                endurance = 0;
            }
            else{
                endurance = abilitypts;
            }
        }
        else{
            if(abilitypts <= 0){
                charisma = 0;
            }
            else{
                charisma = abilitypts;
            }
        }
    }
    
    std::pair<int,int> & get_location() override{
        return location;
    }
    
    void change_location(std::pair<int, int> newlocation) override{
        location = newlocation;
    }
    
    bool player_move(std::string direction, size_t mapsize) override{
        std::pair<int,int> current_location = location;
        std::pair<int,int> newlocation;
        if(direction == "north"){
            if(current_location.first == 0){
                std::cout << "invalid move" << std::endl;
                return false;
            }
            newlocation = {current_location.first - 1, current_location.second};
            change_location(newlocation);
            return true;
        }
        if(direction == "south"){
            if(current_location.first == mapsize - 1){
                std::cout << "invalid move" << std::endl;
                return false;
            }
            newlocation = {current_location.first + 1, current_location.second};
            change_location(newlocation);
            return true;
        }
        if(direction == "west"){
            if(current_location.second == 0){
                std::cout << "invalid move" << std::endl;
                return false;
            }
            newlocation = {current_location.first, current_location.second - 1};
            change_location(newlocation);
            return true;
        }
        if(direction == "east"){
            if(current_location.second == mapsize - 1){
                std::cout << "invalid move" << std::endl;
                return false;
            }
            newlocation = {current_location.first, current_location.second + 1};
            change_location(newlocation);
            return true;
        }
        std::cout << "invalid direction" << std::endl;
        return false;
    }
    
    void player_rest() override{
        std::cout << "resting" << std::endl;
        hp = std::min(hp + 5, start_hp);
        focus = std::min(focus + 3, start_focus);
    }
    
    void add_effect(std::string name, std::pair<int, int> rounds) override{
        effects.push_back(std::make_pair(name, rounds));
    }
    
    void player_effects(int round_count) override{
        for(int i = 0; i < effects.size(); i ++){
            Spell *spell = Spell_factory(effects.at(i).first);
            if(round_count == effects.at(i).second.second){
                spell->effects(this, "remove");
                std::cout << "removing " << effects.at(i).first << std::endl;
                effects.erase(effects.begin() + i);
            }
            else{
                std::cout << effects.at(i).first << std::endl;
                spell->effects(this, "make");
            }
        }
    }
    
    int die_twenty(){
        srand(static_cast<unsigned int>(time(0)));
        int randomNumber = rand();
        int die = (randomNumber % 20) + 1;
        std::cout << "you rolled " << die << std::endl;
        return die;
    }
    
    int die_four(){
        srand(static_cast<unsigned int>(time(0)));
        int randomNumber = rand();
        int die = (randomNumber % 4) + 1;
        return die;
    }
    
    bool player_pass_abilitycheck(std::string ability, int DC) override{
        int roll = die_twenty();
        int mod = MODS.at(get_ability(ability));
        if (roll + mod > DC){
            return true;
        }
        return false;
    }
    
    int player_attack(Monster& target, std::string attack_type) override{
        int dmg, mod, roll = 0;
        if(attack_type == "melee"){
            mod = MODS.at(get_ability("strength"));
            roll = die_twenty();
            if(roll == 20){
                dmg = die_four() * 2;
            }
            else if (roll > target.get_armor()){
                dmg = die_four() + mod;
            }
            else{
                dmg = 0;
            }
        }
        else{
            mod = MODS.at(get_ability("dexterity"));
            roll = die_twenty();
            if(roll == 20){
                dmg = die_four() * 2;
            }
            else if (roll > target.get_armor()){
                dmg = die_four() + mod;
            }
            else{
                dmg = 0;
            }
        }
        return dmg;
    }
    
  bool player_disarm(std::pair<int,int> room) override{
        int roll = die_twenty();
        int mod = MODS.at(get_ability("intellect"));
        if(roll + mod > 10){
            std::cout << "you successfully disarmed the trap" << std::endl;
            return true;
        }
        else{
            std::cout << "you failed to disarm the trap" << std::endl;
            return false;
        }
    }
    
    bool player_loot(std::pair<int,int> room) override{
        std::cout << "rolling for wisdom: ";
        int roll = die_twenty();
        int mod = MODS.at(get_ability("wisdom"));
        if(roll + mod > 10){
            return true;
        }
        else{
            std::cout << "try opening your eyes next time" << std::endl;
            return false;
        }
    }
    
    void print_deck(std::vector<std::string> deck) const {
        if(deck.size() == 0){
            std::cout << "nothing. perhaps you need to study more." << std::endl;
            return;
        }
        std::cout << "currently in your deck: ";
        for(int i = 0; i < deck.size(); ++i){
            std::cout << deck.at(i) << std::endl;
        }
    }
    
    void print_gear(std::vector<std::string> gear) const {
        if(gear.size() == 0){
            std::cout << "nothing. perhaps you need to work harder." << std::endl;
            return;
        }
        std::cout << "currently equipped: ";
        for(int i = 0; i < gear.size(); ++i){
            std::cout << gear.at(i) << std::endl;
        }
    }
    
    void learn_spell(std::string type) override{
        int discard;
        if(spell_deck.size() < MAX_DECK_SIZE){
            spell_deck.push_back(type);
        }
        else{
            bool done = false;
            while(!done){
                std::cout << "which number spell do you want to forget?" << std::endl;
                print_deck(spell_deck);
                std::cin >> discard;
                if(!(discard > spell_deck.size())){
                    done = true;
                    spell_deck.erase(spell_deck.begin() + discard);
                    return;
                }
                done = false;
                std::cout << "not a valid discard choice" << std::endl;
            }
        }
    }
    
    void forget_spell(std::string spell) override{
        for(int i = 0; i < spell_deck.size(); i ++){
            if(spell_deck.at(i) == spell){
                spell_deck.erase(spell_deck.begin() + i);
                std::cout << "you forgot: " << spell << std::endl;
                return;
            }
        }
        std::cout << "you don't currently know that spell???" << std::endl;
    }

    bool check_deck(std::string spell) const {
        for(int i = 0; i < spell_deck.size(); i ++){
            if(spell_deck.at(i) == spell){
                return true;
            }
        }
        std::cout << "You don't know that spell. Spells in your deck include: " << std::endl;
        print_deck(spell_deck);
        return false;
    }
    
    bool player_cast(std::vector<Player*> players, std::map<std::string, Monster*> monsters, size_t mapsize, int round_count) override{
        std::string spellchoice, target;
        std::cout << "what spell are you casting? magic is finicky so be case sensitive, or type nevermind to void action choice." << std::endl;
        std::cin >> spellchoice;
        
        if (spellchoice == "nevermind"){
            return false;
        }
        if (check_deck(spellchoice)){
            Spell *spell = Spell_factory(spellchoice);
            if(get_focus() < spell->get_cost()){
                std::cout << "you don't seem to have enough focus to cast this spell, voiding action choice." << std::endl;
                delete spell;
                return false;
            }
            // spend focus and try to cast spell
            // set_focus(get_focus() - spell->get_cost());
            if(spell->cast(this, players, monsters, mapsize, round_count)) {
                set_focus(get_focus() - spell->get_cost());
                delete spell;
                return true;
            }
            delete spell;
            return false;
        }
        return false;
     }
    
    void equip_item(Item& item) override{
        std::string decision;
        std::string type = item.get_type();
        if(type == "Headgear"){
            for(int i = 0; i < gear_list.size(); ++i){
                Item *gear = Item_factory(gear_list.at(i));
                if(gear->get_type() == "Headgear"){
                    std::cout << "you already have headgear: ";
                    gear->print_stats();
                    std::cout << "are you sure you would like to replace it? yes or no" << std::endl;
                    std::cin >> decision;
                    if(decision == "yes"){
                        // remove old item
                        gear->item_change(this, "remove");
                        gear_list.erase(gear_list.begin() + i);
                        delete gear;
                        // equip new item
                        gear_list.push_back(item.get_name());
                        item.item_change(this, "equip");
                        return;
                    }
                    delete gear;
                    return;
                }
            } // end of for loop
            gear_list.push_back(item.get_name());
            item.item_change(this, "equip");
            return;
        } // end of Headgear
        if(type == "Footgear"){
            for(int i = 0; i < gear_list.size(); ++i){
                Item *gear = Item_factory(gear_list.at(i));
                if(gear->get_type() == "Footgear"){
                    std::cout << "you already have footgear: ";
                    gear->print_stats();
                    std::cout << "are you sure you would like to replace it? yes or no" << std::endl;
                    std::cin >> decision;
                    if(decision == "yes"){
                        // remove old item
                        gear->item_change(this, "remove");
                        gear_list.erase(gear_list.begin() + i);
                        delete gear;
                        // equip new item
                        gear_list.push_back(item.get_name());
                        item.item_change(this, "equip");
                        return;
                    }
                    delete gear;
                    return;
                }
            } // end of for loop
            gear_list.push_back(item.get_name());
            item.item_change(this, "equip");
            return;
        } // end of Footgear
        if(type == "Armor"){
            for(int i = 0; i < gear_list.size(); ++i){
                Item *gear = Item_factory(gear_list.at(i));
                if(gear->get_type() == "Armor"){
                    std::cout << "you already have Armor: ";
                    gear->print_stats();
                    std::cout << "are you sure you would like to replace it? yes or no" << std::endl;
                    std::cin >> decision;
                    if(decision == "yes"){
                        // remove old item
                        gear->item_change(this, "remove");
                        gear_list.erase(gear_list.begin() + i);
                        delete gear;
                        // equip new item
                        gear_list.push_back(item.get_name());
                        item.item_change(this, "equip");
                        return;
                    }
                    delete gear;
                    return;
                }
            } // end of for loop
            gear_list.push_back(item.get_name());
            item.item_change(this, "equip");
            return;
        } // end of Armor
        if(type == "Necklace"){
            int necklaces = 0;
            int first = 0;
            int second = 0;
            for(int i = 0; i < gear_list.size(); ++i){
                Item *gear = Item_factory(gear_list.at(i));
                if(gear->get_type() == "Necklace"){
                    necklaces += 1;
                    if(necklaces == 1){
                        first = i;
                    }
                    if(necklaces == 2){
                        second = i;
                        std::cout << "you already have two necklaces, " << std::endl;
                        Item *firstgear = Item_factory(gear_list.at(first));
                        firstgear->print_stats();
                        gear->print_stats();
                        std::cout << "which necklace would you like to unequip? first, second, or nevermind?" << std::endl;
                        std::cin >> decision;
                        if(decision == "first"){
                            firstgear->item_change(this, "remove");
                            gear_list.erase(gear_list.begin() + first);
                            delete firstgear;
                        }
                        if(decision == "second"){
                            gear->item_change(this, "remove");
                            gear_list.erase(gear_list.begin() + second);
                            delete gear;
                        }
                        if(decision == "nevermind"){
                            return;
                        }
                        // equip new item
                        gear_list.push_back(item.get_name());
                        item.item_change(this, "equip");
                        return;
                    }
                }
            }
            // equip new item
            gear_list.push_back(item.get_name());
            item.item_change(this, "equip");
            return;
        } // end of Necklace
        if(type == "Hand"){
            int hands = 0;
            int first = 0;
            int second = 0;
            for(int i = 0; i < gear_list.size(); ++i){
                Item *gear = Item_factory(gear_list.at(i));
                if(gear->get_type() == "Hand"){
                    hands += 1;
                    if(hands == 1){
                        first = i;
                    }
                    if(hands == 2){
                        second = i;
                        std::cout << "both your hands are full" << std::endl;
                        Item *firstgear = Item_factory(gear_list.at(first));
                        firstgear->print_stats();
                        gear->print_stats();
                        std::cout << "which item would you like to unequip? first, second, or nevermind?" << std::endl;
                        std::cin >> decision;
                        if(decision == "first"){
                            firstgear->item_change(this, "remove");
                            gear_list.erase(gear_list.begin() + first);
                            delete firstgear;
                        }
                        if(decision == "second"){
                            gear->item_change(this, "remove");
                            gear_list.erase(gear_list.begin() + second);
                            delete gear;
                        }
                        if(decision == "nevermind"){
                            return;
                        }
                        // equip new item
                        gear_list.push_back(item.get_name());
                        item.item_change(this, "equip");
                        return;
                    }
                }
                if(gear->get_type() == "TwoHands"){
                    std::cout << "both your hands are full" << std::endl;
                    gear->print_stats();
                    std::cout << "are you sure you would like to replace it? yes or no" << std::endl;
                    std::cin >> decision;
                    if(decision == "yes"){
                        // remove old item
                        gear->item_change(this, "remove");
                        gear_list.erase(gear_list.begin() + i);
                        delete gear;
                        // equip new item
                        gear_list.push_back(item.get_name());
                        item.item_change(this, "equip");
                        return;
                    }
                    delete gear;
                    return;
                }
            }
            // equip new item
            gear_list.push_back(item.get_name());
            item.item_change(this, "equip");
            return;
        } // end of Hand
        if(type == "TwoHands"){
            int hands = 0;
            int first = 0;
            int second = 0;
            for(int i = 0; i < gear_list.size(); ++i){
                Item *gear = Item_factory(gear_list.at(i));
                if(gear->get_type() == "TwoHands"){
                    std::cout << "you already have a two-handed item: ";
                    gear->print_stats();
                    std::cout << "are you sure you would like to replace it? yes or no" << std::endl;
                    std::cin >> decision;
                    if(decision == "yes"){
                        // remove old item
                        gear->item_change(this, "remove");
                        gear_list.erase(gear_list.begin() + i);
                        delete gear;
                        // equip new item
                        gear_list.push_back(item.get_name());
                        item.item_change(this, "equip");
                        return;
                    }
                    delete gear;
                    return;
                }
                if(gear->get_type() == "Hand"){
                    hands += 1;
                    if(hands == 1){
                        first = i;
                    }
                    if(hands == 2){
                        second = i;
                        std::cout << "you already have an items in both your hands: ";
                        Item *firstgear = Item_factory(gear_list.at(first));
                        firstgear->print_stats();
                        gear->print_stats();
                        std::cout << "are you sure you would like to replace them? yes or no" << std::endl;
                        if(decision == "yes"){
                            firstgear->item_change(this, "remove");
                            gear->item_change(this, "remove");
                            gear_list.erase(gear_list.begin() + i);
                            gear_list.erase(gear_list.begin() + first);
                            delete firstgear;
                            delete gear;
                            gear_list.push_back(item.get_name());
                            item.item_change(this, "equip");
                            return;
                        }
                        delete firstgear;
                        delete gear;
                        return;
                    }
                }
            } // end of for loop
            if(hands != 0){
                std::cout << "you already have an item your hand: ";
                Item *gear = Item_factory(gear_list.at(first));
                gear->print_stats();
                std::cout << "are you sure you would like to replace it? yes or no" << std::endl;
                std::cin >> decision;
                if(decision == "yes"){
                    // remove old item
                    gear->item_change(this, "remove");
                    gear_list.erase(gear_list.begin() + first);
                    delete gear;
                    // equip new item
                    gear_list.push_back(item.get_name());
                    item.item_change(this, "equip");
                    return;
                }
                delete gear;
                return;
            }
            // equip new item
            gear_list.push_back(item.get_name());
            item.item_change(this, "equip");
            return;
        } // end of TwoHands
    }
    
    void discard_item(std::string item) override{
        for(int i = 0; i < gear_list.size(); ++i){
            Item *gear = Item_factory(gear_list.at(i));
            if(gear->get_name() == item){
                // remove
                gear->item_change(this, "remove");
                gear_list.erase(gear_list.begin() + i);
                std::cout << "you dropped: " << item << std::endl;
                return;
            }
        } // end of for loop no matching items
        std::cout << "you don't currently have that item equipped???" << std::endl;
    }
    
    void print_player_stats() override{
        bool none = false;
        std::string question;
        std::cout << "next time take a note..." << std::endl;
        std::cout << "this player is at: (" << location.first << "," << location.second << ") and has " << hp
        << " hitpoints and " << focus << " focuspoints" << " " << std::endl;
        std::cout << "other things you can ask about: Skill Attributes, Equipped Items, Learned Spells," << std::endl;
        std::cout << "Base Traits or None." << std::endl;
        while(!none){
            std::cin >> std::ws;
            std::getline (std::cin, question);
            if(question == "Skill Attributes"){
                std::cout << "Strength is: " << strength << " Dexterity is: " << dexterity << " Charisma is: " << charisma;
                std::cout << " Intellect is: " << intellect << " Wisdom is: " << wisdom << std::endl;
                std::cout << " Endurance is: " << endurance << " Armor is: " << armor << std::endl;
            }
            if(question == "Equipped Items"){
                print_gear(gear_list);
            }
            if(question == "Learned Spells"){
                print_deck(spell_deck);
            }
            if(question == "Base Traits"){
                std::cout << "geez you can't even remember those??? name is: " << name << " class is: " << pclass;
                std::cout << " race is: " << race << std::endl;
            }
            if(question == "None"){
                none = true;
                std::cout << "hopefully you wrote some things down." << std::endl;
                return;
            }
            if(question != "Skill Attributes" && question != "Equipped Items" && question != "Learned Spells"
               && question != "Base Traits" && question != "None"){
                std::cout << "i don't know anything about that." << std::endl;
            }
            // std::cout << "anything else?" << std::endl;
            std::cout << "other things you can ask about: Skill Attributes, Equipped Items, Learned Spells," << std::endl;
            std::cout << "Base Traits or None." << std::endl;
        }
    }
    
};


// TODO: create strategy for computer companions to follow if solo play
class ComputerCompanion : public Player{
private:
    int strength = 12; // Natural athleticism, bodily power
    int dexterity = 12; // Physical agility, reflexes, balance, poise
    int charisma = 12; // Confidence, eloquence, leadership
    int intellect = 12; // Mental acuity, information recall, analytical skill
    int wisdom = 12; // Awareness, intuition, insight
    int endurance = 12; // Health, stamina, vital force
    int hp = 10;
    int start_hp = 10;
    int focus = 10;
    int start_focus = 10;
    int armor = 10 + dexterity;
public:
    std::string name;
    std::string pclass;
    std::string race;
    
    std::pair<int,int> location = {0,0};
    
    ComputerCompanion(std::string name_in, std::string race_in, std::string pclass_in)
    : name(name_in), race(race_in), pclass(pclass_in) {}
    
    const std::string & get_name() const override{
        return name;
    }
    
    int & get_hp() override{
        return hp;
    }
    
    void set_hp(int hitpts) override{
        hp = hitpts;
    }
    
    void set_starthp(int hitpts) override{
        start_hp = hitpts;
    }
    
    int & get_starthp() override{
        return start_hp;
    }
    
    int & get_focus() override{
        return hp;
    }
    
    int & get_startfocus() override{
        return start_focus;
    }
    
    void set_focus(int focuspts) override{
        focus = focuspts;
    }
    
    void set_startfocus(int focuspts) override{
        start_focus = focuspts;
    }
    
    int & get_armor() override{
        return armor;
    }
    
    void set_armor(int armorpts) override{
        if(armorpts <= 0){
            armor = 0;
        }
        else{
            armor = armorpts;
        }
    }
    
    int & get_ability(std::string ability) override {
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
    
    void set_ability(std::string ability, int abilitypts) override{
        if(ability == "strength"){
            if(abilitypts <= 0){
                strength = 0;
            }
            else{
                strength = abilitypts;
            }
        }
        else if(ability == "dexterity"){
            if(abilitypts <= 0){
                dexterity = 0;
            }
            else{
                dexterity = abilitypts;
            }
        }
        else if(ability == "intellect"){
            if(abilitypts <= 0){
                intellect = 0;
            }
            else{
                intellect = abilitypts;
            }
        }
        else if(ability == "wisdom"){
            if(abilitypts <= 0){
                wisdom = 0;
            }
            else{
                wisdom = abilitypts;
            }
        }
        else if(ability == "endurance"){
            if(abilitypts <= 0){
                endurance = 0;
            }
            else{
                endurance = abilitypts;
            }
        }
        else{
            if(abilitypts <= 0){
                charisma = 0;
            }
            else{
                charisma = abilitypts;
            }
        }
    }
    
    std::pair<int,int> & get_location() override{
        return location;
    }
    
    void print_player_stats() override{
        std::cout << "not done print player stats";
    }
    
    void add_effect(std::string name, std::pair<int, int> rounds) override{
        std::cout << "not done add effects";
    }
    
    void player_effects(int round_count) override{
        std::cout << "not done player effects";
    }
    
    void player_rest() override{
        std::cout << "not done player rest";
    }
    
    void change_location(std::pair<int, int> location) override{
        std::cout << "not done location change";
    }
    
   bool player_move(std::string direction, size_t mapsize) override{
       std::cout << "not done player move";
       return false;
    }
    
    int player_attack(Monster& target, std::string attack_type) override{
        std::cout << "not done player attack";
        return 0;
    }
    
    bool player_loot(std::pair<int,int> room) override{
        std::cout << "not done loot";
        return false;
    }
    
    bool player_disarm(std::pair<int,int> room) override{
        std::cout << "not done disarm";
        return false;
    }
    
    bool player_pass_abilitycheck(std::string direction, int DC) override{
        std::cout << "not done ability check";
        return false;
    }
    
    bool player_cast(std::vector<Player*> players, std::map<std::string, Monster*> monsters, size_t mapsize, int round_count) override{
        std::cout << "not done cast spell" << std::endl;
        return false;
     }
    
    void learn_spell(std::string type) override {
        std::cout << "not done learn spell" << std::endl;
        return;
    }
    
    void forget_spell(std::string type) override {
        std::cout << "not done forget spell" << std::endl;
        return;
    }
    
    void equip_item(Item& item) override{
        std::cout << "not done equip" << std::endl;
        return;
    }
    
    void discard_item(std::string item) override{
        std::cout << "not done discard" << std::endl;
    }
    
};


Player * Player_factory(const std::string &name, const std::string &strategy, const std::string &race, const std::string &pclass){
    if(strategy == "Human"){
        return new HumanPlayer(name, race, pclass);
    }
    else{
        return new ComputerCompanion(name, race, pclass);
    }
    assert(false);
    return nullptr;
    
}

std::ostream & operator<<(std::ostream &os, const Player &p){
    os << p.get_name();
    return os;
}
