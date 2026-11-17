//element = type of an attack (none, electro, cryo) + the reaction rule
#include "Element.hpp"
using namespace std;

Element::Element(ElementType t) : type(t){}

ElementType Element::getType() const{
    return type;
}

string Element::getName() const{
    if (type == ElementType::Electro) return "Electro";
    if (type == ElementType::Cryo)    return "Cryo";
    return "None";
}

bool Element::operator==(const Element& other) const{
    return type == other.type;
}

bool Element::isStellarConduct(const Element& a, const Element& b){
    bool electroThenCryo = (a.type == ElementType::Electro && b.type == ElementType::Cryo);
    bool cryoThenElectro = (a.type == ElementType::Cryo && b.type == ElementType::Electro);
    return electroThenCryo || cryoThenElectro;
}