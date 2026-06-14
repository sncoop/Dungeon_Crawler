#ifndef ITEM_H
#define ITEM_H

#pragma once

class Player; // forward declaration

#include <stdio.h>
#include <string>
#include <vector>
#include <map>
#include <iostream>
#include <cassert>

class Item {
public:
    virtual const std::string & get_name() const = 0;
    virtual const std::string & get_type() const = 0;
    virtual void item_change(Player* player, std::string change) = 0;
    virtual void print_stats() = 0;
    
    virtual ~Item() {}
};

Item * Item_factory(const std::string &type);

#endif /* item_h */
