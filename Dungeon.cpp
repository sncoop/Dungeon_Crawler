//
//  Dungeon.cpp
//  Dungeon Crawler
//
//  Created by Sara Cooper on 7/13/22.
//

#include <string>
#include <vector>
#include "Player.h"
#include "Monster.h"
#include "Item.h"
#include "Spell.h"
#include "Pack.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cassert>
#include <string>
#include <map>
#include <cmath>

using namespace std;

struct Room{
    bool discovered = false;
    bool has_trap = false;
    bool trap_disarmed = true;
    bool has_monster = false;
    bool is_looted = false;
    size_t room_row = 0;
    size_t room_col = 0;
};

class Crawler {
private:
    size_t size = 0;
    unsigned int start_row = 0;
    unsigned int start_col = 0;
    int round_count = 1;
    int monster_count = 0;
    int killed_count = 0;
public:
    ifstream& map_stream;
    vector<vector<Room>> map;
    vector<Player*> players;
    vector<std::string> monster_types = {"Goblin", "SpiritSkeleton", "GiantRat"};
    Pack the_spellpack;
    Pack the_itempack;
    std::map<std::string, Monster*> monsters;
    const std::map<std::string, int> DCS = {{"very easy", 5}, {"easy", 10}, {"medium", 15}, {"hard", 20}};
    bool boss_dead = false;
    
    Crawler(vector<Player*> players_in, ifstream& map_in, Pack spellpack_in, Pack itempack_in)
    :players(players_in), map_stream(map_in), the_spellpack(spellpack_in), the_itempack(itempack_in){}

    void read_map(){
        string junk;
        map_stream >> junk >> size;
        map_stream >> junk >> start_row >> start_col;
        if(start_row >= size){
            cerr << "Invalid starting row\n";
            exit(1);
        }
        if(start_col >= size){
            cerr << "Invalid starting column\n";
            exit(1);
        }
        
        map.resize(size, vector<Room>(size));
        
        for(size_t row = 0; row < size; row++){
            for(size_t col = 0; col < size; col++){
                Room room;
                char input_rtype;
                map_stream >> input_rtype;
                if(input_rtype == 'T'){
                    room.has_trap = true;
                    room.trap_disarmed = false;
                }
                if(input_rtype == 'M'){
                    room.has_monster = true;
                    monster_count += 1;
                }
                room.room_row = row;
                room.room_col = col;
                map[row][col] = room;
            }
        }
    }
    
    std::string random_ability(){
        srand(static_cast<unsigned int>(time(0)));
        int num = rand();
        int choice = (num % 6) + 1;
        std::string ability;
        if(choice == 1){
            ability = "strength";
        }
        else if(choice == 2){
            ability = "dexterity";
        }
        else if(choice == 3){
            ability = "intellect";
        }
        else if(choice == 4){
            ability =  "wisdom";
        }
        else if(choice == 5){
            ability =  "endurance";
        }
        else{
            ability = "charisma";
        }
        cout << "rolling for " + ability << endl;
        return ability;
    }
    
    int trap(Player *player){
        int DC = 0;
        srand(static_cast<unsigned int>(time(0)));
        int randomNumber = rand();
        int die = (randomNumber % 2) + 1;
        if(die == 1){
            DC = 10;
            cout << "difficulty class is " + to_string(DC) << endl;
            if(player->player_pass_abilitycheck(random_ability(), DC)){
                cout << "you avoided the trap" << endl;
                return 0;
            }
            else{
                cout << "you failed to avoid the trap" << endl;
                return -2;
            }
        }
        else{
            DC = 15;
            cout << "difficulty class is " + to_string(DC) << endl;
            if(player->player_pass_abilitycheck(random_ability(), DC)){
                cout << "you avoided the trap" << endl;
                return 0;
            }
            else{
                cout << "you failed to avoid the trap" << endl;
                return -1;
            }
        }
    }
    
    void enter_room(Player* player, std::pair<int,int> room){
        int hit = 0;
        // discovered
        if(map[room.first][room.second].discovered){
            if(map[room.first][room.second].has_trap){
                if(map[room.first][room.second].trap_disarmed){
                    cout << "trap already disarmed" << endl;
                }
                else{
                    cout << "TRAP!" << endl;
                    hit = trap(player);
                    cout << "you were hit for " + to_string(hit) << endl;
                    player->set_hp(player->get_hp() + hit);
                    if(map[room.first][room.second].has_monster){
                        cout << "MONSTER" << endl;
                        cout << "movement ended by monster" << endl;
                    }
                }
            }
            if(map[room.first][room.second].has_monster){
                cout << "MONSTER" << endl;
            }
            else{
                cout << "nothing happens" << endl;
            }
        }
        // not discovered
        else if(!map[room.first][room.second].discovered){
            map[room.first][room.second].discovered = true;
            if(map[room.first][room.second].has_trap){
                cout << "TRAP!" << endl;
                hit = trap(player);
                cout << "you were hit for " + to_string(hit) << endl;
                player->set_hp(player->get_hp() + hit);
            }
            if(map[room.first][room.second].has_monster){
                cout << "MONSTER" << endl;
                std::string name = "monster" + to_string(room.first) + to_string(room.second);
                monsters.emplace(std::make_pair(name, Monster_factory(monster_types.at(rand() % monster_types.size()))));
                // monsters.emplace(std::make_pair(name, Monster_factory("Goblin")));
                monsters[name]->change_location(room);
                
                // new monsters hit -1 to player that discovers them
                cout << "surprise attack, new monsters hit 1 to player" << endl;
                player->set_hp(player->get_hp() - 1);
            }
            if(!map[room.first][room.second].has_monster && !map[room.first][room.second].has_trap){
                cout << "nothing happens" << endl;
            }
        }
    }
    
    Monster& find_monster(std::pair<int,int> target_loc){
        Monster *monster = nullptr;
        for(auto & m : monsters)
            if(m.second->get_location() == target_loc){
                monster = m.second;
            }
        return *monster;
    }
    
    std::pair<int,int> find_target_loc(std::string direction, int range, std::pair<int,int> player_loc){
        std::pair<int,int> target_loc;
        bool retype = true;
        while(retype){
            if(range == 0){
                std::cout << "you cannot perform this attack on a target in the same room, type in again" << std::endl;
                std::cin >> direction >> range;
            }
            else{
                if(direction == "east"){
                    if(player_loc.second + range < size - 1){
                        target_loc = {player_loc.first, player_loc.second + range};
                        return target_loc;
                    }
                }
                else if(direction == "west"){
                    if(player_loc.second - range >= 0){
                        target_loc = {player_loc.first, player_loc.second - range};
                        return target_loc;
                    }
                }
                else if(direction == "south"){
                    if(player_loc.first + range < size - 1){
                        target_loc = {player_loc.first + range, player_loc.second};
                        return target_loc;
                    }
                }
                else if(direction == "north"){
                    if(player_loc.first - range >= 0){
                        target_loc = {player_loc.first - range, player_loc.second};
                        return target_loc;
                    }
                }
                else{
                    std::cout << "invalid direction or range, type in again" << std::endl;
                    std::cin >> direction >> range;
                 }
            }
        }
        return target_loc;
    }
    
    void pickup_loot(Player* player){
        std::string choice;
        cout << "awareness roll: ";
        if(player->player_pass_abilitycheck("wisdom", 5)){
            cout << "do you pick up the spell or the item?" << endl;
            cin >> choice;
            if(choice == "item"){
                std::string newitem = the_itempack.deal_one();
                Item *item = Item_factory(newitem);
                item->print_stats();
                cout << "would you like to equip it?" << endl;
                cin >> choice;
                if(choice == "yes"){
                    player->equip_item(*item);
                }
                delete item;
            }
            if(choice == "spell"){
                std::string newspell = the_spellpack.deal_one();
                Spell *spell = Spell_factory(newspell);
                spell->print_stats();
                cout << "would you like to learn it?" << endl;
                cin >> choice;
                if(choice == "yes"){
                    player->learn_spell(newspell);
                }
                delete spell;
            }
        }
        else{
            if((rand() % 100) < 75){
                std::string newitem = the_itempack.deal_one();
                Item *item = Item_factory(newitem);
                cout << "you found an item." << endl;
                item->print_stats();
                cout << "would you like to equip it?" << endl;
                cin >> choice;
                if(choice == "yes"){
                    player->equip_item(*item);
                }
                delete item;
            }
            else{
                std::string newspell = the_spellpack.deal_one();
                Spell *spell = Spell_factory(newspell);
                cout << "you found a spell." << endl;
                spell->print_stats();
                cout << "would you like to learn it?" << endl;
                cin >> choice;
                if(choice == "yes"){
                    player->learn_spell(newspell);
                }
                delete spell;
            }
        }
    }
    
    bool perform_action(Player *player, std::string action){
        if(action == "rest"){
            player->player_rest();
            return true;
        }
        if(action == "attack"){
            cout << "attacking" << endl << "which attack type, melee or missle" << endl;
            std::string attack_type;
            cin >> attack_type;
            int dmg = 0;
            std::pair<int,int> target_loc;

            if(attack_type == "melee"){
                target_loc = player->get_location();
                if(map[target_loc.first][target_loc.second].has_monster){
                    if(!map[target_loc.first][target_loc.second].discovered){
                        std::cout << "no known monster at target location" << endl;
                        return false;
                    }
                    dmg = player->player_attack(find_monster(target_loc), attack_type);
                }
                else{
                    std::cout << "cannot perform that attack from your location" << std::endl;
                    return false;
                }
            }
            else if(attack_type == "missle"){
                std::string direction;
                int range;
                cout << "what direction and range" << endl;
                cin >> direction;
                cout << endl;
                cin >> range;
                target_loc = find_target_loc(direction, range, player->get_location());
                if(map[target_loc.first][target_loc.second].has_monster){
                    if(!map[target_loc.first][target_loc.second].discovered){
                        std::cout << "no known monster at target location" << endl;
                        return false;
                    }
                    dmg = player->player_attack(find_monster(target_loc), attack_type);
                }
                else{
                    std::cout << "cannot perform that attack from your location" << std::endl;
                    return false;
                }
            }
            else{
                cout << "invalid attack type" << endl;
                return false;
            }
            Monster& target = find_monster(target_loc);
            int target_hp = target.get_hp();
            if((target_hp - dmg) <= 0){
                cout << "monster hit for " + to_string(dmg) << endl;
                cout << "monster killed, check the body for loot!" << endl;
                std::string remove_index;
                for(auto & m : monsters)
                    if(m.second->get_location() == target_loc){
                        remove_index = m.first;
                    }
                monsters.erase(remove_index);
                map[target_loc.first][target_loc.second].has_monster = false;
                delete &(target);
                killed_count += 1;
                if(attack_type == "missle"){
                    map[target_loc.first][target_loc.second].is_looted = false;
                    cout << "monster dropped loot!" << endl;
                }
                else{
                    pickup_loot(player);
                }
            }
            else if(dmg > 0){
                cout << "monster hit for " + to_string(dmg) << endl;
                target.set_hp(target_hp - dmg);
                int mdmg = target.monster_attack(*player, attack_type);
                cout << "monster counters for " + to_string(mdmg) << endl;
                player->set_hp(player->get_hp() - mdmg);
            }
            else{
                cout << "missed" << endl;
                int mdmg = target.monster_attack(*player, attack_type);
                cout << "monster counters for " + to_string(mdmg) << endl;
                player->set_hp(player->get_hp() - mdmg);
            }
            return true;
        }
        if(action == "disarm"){
            cout << "disarming" << endl;
            std::pair<int,int> trap_loc = player->get_location();
            bool result = false;
            if(map[trap_loc.first][trap_loc.second].has_trap){
                result = player->player_disarm(trap_loc);
                if(result){
                    map[trap_loc.first][trap_loc.second].trap_disarmed = true;
                }
                return true;
            }
            else{
                cout << "your room does not have a trap to disarm" << endl;
                return false;
            }
        }
        if(action == "loot"){
            cout << "looting" << endl;
            std::pair<int,int> loc = player->get_location();
            bool result = false;
            if(map[loc.first][loc.second].has_monster){
                cout << "you can't look for loot in a room with a monster!" << endl;
                return false;
            }
            else if(map[loc.first][loc.second].is_looted){
                cout << "this room has already been looted out" << endl;
                return false;
            }
            else{
                result = player->player_loot(player->get_location());
                if(result){
                    cout << "you found loot in the room" << endl;
                    pickup_loot(player);
                    map[loc.first][loc.second].is_looted = true;
                    return true;
                }
                else{
                    cout << "you failed to find anything of interest in the room" << endl;
                    return true;
                }
            }
        }
        if(action == "spell"){
            cout << "casting" << endl;
            if(player->player_cast(players, monsters, size, round_count)){
                // check if any monsters killed by spell
                for(auto & m : monsters){
                    if(m.second->get_hp() <= 0){
                        monsters.erase(m.first);
                        map[m.second->get_location().first][m.second->get_location().second].has_monster = false;
                        killed_count += 1;
                        pickup_loot(player);
                    }
                }
                return true;
            }
            return false;
        }
        if(action == "pass"){
            return true;
        }
        // none of the above
        cout << "not a valid action" << endl;
        return false;
    }
    
    void ask_question(){
        bool done = false;
        std::string name;
        std::string answer;
        while(!done){
            cout << "which player are you inquiring about? type their name (case sensitive) or None" << endl;
            cin >> name;
            for(auto & m : players)
                if(m->get_name() == name){
                    m->print_player_stats();
                }
            if(name == "None"){
                done = true;
                return;
            }
            cout << "anyone else? yes or no." << endl;
            cin >> answer;
            if(answer == "no"){
                done = true;
                return;
            }
            if(answer != "no" && answer != "yes"){
                cout << "what?" << endl;
            }
        }
    }
    
    void edit_inventory(Player *player){
        bool done = false;
        std::string edit;
        std::string remove;
        while(!done){
            cout << "what would you like to edit? type spelldeck or gear" << endl;
            cin >> edit;
            if(edit == "spelldeck"){
                done = true;
                cout << "what spell would you like to forget?" << endl;
                cin >> remove;
                player->forget_spell(remove);
                return;
            }
            else if(edit == "gear"){
                done = true;
                cout << "what item would you like to drop?" << endl;
                cin >> remove;
                player->discard_item(remove);
                return;
            }
            else{
                done = false;
                cout << "not an editable option." << endl;
            }
        } // end of while loop
    }

    void play_game(vector<Player*> players){
        read_map();
        map[start_row][start_col].discovered = true;
        pair<int, int> start = {start_row,start_col};
        for(int i = 0; i < players.size(); i ++){
            players.at(i)->change_location(start);
        }
        cout << "you can move up to three times a turn and perform one action, performing an action" << endl;
        cout << "after moving or entering a room with a monster will end your movement for the turn." << endl;
        cout << "to skip a move or action type pass. any discovered monsters in the dungeon will move" << endl;
        cout << "after each player had a turn, they can only attack players in their room or move to a" << endl;
        cout << "room with no other monsters. " << endl;
        cout << endl;
        
        the_spellpack.shuffle();
        the_itempack.shuffle();
        
        while(killed_count < monster_count && round_count < 20){
            cout << "round: " << round_count << endl;
            for(int i = 0; i < players.size(); i ++){
                cout << players.at(i)->get_name() + "'s turn" << endl;
                cout << "player is at: " + to_string(players.at(i)->get_location().first) + "," + to_string(players.at(i)->get_location().second) << endl;
         
                int move_count = 0;
                int action_count = 0;
                
                players.at(i)->player_effects(round_count);
                if(players.at(i)->get_hp() == 0){
                    players.at(i)->player_rest();
                    action_count += 1;
                }
                else{
                    std::string first;
                    bool knocked_out = false;
                    bool typo = true;
                    while(typo){
                        cout << "what would you like to do? type act or move. to query about a character type question. to edit your inventory type edit." << endl;
                        cin >> first;
                        if(first == "move"){
                            typo = false;
                            std::string direction;
                            std::string action;
                            while(move_count < 3){
                                cout << "choose a direction: north, south, east, west, or pass to end movement. (or question/edit)" << endl;
                                cin >> direction;
                                if(direction == "question"){
                                    ask_question();
                                }
                                if(direction == "edit"){
                                    edit_inventory(players.at(i));
                                }
                                if(direction == "pass"){
                                    move_count += 3;
                                }
                                if(direction != "pass" && direction != "question" && direction != "edit"){
                                    if(players.at(i)->player_move(direction, size)){
                                        std::pair<int,int> room = players.at(i)->get_location();
                                        enter_room(players.at(i), room);
                                        if(map[room.first][room.second].has_monster){
                                            move_count += 3;
                                        }
                                        move_count += 1;
                                        if(players.at(i)->get_hp() == 0){
                                            knocked_out = true;
                                            goto theNextPlayer;;
                                        }
                                    }
                                    // move was not completed, move count does not increase
                                }
                                // movement is not done
                            } // move is done
                            while(action_count < 1){
                                cout << "choose an action: attack, disarm, loot, rest, spell, or pass to skip action. (or question/edit)" << endl;
                                cin >> action;
                                if(action == "question"){
                                    ask_question();
                                }
                                if(action == "edit"){
                                    edit_inventory(players.at(i));
                                }
                                if(action == "pass"){
                                    action_count += 1;
                                }
                                if(action != "pass" && action != "question" && action != "edit"){
                                    if(perform_action(players.at(i), action)){
                                        if(players.at(i)->get_hp() == 0){
                                            knocked_out = true;
                                            goto theNextPlayer;;
                                        }
                                        action_count +=1;
                                    }
                                    // action was not completed, action_count doesn't increase
                                }
                                // action is not over yet
                            } // action is done
                        } // movement first logic done
                        if(first == "act"){
                            typo = false;
                            std::string direction;
                            std::string action;
                            while(action_count < 1){
                                cout << "choose an action: attack, disarm, loot, rest, spell, or pass to skip action. (or question/edit)" << endl;
                                cin >> action;
                                if(action == "question"){
                                    ask_question();
                                }
                                if(action == "edit"){
                                    edit_inventory(players.at(i));
                                }
                                if(action == "pass"){
                                    action_count += 1;
                                }
                                if(action != "pass" && action != "question" && action != "edit"){
                                    if(perform_action(players.at(i), action)){
                                        if(players.at(i)->get_hp() == 0){
                                            knocked_out = true;
                                            goto theNextPlayer;;
                                        }
                                        action_count +=1;
                                    }
                                    // action was not performed, action_count still 0
                                }
                                // while loop is not done so it will ask for another action
                            }
                            // action has been done
                            while(move_count < 3){
                                cout << "choose a direction: north, south, east, west, or pass to end movement. (or question/edit)" << endl;
                                cin >> direction;
                                if(direction == "question"){
                                    ask_question();
                                }
                                if(direction == "edit"){
                                    edit_inventory(players.at(i));
                                }
                                if(direction == "pass"){
                                    move_count += 3;
                                }
                                if(direction != "pass" && direction != "question" && direction != "edit"){
                                    if(players.at(i)->player_move(direction, size)){
                                        std::pair<int,int> room = players.at(i)->get_location();
                                        enter_room(players.at(i), room);
                                        if(map[room.first][room.second].has_monster){
                                            move_count += 3;
                                        }
                                        move_count += 1;
                                        if(players.at(i)->get_hp() == 0){
                                            knocked_out = true;
                                            goto theNextPlayer;;
                                        }
                                    }
                                    // move not completed, move_count does not increase
                                }
                                // movement not done, while loop is not done
                            }
                            // movement done
                        } // action first logic done
                        if(first == "question"){
                            typo = true;
                            ask_question();
                        }
                        if(first == "edit"){
                            typo = true;
                            edit_inventory(players.at(i));
                        }
                        if(first != "act" && first != "move" && first != "question" && first != "edit"){
                            typo = true;
                            cout << "invalid choice, try again" << endl;
                        }
                    } // end of typo while loop
                    theNextPlayer:
                    if(knocked_out){
                        cout << "player knocked out, your turn is over" << endl;
                    }
                } // end of player turn
            } // end of player turns
            
            if(monsters.empty()){
                cout << "there are no monsters in the dungeon, but they are definitely lurking" << endl;
                // break;
            }
            else {
                cout << endl;
                cout << "discovered monsters will now move and attack" << endl;
                // TODO: allow monsters to enter the same room as another?
                for(auto & m : monsters){
                    cout << "monster at " + m.first + "'s turn" << endl;
                    
                    // check effects and if any monsters killed by effects
                    m.second->monster_effects(round_count);
                    if(m.second->get_hp() <= 0){
                        monsters.erase(m.first);
                        map[m.second->get_location().first][m.second->get_location().second].has_monster = false;
                        killed_count += 1;
                        cout << "this room is able to be looted again." << endl;
                        map[m.second->get_location().first][m.second->get_location().second].is_looted = false;
                    }
                    
                    std::pair<int,int> mloc = m.second->get_location();
                    int action_count = 0;
                    while(action_count < 1){
                        // attack one player in room if there is any
                        for(int i = 0; i < players.size(); i ++){
                            if(players.at(i)->get_location() == mloc){
                                int dmg = m.second->monster_attack(*players.at(i), "melee");
                                cout << "monster hits " << players.at(i)->get_name() << " for " + to_string(dmg) << endl;
                                players.at(i)->set_hp(players.at(i)->get_hp() - dmg);
                                action_count += 1;
                                break;
                            }
                        }
                        // if no player in room, move to closest player
                        if(action_count == 0){
                            double lowest_distance = std::numeric_limits<int>::max();
                            double distance;
                            std::pair<int,int> ploc;
                            std::pair<int,int> closest_loc = {-1,-1};
                            for(int i = 0; i < players.size(); i ++){
                                ploc = players.at(i)->get_location();
                                distance = sqrt(pow(ploc.first - mloc.first, 2) + pow(ploc.second - mloc.second, 2) * 1.0);
                                if(distance < lowest_distance && !map[ploc.first][ploc.second].has_monster){
                                    lowest_distance = distance;
                                    closest_loc = ploc;
                                }
                            }
                            // no rooms with players are monster free for them to move too, action skipped
                            if(closest_loc.first == -1){
                                action_count += 1;
                            }
                            else{
                                m.second->change_location(closest_loc);
                                map[mloc.first][mloc.second].has_monster = false;
                                map[closest_loc.first][closest_loc.second].has_monster = true;
                                cout << "monster moved to: " + to_string(closest_loc.first) + "," + to_string(closest_loc.second) << endl;
                                action_count += 1;
                            }
                        }
                    } // end of monster turn
                } // end of monster turns
            } // end of else no monsters
            round_count += 1;
        } // end of game, monsters all dead
        std::cout << "YOU WIN! ALL MONSTERS DEAD" << std::endl;
    }

}; // end of class


int main(int argc, char** argv){
    cout << "In this adventure, you are the heroes. Play with friends or solo.\n"
    << "Your choices, skills, and a bit of luck, will influence the outcome of the game.\n"
    << "An evil sorcerer has filled the castle with monsters and traps.\n"
    << "Will you succeed in clearing the castle dungeon of monsters, or perish trying?\n";
    cout << endl;
    
    ifstream input;
    input.open(argv[1]);
    if(!input){
        cout << "Error opening " << argv[1] << endl;
        return 1;
    }
    
    ifstream input2;
    input2.open(argv[18]);
    if(!input2){
        cout << "Error opening " << argv[18] << endl;
        return 1;
    }
    
    ifstream input3;
    input3.open(argv[19]);
    if(!input3){
        cout << "Error opening " << argv[19] << endl;
        return 1;
    }

    vector<Player*> players;
    Player *player0 = Player_factory((std::string) argv[2], (std::string) argv[3], (std::string) argv[4], (std::string) argv[5]);
    Player *player1 = Player_factory((std::string) argv[6], (std::string) argv[7], (std::string) argv[8], (std::string) argv[9]);
    Player *player2 = Player_factory((std::string) argv[10], (std::string) argv[11], (std::string) argv[12], (std::string) argv[13]);
    Player *player3 = Player_factory((std::string) argv[14], (std::string) argv[15], (std::string) argv[16], (std::string) argv[17]);
    players.push_back(player0);
    players.push_back(player1);
    players.push_back(player2);
    players.push_back(player3);
    
    Crawler crawl(players, input, Pack(input2), Pack(input3));
    crawl.play_game(players);
    
    delete player0;
    delete player1;
    delete player2;
    delete player3;
    return 0;
}
