// WASD for movements
// E for skill
// Q for charged attack
// F for elemental attack
// R for restarting
// esc for quitting
// space for normal attack
// reaction: stellar-conduct only happens when the 2 elements are applied within 4 secs of eachother
// 1 = Mitya, 2 = Odette, 3 = Yaemiko, 4 = Valeriy

#include <SFML/Graphics.hpp>
#include <cmath>
#include <deque>
#include <iostream>
#include <memory>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "Boss.hpp"
#include "Character.hpp"
#include "CharacterFactory.hpp"
#include "Entity.hpp"
#include "Enemy.hpp"
#include "Mitya.hpp"
#include "Odette.hpp"
#include "Party.hpp"
#include "YaeMiko.hpp"
#include "Valeriy.hpp"

namespace {
constexpr unsigned WIN_W = 1280;
constexpr unsigned WIN_H = 720;
constexpr float ATTACK_RANGE = 200.f;     // how close the active character must be to hit the boss
constexpr float ACTION_COOLDOWN = 0.35f;  
constexpr bool DRAW_SPRITES = true;

// message log
std::deque<std::string> g_log;

void say(const std::string& message){
    std::cout << message << std::endl;
    g_log.push_back(message);
    while (g_log.size() > 9) g_log.pop_front();
}

float distanceBetween(sf::Vector2f a, sf::Vector2f b){
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    return std::sqrt(dx * dx + dy * dy);
}

// scene
struct Scene {
    Party party;
    Mitya* mitya;
    Odette* odette;
    YaeMiko* yaemiko;
    Valeriy* valeriy;
    Boss* boss;
    std::vector<Enemy*> enemies;
    int bossMaxHp;
    bool bossHadPrism;
    float actionCd;

    Scene() : mitya(nullptr), odette(nullptr), yaemiko(nullptr), valeriy(nullptr), boss(nullptr), bossMaxHp(0), bossHadPrism(false), actionCd(0.f){
        Character* m = CharacterFactory::create("mitya", sf::Vector2f{300.f, 300.f});
        Character* o = CharacterFactory::create("odette", sf::Vector2f{300.f, 420.f});
        Character* y = CharacterFactory::create("yaemiko", sf::Vector2f{300.f, 540.f});
        Character* v = CharacterFactory::create("valeriy", sf::Vector2f{200.f, 420.f});

        if (!m || !o || !y || !v){
            delete m;
            delete o;
            delete y;
            delete v;
            throw std::runtime_error("CharacterFactory could not build mitya/odette/yaemiko/valeriy");
        }
        mitya = dynamic_cast<Mitya*>(m);
        odette = dynamic_cast<Odette*>(o);
        yaemiko = dynamic_cast<YaeMiko*>(y);
        valeriy = dynamic_cast<Valeriy*>(v);


        party.addMember(m);
        party.addMember(o);
        party.addMember(y);
        party.addMember(v);

        boss = new Boss(sf::Vector2f{950.f, 360.f});
        bossMaxHp = boss->getHp();
        boss->setTarget(party.getActive());
        enemies.push_back(boss);
    }

    ~Scene(){
        for (int i = 0; i < party.getSize(); i++) 
        delete party.getMember(i);
        delete boss;
    }

    Scene(const Scene&) = delete;
    Scene& operator=(const Scene&) = delete;
};

// actions
void retarget(Scene& s){
    s.boss->setTarget(s.party.getActive());
}

void switchTo(Scene& s, int index){
    Character* before = s.party.getActive();
    s.party.switchTo(index);
    Character* after = s.party.getActive();
    if (after != before){
        retarget(s);
        say("Switched to " + after->getName());
    }
    else if (s.party.getMember(index) && !s.party.getMember(index)->isAlive()){
        say(s.party.getMember(index)->getName() + " is defeated, can't switch");
    }

    if (after != before){
    if (before){
        after->addShield(before->getShield(), 40);   
        before->clearShield();                      
    }
    retarget(s);
    say("Switched to " + after->getName());
}
}

bool inRange(Scene& s, Character* c){
    if (distanceBetween(c->getPosition(), s.boss->getPosition()) > ATTACK_RANGE){
        say("Out of range - move closer with WASD");
        return false;
    }
    return true;
}

void normalAttack(Scene& s, bool elemental){
    Character* c = s.party.getActive();
    if (!c || !c->isAlive() || !s.boss->isAlive()) return;
    if (!inRange(s, c)) return;

    int before = s.boss->getHp();
    if (elemental){
        c->attack(*s.boss, c->getElement());
    } 
    else{
        c->attack(*s.boss);
    }           
    int dealt = before - s.boss->getHp();

    say(c->getName() + (elemental ? " elemental attack (" + c->getElement().getName() + ")" : " normal attack")
        + " -> " + std::to_string(dealt) + " dmg");
}

void chargedAttack(Scene& s){
    Character* c = s.party.getActive();
    if (!c || !c->isAlive() || !s.boss->isAlive()) return;
    if (!inRange(s, c)) return;

    int beaconsBefore = (c == s.mitya) ? s.mitya->getBeacons() : 0;
    int before = s.boss->getHp();
    c->chargedAttack(*s.boss);
    int dealt = before - s.boss->getHp();

    std::string line = c->getName() + " charged attack -> " + std::to_string(dealt) + " dmg";
    if (c == s.mitya) line += " (spent " + std::to_string(beaconsBefore) + " beacons)";
    say(line);
}

void useSkill(Scene& s){
    Character* c = s.party.getActive();
    if (!c || !c->isAlive()) return;

    if (!c->skillReady()){
        say(c->getName() + "'s skill is on cooldown");
        return;
    }
    c->useSkill(s.enemies);
    say(c->getName() + " used skill");
    if (c == s.mitya) say("  Mitya beacons: " + std::to_string(s.mitya->getBeacons()) + "/" + std::to_string(Mitya::MAX_BEACONS));
}

// mitya gains beacons after stellar-conduct
void checkReaction(Scene& s){
    bool prismNow = s.boss->hasPrism();
    if (prismNow && !s.bossHadPrism){
        say("STELLAR-CONDUCT! Boss has a prism (x2 damage for 4s)");
        if (s.mitya->isAlive()){
            s.mitya->gainBeacon();
            say("  Mitya gained a beacon: " + std::to_string(s.mitya->getBeacons()) + "/" + std::to_string(Mitya::MAX_BEACONS));
        }
    }
    s.bossHadPrism = prismNow;
}

// drawing helpers
void drawText(sf::RenderWindow& w, const sf::Font* font, const std::string& str, float x, float y,
              unsigned size, sf::Color color = sf::Color::White){
    if (!font) return;
    sf::Text text(*font, str, size);
    text.setPosition(sf::Vector2f{x, y});
    text.setFillColor(color);
    w.draw(text);
}

void drawBar(sf::RenderWindow& w, float x, float y, float width, float height, float fraction, sf::Color fill){
    if (fraction < 0.f) fraction = 0.f;
    if (fraction > 1.f) fraction = 1.f;

    sf::RectangleShape back(sf::Vector2f{width, height});
    back.setPosition(sf::Vector2f{x, y});
    back.setFillColor(sf::Color(45, 45, 45));
    w.draw(back);

    sf::RectangleShape front(sf::Vector2f{width * fraction, height});
    front.setPosition(sf::Vector2f{x, y});
    front.setFillColor(fill);
    w.draw(front);
}

sf::Color elementColor(const Element& e){
    if (e.getType() == ElementType::Electro) return sf::Color(175, 105, 255);
    if (e.getType() == ElementType::Cryo)    return sf::Color(130, 225, 255);
    return sf::Color(200, 200, 200);
}

void drawCharacter(sf::RenderWindow& w, Character* c, bool active){
    if (!c->isAlive()) return;

    if (DRAW_SPRITES){
        c->draw(w);
    } 

    else{sf::CircleShape body(16.f);
    body.setOrigin(sf::Vector2f{16.f, 16.f});
    body.setPosition(c->getPosition());
    body.setFillColor(elementColor(c->getElement()));
    if (active){
        body.setOutlineColor(sf::Color::White);
        body.setOutlineThickness(3.f);
    }
    w.draw(body);}
    
    

    if (active){
        sf::CircleShape marker(ATTACK_RANGE);
        marker.setOrigin(sf::Vector2f{ATTACK_RANGE, ATTACK_RANGE});
        marker.setPosition(c->getPosition());
        marker.setFillColor(sf::Color::Transparent);
        marker.setOutlineColor(sf::Color::White);
        marker.setOutlineThickness(3.f);
        w.draw(marker);
    }
}

}  // namespace end

// main
int main(){
    sf::RenderWindow window(sf::VideoMode(sf::Vector2u{WIN_W, WIN_H}), "Genshin-Compact - test arena");
    window.setFramerateLimit(60);
    window.setKeyRepeatEnabled(false);

    sf::Font font;
    bool hasFont = false;
    const char* fontPaths[] = {
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf",
    };
    for (const char* path : fontPaths){
        if (font.openFromFile(path)){
            hasFont = true;
            break;
        }
    }
    if (!hasFont) std::cout << "(no system font found - HUD text disabled, see console for the log)" << std::endl;
    const sf::Font* fontPtr = hasFont ? &font : nullptr;

    std::unique_ptr<Scene> scene = std::make_unique<Scene>();

    enum class State { Playing, Won, Lost };
    State state = State::Playing;

    say("Fight started: Walk up to the boss (WASD).");

    sf::Clock clock;
    
    while (window.isOpen()){
        float dt = clock.restart().asSeconds();
        if (dt > 0.1f){
            dt = 0.1f;
        }    

        // input
        while (const std::optional<sf::Event> event = window.pollEvent()){
            if (event->is<sf::Event::Closed>()){
                window.close();
            }
            else if (const auto* key = event->getIf<sf::Event::KeyPressed>()){
                if (key->code == sf::Keyboard::Key::Escape){
                    window.close();
                }
                else if (key->code == sf::Keyboard::Key::R){
                    scene.reset();
                    g_log.clear();
                    scene = std::make_unique<Scene>();
                    state = State::Playing;
                    say("Fight restarted");
                }
                else if (state == State::Playing){
                    Scene& s = *scene;
                    if (key->code == sf::Keyboard::Key::Num1) switchTo(s, 0);
                    else if (key->code == sf::Keyboard::Key::Num2) switchTo(s, 1);
                    else if (key->code == sf::Keyboard::Key::Num3) switchTo(s, 2);
                    else if (key->code == sf::Keyboard::Key::Num4) switchTo(s, 3);

                    else if (key->code == sf::Keyboard::Key::E) useSkill(s);
                    else if (s.actionCd <= 0.f){
                        if (key->code == sf::Keyboard::Key::Space){
                            normalAttack(s, false);
                            s.actionCd = ACTION_COOLDOWN;
                        }
                        else if (key->code == sf::Keyboard::Key::F){
                            normalAttack(s, true);
                            s.actionCd = ACTION_COOLDOWN;
                        }
                        else if (key->code == sf::Keyboard::Key::Q){
                            chargedAttack(s);
                            s.actionCd = ACTION_COOLDOWN;
                        }
                    }
                }
            }
        }

        // update
        if (state == State::Playing){
            Scene& s = *scene;
            if (s.actionCd > 0.f) s.actionCd -= dt;

            // only active char moves
            Character* active = s.party.getActive();
            if (active && active->isAlive()){
                active->update(dt);
            } 

            for (int i = 0; i < s.party.getSize(); i++){
                Character* c = s.party.getMember(i);
                if (c->isAlive()){
                    c->tickSkill(dt, s.enemies);
                } 
            }
            if (active){
                for (int i = 0; i < s.party.getSize(); i++){
                    Character* c = s.party.getMember(i);
                    if (c->isAlive()){
                        c->tickSupport(dt, *active);
                    }


                }
            }

            s.boss->update(dt);
            checkReaction(s);

            if (active && !active->isAlive()){
                say(active->getName() + " was defeated!");
                s.party.switchToNextAlive();
                retarget(s);
                if (!s.party.allDefeated()) say("Switched to " + s.party.getActive()->getName());
            }

            if (s.party.allDefeated()){
                state = State::Lost;
                say("DEFEAT - the party was defeated. Press R to retry.");
            }
            else if (!s.boss->isAlive()){
                state = State::Won;
                say("VICTORY - the boss is down. Press R to fight again.");
            }
        }

        // draw
        Scene& s = *scene;
        window.clear(sf::Color(24, 26, 34));

        s.boss->draw(window);
        for (int i = 0; i < s.party.getSize(); i++){
            Character* c = s.party.getMember(i);
            drawCharacter(window, c, c == s.party.getActive());
        }

        // party 
        float y = 12.f;
        for (int i = 0; i < s.party.getSize(); i++){
            Character* c = s.party.getMember(i);
            bool active = (c == s.party.getActive());

            std::ostringstream line;
            line << "[" << (i + 1) << "] " << *c;                 
            if (!c->isAlive()) line << "  DEFEATED";
            else line << (c->skillReady() ? "  skill READY" : "  skill cooling");
            drawText(window, fontPtr, line.str(), 12.f, y, 16, active ? sf::Color::White : sf::Color(150, 150, 150));

            drawBar(window, 12.f, y + 22.f, 220.f, 10.f, c->getHp() / 100.f, sf::Color(90, 210, 110));
            y += 44.f;
        }

        // mitya's beacons
        {
            std::string pips = "Mitya beacons: ";
            for (int i = 0; i < Mitya::MAX_BEACONS; i++) pips += (i < s.mitya->getBeacons()) ? "[*]" : "[ ]";
            drawText(window, fontPtr, pips, 12.f, y + 4.f, 16, elementColor(Element(ElementType::Electro)));
        }
        // boss hp bar 
        {
            std::string title = "Boss  " + std::to_string(s.boss->getHp()) + "/" + std::to_string(s.bossMaxHp);
            if (s.boss->hasPrism()) title += "   PRISM (x2 damage)";
            sf::Color barColor = s.boss->hasPrism() ? sf::Color(200, 120, 255) : sf::Color(220, 70, 70);
            drawText(window, fontPtr, title, 440.f, 10.f, 18);
            drawBar(window, 440.f, 36.f, 400.f, 14.f, (float)s.boss->getHp() / (float)s.bossMaxHp, barColor);
        }

        // static counters + log 
        drawText(window, fontPtr, "Entities: " + std::to_string(Entity::getEntityCount()) + "   Enemies: " + std::to_string(Enemy::getEnemyCount()), WIN_W - 260.f, 12.f, 14, sf::Color(170, 170, 170));
        float logY = 40.f;
        for (const std::string& message : g_log){
            drawText(window, fontPtr, message, WIN_W - 520.f, logY, 14, sf::Color(210, 210, 210));
            logY += 20.f;
        }

        drawText(window, fontPtr, "WASD move | 1/2 switch | SPACE attack | F elemental | Q charged | E skill | R restart | ESC quit",12.f, WIN_H - 28.f, 15, sf::Color(150, 150, 150));
        if (state != State::Playing){
            drawText(window, fontPtr, state == State::Won ? "VICTORY  -  press R" : "DEFEAT  -  press R",
                     WIN_W / 2.f - 130.f, WIN_H / 2.f - 20.f, 36,
                     state == State::Won ? sf::Color(120, 255, 140) : sf::Color(255, 110, 110));
        }
        window.display();
    }
    return 0;
}