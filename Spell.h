#ifndef SPELL_H
#define SPELL_H

#pragma once

class Player; // forward declaration
class Monster; // forward declaration

#include <stdio.h>
#include <string>
#include <vector>
#include <map>
#include <iostream>
#include <cassert>

class Spell {
public:
    virtual int & get_cost() = 0;
    virtual bool cast(Player* castor, std::vector<Player*> players, std::map<std::string, Monster*> monsters, size_t mapsize, int round_count) = 0;
    virtual void effects(Player* player, std::string action) = 0;
    virtual void effects(Monster* monster, std::string action) = 0;
    virtual void print_stats() = 0;
    
    virtual ~Spell() {}
};

Spell * Spell_factory(const std::string &type);

#endif /* spell_h */
