#include "CharacterFactory.hpp"
#include "Mitya.hpp"
#include "Odette.hpp"
#include "Valeriy.hpp"
#include "YaeMiko.hpp"
#include <cctype> //using this lib for tolower
using namespace std;

Character* CharacterFactory::create(const string& name, sf::Vector2f position){
    string lower = name;
    for (int i = 0; i < lower.size(); i++){
        lower[i] = tolower(lower[i]);
    }

    //build the matching hero with new
    if (lower == "mitya") return new Mitya(position);
    if (lower == "odette") return new Odette(position);
    if (lower == "valeriy") return new Valeriy(position);
    if (lower == "yaemiko" || lower == "yae miko") return new YaeMiko(position);

    //unknown name, so return nothing
    return nullptr;
}