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
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <vector>
#include "Boss.hpp"
#include "Character.hpp"
#include "CharacterFactory.hpp"
#include "Entity.hpp"
#include "Enemy.hpp"
#include "Mitya.hpp"
#include "Party.hpp"
#include "Wave.hpp"

const unsigned WIN_W = 1280;
const unsigned WIN_H = 720;
const float ATTACK_RANGE = 200.f;     // how close the active character must be to hit the boss
const float ACTION_COOLDOWN = 0.35f;
const bool DRAW_SPRITES = true;
const float WAVE_BREAK = 3.f;          // seconds between waves

// message log
std::vector<std::string> g_log;

void say(const std::string& message){
    std::cout << message << std::endl;
    g_log.push_back(message);
    if (g_log.size() > 9){
        g_log.erase(g_log.begin());
    }
}

float distanceBetween(sf::Vector2f a, sf::Vector2f b){
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    return std::sqrt(dx * dx + dy * dy);
}

class Scene{
private:
    Character* characters[Party::MAX_MEMBERS];
    void deleteFighters(){
        delete wave;      // the wave deletes its own enemies
        for (Character* character : characters){
            delete character;
        }
    }
public:
    Party party;
    Mitya* mitya;
    Wave* wave;                     // the wave being fought right now
    std::vector<bool> hadPrism;     // for each enemy: did it have a prism last frame?
    int bossMaxHp;
    float breakTimer;               // > 0 means we are waiting for the next wave
    float actionCool;
    Scene() : characters{}, mitya(nullptr), wave(nullptr), bossMaxHp(0), breakTimer(0.f), actionCool(0.f){
        try{
            characters[0] = CharacterFactory::create("mitya", sf::Vector2f{300.f, 300.f});
            characters[1] = CharacterFactory::create("odette", sf::Vector2f{300.f, 420.f});
            characters[2] = CharacterFactory::create("yaemiko", sf::Vector2f{300.f, 540.f});
            characters[3] = CharacterFactory::create("valeriy", sf::Vector2f{200.f, 420.f});

            for (Character* character : characters){
                if (!party.addMember(character)){
                    throw std::string("Could not add all four characters to the party");
                }
            }

            // The factory returns Character* and We need Mitya* to read his beacons.
            mitya = dynamic_cast<Mitya*>(characters[0]);
            if (!mitya){
                throw std::string("CharacterFactory did not build Mitya for the first party slot");
            }
        }
        catch (...){
            deleteFighters();
            throw;
        }
    }
    ~Scene(){
        deleteFighters();
    }
};

// waves
void startWave(Scene& s, int number){
    delete s.wave;                          // old wave (and its enemies) is deleted here
    s.wave = new Wave(number);
    s.wave->setTarget(s.party.getActive());
    s.hadPrism.assign(s.wave->getEnemies().size(), false);
    s.breakTimer = 0.f;

    if (s.wave->isBossWave()){
        s.bossMaxHp = s.wave->getBoss()->getHp();
        say("WAVE " + std::to_string(number) + " - THE BOSS IS HERE!");
    }
    else{
        say("WAVE " + std::to_string(number) + " - " + std::to_string(s.wave->aliveCount()) + " enemies incoming");
    }
}

void retarget(Scene& s){
    s.wave->setTarget(s.party.getActive());
}

void switchTo(Scene& s, int index){
    Character* before = s.party.getActive();
    s.party.switchTo(index);
    Character* after = s.party.getActive();
    if (after != before){
        if (before){
            after->addShield(before->getShield(), 40);
            before->clearShield();
        }
        retarget(s);
        say("Switched to " + after->getName());
    }
    else if (s.party.getMember(index) && !s.party.getMember(index)->isAlive()){
        say(s.party.getMember(index)->getName() + " is defeated, can't switch");
    }
}

// closest living enemy within ATTACK_RANGE, or nullptr if nobody is close enough
Enemy* nearestEnemy(Scene& s, Character* c){
    Enemy* best = nullptr;
    float bestDistance = ATTACK_RANGE;
    std::vector<Enemy*>& enemies = s.wave->getEnemies();
    for (size_t i = 0; i < enemies.size(); i++){
        if (!enemies[i]->isAlive()) continue;
        float d = distanceBetween(c->getPosition(), enemies[i]->getPosition());
        if (d <= bestDistance){
            bestDistance = d;
            best = enemies[i];
        }
    }
    if (best == nullptr){
        say("Out of range - move closer with WASD");
    }
    return best;
}

void normalAttack(Scene& s, bool elemental){
    Character* c = s.party.getActive();
    if (!c || !c->isAlive()) return;
    Enemy* target = nearestEnemy(s, c);
    if (target == nullptr) return;

    int before = target->getHp();
    if (elemental){
        c->attack(*target, c->getElement());
    } 
    else{
        c->attack(*target);
    }           
    int dealt = before - target->getHp();

    say(c->getName() + (elemental ? " elemental attack (" + c->getElement().getName() + ")" : " normal attack")
        + " -> " + std::to_string(dealt) + " dmg");
}

void chargedAttack(Scene& s){
    Character* c = s.party.getActive();
    if (!c || !c->isAlive()) return;
    Enemy* target = nearestEnemy(s, c);
    if (target == nullptr) return;

    int beaconsBefore = (c == s.mitya) ? s.mitya->getBeacons() : 0;
    int before = target->getHp();
    c->chargedAttack(*target);
    int dealt = before - target->getHp();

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
    c->useSkill(s.wave->getEnemies());
    say(c->getName() + " used skill");
    if (c == s.mitya) say("  Mitya beacons: " + std::to_string(s.mitya->getBeacons()) + "/" + std::to_string(Mitya::MAX_BEACONS));
}

// mitya gains beacons after stellar-conduct
// checks every enemy: if one JUST got a prism this frame, that was a stellar-conduct
void checkReaction(Scene& s){
    std::vector<Enemy*>& enemies = s.wave->getEnemies();
    for (size_t i = 0; i < enemies.size(); i++){
        bool prismNow = enemies[i]->hasPrism();
        if (prismNow && !s.hadPrism[i]){
            say("STELLAR-CONDUCT! Enemy has a prism (x2 damage for 4s)");
            if (s.mitya->isAlive()){
                s.mitya->gainBeacon();
                say("  Mitya gained a beacon: " + std::to_string(s.mitya->getBeacons()) + "/" + std::to_string(Mitya::MAX_BEACONS));
            }
        }
        s.hadPrism[i] = prismNow;
    }
}

// drawing helpers
void drawText(sf::RenderWindow& w, const sf::Font* font, const std::string& str, float x, float y,
                     unsigned size, sf::Color color = sf::Color::White){
    if (!font){ //if nullptr, eg font not loaded
        return;
    }
    sf::Text text(*font, str, size);
    text.setPosition(sf::Vector2f{x, y});
    text.setFillColor(color);
    w.draw(text);
}

void drawBar(sf::RenderWindow& w, float x, float y, float width, float height, float fraction, sf::Color fill){
    // Keep the filled part between empty (0) and full (1).
    if (fraction < 0.f){
        fraction = 0.f;
    }
    if (fraction > 1.f){
        fraction = 1.f;
    }

    // Draw a full gray background, then draw a colored rectangle over the filled part.
    sf::RectangleShape back(sf::Vector2f{width, height});
    back.setPosition(sf::Vector2f{x, y});
    back.setFillColor(sf::Color(45, 45, 45));
    w.draw(back);

    sf::RectangleShape front(sf::Vector2f{width * fraction, height});
    front.setPosition(sf::Vector2f{x, y});
    front.setFillColor(fill);
    w.draw(front);
}

// sf::Color takes red, green, and blue values in that order.
sf::Color elementColor(const Element& e){
    if (e.getType() == ElementType::Electro){
        return sf::Color(175, 105, 255);
    }
    if (e.getType() == ElementType::Cryo){
        return sf::Color(130, 225, 255);
    }
    return sf::Color(200, 200, 200);
}

void drawCharacter(sf::RenderWindow& w, Character* c, bool active){
    if (!c->isAlive()){
        return;
    }

    if (DRAW_SPRITES){
        c->draw(w);
    }
    else{
        sf::CircleShape body(16.f);
        body.setOrigin(sf::Vector2f{16.f, 16.f});
        body.setPosition(c->getPosition());
        body.setFillColor(elementColor(c->getElement()));
        if (active){
            body.setOutlineColor(sf::Color::White);
            body.setOutlineThickness(3.f);
        }
        w.draw(body);
    }

    if (active){
        // Place the center of the ring at the character's position. Its radius matches attack range.
        sf::CircleShape marker(ATTACK_RANGE);
        marker.setOrigin(sf::Vector2f{ATTACK_RANGE, ATTACK_RANGE});
        marker.setPosition(c->getPosition());
        marker.setFillColor(sf::Color::Transparent);
        marker.setOutlineColor(sf::Color::White);
        marker.setOutlineThickness(3.f);
        w.draw(marker);
    }
}

// Create a fresh fight and report setup errors to the console.
Scene* createScene(){
    try{
        return new Scene();
    }
    catch (const std::string& message){
        std::cerr << message << std::endl;
        return nullptr;
    }
}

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

    sf::Texture bgTexture;
    std::optional<sf::Sprite> bgSprite;
    if (bgTexture.loadFromFile("assets/background.png")){
        bgSprite.emplace(bgTexture);
        sf::Vector2u bgSize = bgTexture.getSize();
        if (bgSize.x > 0 && bgSize.y > 0){
            bgSprite->setScale(sf::Vector2f{
                static_cast<float>(WIN_W) / static_cast<float>(bgSize.x),
                static_cast<float>(WIN_H) / static_cast<float>(bgSize.y)
            });
        }
    }
    else{
        std::cout << "Could not load assets/background.png" << std::endl;
    }

    Scene* scene = createScene();
    if (!scene) return 1;

    enum class State { Playing, Won, Lost };
    State state = State::Playing;

    say("Fight started: Walk up to the boss (WASD).");
    startWave(*scene, 1);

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
                    delete scene;
                    g_log.clear();
                    scene = createScene();
                    if (!scene) return 1;
                    state = State::Playing;
                    say("Fight restarted");
                    startWave(*scene, 1);
                }
                else if (state == State::Playing){
                    Scene& s = *scene;
                    if (key->code == sf::Keyboard::Key::Num1) switchTo(s, 0);
                    else if (key->code == sf::Keyboard::Key::Num2) switchTo(s, 1);
                    else if (key->code == sf::Keyboard::Key::Num3) switchTo(s, 2);
                    else if (key->code == sf::Keyboard::Key::Num4) switchTo(s, 3);

                    else if (key->code == sf::Keyboard::Key::E) useSkill(s);
                    else if (s.actionCool <= 0.f){
                        if (key->code == sf::Keyboard::Key::Space){
                            normalAttack(s, false);
                            s.actionCool = ACTION_COOLDOWN;
                        }
                        else if (key->code == sf::Keyboard::Key::F){
                            normalAttack(s, true);
                            s.actionCool = ACTION_COOLDOWN;
                        }
                        else if (key->code == sf::Keyboard::Key::Q){
                            chargedAttack(s);
                            s.actionCool = ACTION_COOLDOWN;
                        }
                    }
                }
            }
        }

        if (!window.isOpen()) break;

        // update
        if (state == State::Playing){
            Scene& s = *scene;
            if (s.actionCool > 0.f) s.actionCool -= dt;

            // only active char moves
            Character* active = s.party.getActive();
            if (active && active->isAlive()){
                active->update(dt);
            } 

            for (int i = 0; i < s.party.getSize(); i++){
                Character* c = s.party.getMember(i);
                if (c->isAlive()){
                    c->tickSkill(dt, s.wave->getEnemies());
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

            s.wave->update(dt);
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
            else if (s.wave->isCleared()){
                if (s.wave->getNumber() == Wave::TOTAL_WAVES){
                    state = State::Won;
                    say("VICTORY - the boss is down. Press R to fight again.");
                }
                else if (s.breakTimer <= 0.f){
                    // wave just finished: start the countdown to the next one
                    s.breakTimer = WAVE_BREAK;
                    say("Wave " + std::to_string(s.wave->getNumber()) + " cleared! Next wave in 3 seconds...");
                }
                else{
                    s.breakTimer -= dt;
                    if (s.breakTimer <= 0.f){
                        startWave(s, s.wave->getNumber() + 1);
                    }
                }
            }
        }

        // draw
        Scene& s = *scene;
        window.clear(sf::Color(24, 26, 34));
        if (bgSprite){
            window.draw(*bgSprite);
        }

        s.wave->draw(window);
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
        // wave info + boss hp bar (boss wave only)
        {
            std::string title = "Wave " + std::to_string(s.wave->getNumber()) + "/" + std::to_string(Wave::TOTAL_WAVES)
                              + "   Enemies left: " + std::to_string(s.wave->aliveCount());
            if (s.breakTimer > 0.f){
                title = "Wave " + std::to_string(s.wave->getNumber() + 1) + " in " + std::to_string((int)s.breakTimer + 1) + "...";
            }
            drawText(window, fontPtr, title, 440.f, 10.f, 18);

            Boss* boss = s.wave->getBoss();
            if (boss != nullptr && boss->isAlive()){
                std::string bossTitle = "Boss  " + std::to_string(boss->getHp()) + "/" + std::to_string(s.bossMaxHp);
                if (boss->hasPrism()) bossTitle += "   PRISM (x2 damage)";
                sf::Color barColor = boss->hasPrism() ? sf::Color(200, 120, 255) : sf::Color(220, 70, 70);
                drawText(window, fontPtr, bossTitle, 440.f, 36.f, 16);
                drawBar(window, 440.f, 60.f, 400.f, 14.f, (float)boss->getHp() / (float)s.bossMaxHp, barColor);
            }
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
    delete scene;
    return 0;
}