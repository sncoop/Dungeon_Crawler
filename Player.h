#ifndef PLAYER_H
#define PLAYER_H

#pragma once

#include "Monster.h"
#include "Spell.h"
#include "Item.h"
#include <string>
#include <vector>
#include <map>

class Player {
public:
    static const int MAX_DECK_SIZE = 3;
    const std::map<int, int> MODS = {
        {7, -2}, {8, -1}, {9, -1}, {10, 0}, {11, 0}, {12, 1},
        {13, 1}, {14, 2}, {15, 2}, {16, 3}, {17, 3}, {18, 4}
    };
    virtual const std::string & get_name() const = 0;
    virtual int & get_hp() = 0;
    virtual int & get_starthp() = 0;
    virtual void set_hp(int hitpts) = 0;
    virtual void set_starthp(int hitpts) = 0;
    virtual int & get_focus() = 0;
    virtual int & get_startfocus() = 0;
    virtual void set_focus(int focuspts) = 0;
    virtual void set_startfocus(int focuspts) = 0;
    virtual int & get_armor() = 0;
    virtual void set_armor(int armorpts) = 0;
    virtual int & get_ability(std::string ability) = 0;
    virtual void set_ability(std::string ability, int abilitypts) = 0;
    virtual std::pair<int,int> & get_location() = 0;
    virtual void change_location(std::pair<int, int> location) = 0;
    virtual bool player_move(std::string direction, size_t mapsize) = 0;
    virtual bool player_pass_abilitycheck(std::string ability, int DC) = 0;
    virtual void player_rest() = 0;
    virtual void add_effect(std::string name, std::pair<int, int> rounds) = 0;
    virtual void player_effects(int round_count) = 0;
    virtual bool player_loot(std::pair<int,int> room) = 0;
    virtual bool player_disarm(std::pair<int,int> room) = 0;
    virtual int player_attack(Monster& target, std::string attack_type) = 0;
    virtual void learn_spell(std::string type) = 0;
    virtual void forget_spell(std::string spell) = 0;
    virtual bool player_cast(std::vector<Player*> players, std::map<std::string, Monster*> monsters, size_t mapsize, int round_count) = 0;
    virtual void equip_item(Item& item) = 0;
    virtual void discard_item(std::string item) = 0;
    virtual void print_player_stats() = 0;

  virtual ~Player() {}
};

Player * Player_factory(const std::string &name, const std::string &strategy, const std::string &race, const std::string &pclass);

std::ostream& operator<<(std::ostream &os, Player& p);
//std::ostream & operator<<(std::ostream &os, const Player &p);

#endif
