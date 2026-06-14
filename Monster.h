#ifndef MONSTER_H
#define MONSTER_H

#pragma once

class Player; // forward declaration

#include <stdio.h>
#include <string>
#include <vector>
#include <iostream>
#include <cassert>
#include <string>
#include <algorithm>
#include <map>

class Monster {
public:
    const std::map<int, int> MODS = {
        {7, 1}, {8, 2}, {9, 2}, {10, 3}, {11, 3}, {12, 4},
        {13, 4}, {14, 5}, {15, 5}, {16, 6}, {17, 6}, {18, 7}
    };
    virtual int & get_hp() = 0;
    virtual void set_hp(int hitpts) = 0;
    virtual int & get_armor() = 0;
    virtual std::pair<int,int> & get_location() = 0;
    virtual int & get_ability(std::string ability) = 0;
    virtual void change_location(std::pair<int, int> newlocation) = 0;
    virtual void add_effect(std::string name, std::pair<int, int> rounds) = 0;
    virtual void monster_effects(int round_count) = 0;
    virtual int monster_attack(Player& target, std::string attack_type) = 0;

    virtual ~Monster() {}
};

Monster * Monster_factory(const std::string &type);

#endif /* Monster_h */
