#pragma once
#include <string>
#include <vector>

class Character;

// Aggregation: holds pointers to the 4 characters but does not own them.
// Game (or a roster) owns and deletes the characters.
class Party {
private:
    std::vector<Character*> members;
    int activeIndex;
public:
    static const int MAX_MEMBERS = 4;

    Party();

    // function overloading
    bool addMember(Character* character);
    bool addMember(const std::string& name);   // builds it with CharacterFactory

    void switchTo(int index);                  // keys 1-4; ignores defeated or invalid slots
    void switchToNextAlive();                  // used when the active character is defeated

    Character* getActive() const;
    Character* getMember(int index) const;
    int getSize() const;
    bool allDefeated() const;                  // lose condition
};
