#pragma once
#include <string>

enum class ElementType { None, Electro, Cryo };

class Element {
private:
    ElementType type;
public:
    Element(ElementType t = ElementType::None);
    ElementType getType() const;
    std::string getName() const;

    bool operator==(const Element& other) const;   // operator overloading

    // Stellar-Conduct: Electro + Cryo hit the same enemy within a short time
    static bool isStellarConduct(const Element& a, const Element& b);
};
