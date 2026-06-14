#include "Player.h"
#include <cassert>
#include <iostream>
#include <string>
#include "Item.h"

class BroadSword : public Item {
public:
    std::string name = "BroadSword";
    std::string type = "Hand";
    
    BroadSword() : Item() {}
    
    const std::string & get_name() const override{
        return name;
    }
    
    const std::string & get_type() const override{
        return type;
    }
    
    void item_change(Player* player, std::string change) override {
        if(change == "equip"){
            player->set_ability("strength", player->get_ability("strength") + 1);
        }
        else{
            player->set_ability("strength", player->get_ability("strength") - 1);
        }
    }
    
    void print_stats() override{
        std::cout << "the BroadSword is held in 1 hand and increases your strength by 1." << std::endl;
    }
};

class TopHat : public Item {
public:
    std::string name = "TopHat";
    std::string type = "Headgear";
    
    TopHat() : Item() {}
    
    const std::string & get_name() const override{
        return name;
    }
    
    const std::string & get_type() const override{
        return type;
    }
    
    void item_change(Player* player, std::string change) override {
        if(change == "equip"){
            player->set_ability("charisma", player->get_ability("charisma") + 1);
        }
        else{
            player->set_ability("charisma", player->get_ability("charisma") - 1);
        }
    }
    
    void print_stats() override{
        std::cout << "the TopHat is headgear that will increase your charisma by 1" << std::endl;
    }
};

class MagesAmulet : public Item {
public:
    std::string name = "MagesAmulet";
    std::string type = "Necklace";
    
    MagesAmulet() : Item() {}
    
    const std::string & get_name() const override{
        return name;
    }
    
    const std::string & get_type() const override{
        return type;
    }
    
    void item_change(Player* player, std::string change) override {
        if(change == "equip"){
            player->set_ability("intellect", player->get_ability("intellect") + 1);
            player->set_startfocus(player->get_startfocus() + 1);
        }
        else{
            player->set_ability("intellect", player->get_ability("intellect") - 1);
            player->set_startfocus(player->get_startfocus() - 1);
            if(player->get_focus() > player->get_startfocus()){
                player->set_focus(player->get_startfocus());
            }
        }
    }

    void print_stats() override{
        std::cout << "the mage's amulet is a necklace that will increase your intellect by 1 and your base focuspoints by 1" << std::endl;
    }
};

class Chainmail : public Item {
public:
    std::string name = "Chainmail";
    std::string type = "Armor";

    Chainmail() : Item() {}
    
    const std::string & get_name() const override{
        return name;
    }

    const std::string & get_type() const override{
        return type;
    }

    void item_change(Player* player, std::string change) override {
        if(change == "equip"){
            player->set_armor(player->get_armor() + 1);
        }
        else{
            player->set_armor(player->get_armor() - 1);
        }
    }
    
    void print_stats() override{
        std::cout << "this chainmail is worn as armor and will increase your armor by 1" << std::endl;
    }
};

class MagicChainmail : public Item {
public:
    std::string name = "MagicChainmail";
    std::string type = "Armor";

    MagicChainmail() : Item() {}
    
    const std::string & get_name() const override{
        return name;
    }

    const std::string & get_type() const override{
        return type;
    }
    
    void item_change(Player* player, std::string change) override {
        if(change == "equip"){
            player->set_armor(player->get_armor() + 1);
            player->set_starthp(player->get_starthp() + 1);
        }
        else{
            player->set_armor(player->get_armor() - 1);
            player->set_starthp(player->get_starthp() - 1);
            if(player->get_hp() > player->get_starthp()){
                player->set_hp(player->get_starthp());
            }
        }
    }

    void print_stats() override{
        std::cout << "the magicchainmail is worn as armor and will increase your armor by 1 and your base healthpoints by 1" << std::endl;
    }
};

class DoubleSwords : public Item {
public:
    std::string name = "DoubleSwords";
    std::string type = "TwoHands";

    DoubleSwords() : Item() {}

    const std::string & get_name() const override{
        return name;
    }

    const std::string & get_type() const override{
        return type;
    }

    void item_change(Player* player, std::string change) override {
        if(change == "equip"){
            player->set_ability("strength", player->get_ability("strength") + 3);
        }
        else{
            player->set_ability("strength", player->get_ability("strength") - 3);
        }
    }

    void print_stats() override{
        std::cout << "the doubleswords are held with both hands and will increase your strength by 3" << std::endl;
    }
};

class Axe : public Item {
public:
    std::string name = "Axe";
    std::string type = "Hand";

    Axe() : Item() {}

    const std::string & get_name() const override{
        return name;
    }

    const std::string & get_type() const override{
        return type;
    }
    
    void item_change(Player* player, std::string change) override {
        if(change == "equip"){
            player->set_ability("strength", player->get_ability("strength") + 1);
        }
        else{
            player->set_ability("strength", player->get_ability("strength") - 1);
        }
    }

    void print_stats() override{
        std::cout << "the axe is held with 1 hand and will increase your strength by 1" << std::endl;
    }
};

class Cleats: public Item {
public:
    std::string name = "Cleats";
    std::string type = "Footgear";

    Cleats() : Item() {}

    const std::string & get_name() const override{
        return name;
    }

    const std::string & get_type() const override{
        return type;
    }

    void item_change(Player* player, std::string change) override {
        if(change == "equip"){
            player->set_ability("dexterity", player->get_ability("dexterity") + 1);
        }
        else{
            player->set_ability("dexterity", player->get_ability("dexterity") - 1);
        }
    }

    void print_stats() override{
        std::cout << "the cleats are footgear that will increase your dexterity by 1" << std::endl;
    }
};

Item * Item_factory(const std::string &name){
    if(name == "BroadSword"){
        return new BroadSword();
    }
    if(name == "TopHat"){
        return new TopHat();
    }
    if(name == "MagesAmulet"){
        return new MagesAmulet();
    }
    if(name == "Chainmail"){
        return new Chainmail();
    }
    if(name == "MagicChainmail"){
        return new MagicChainmail();
    }
    if(name == "DoubleSwords"){
        return new DoubleSwords();
    }
    if(name == "Axe"){
        return new Axe();
    }
    if(name == "Cleats"){
        return new Cleats();
    }
    assert(false);
    return nullptr;
}

