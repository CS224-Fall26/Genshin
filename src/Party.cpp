//party makes team of four heros
#include "Party.hpp"
#include "Character.hpp"
#include "CharacterFactory.hpp"
using namespace std;

Party::Party() : activeIndex(0){}

bool Party::addMember(Character* character){
    if (character == nullptr) return false;
    if (getSize() >= MAX_MEMBERS) return false;
    members.push_back(character); //this addds to the end of the list
    return true;
}

bool Party::addMember(const string& name){
    Character* c = CharacterFactory::create(name, sf::Vector2f{640.f, 360.f});
    if (!addMember(c)){      // reuse the function above
        delete c;            //couldn't add it, so delete it, so no mem leak
        return false;
    }
    return true;
}
// keys 1-4
void Party::switchTo(int index){
    if (index < 0 || index >= getSize()) return;    //does that characyer even exists
    if (index == activeIndex) return;               //is it already in the game?
    if (!members[index]->isAlive()) return;         //is it dead?

    activeIndex = index; //if all not true then make the character
}

//called when the active character dies
void Party::switchToNextAlive(){
    for (int step = 1; step < getSize(); step++){
        int i = (activeIndex + step) % getSize();   //wraps around: 3 -> 0
        if (members[i]->isAlive()){
            switchTo(i);
            return;
        }
    }
}

Character* Party::getActive() const{
    if (members.empty()) return nullptr;
    return members[activeIndex];
}

Character* Party::getMember(int index) const{
    if (index < 0 || index >= getSize()) return nullptr;
    return members[index];
}

int Party::getSize() const{
    return (int)members.size();
}

//lose condition: true only if NO hero is alive
bool Party::allDefeated() const{
    for (Character* c : members){
        if (c->isAlive()) return false;   //if found someone alive
    }
    return true;
}