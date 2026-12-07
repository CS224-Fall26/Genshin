# Builds the test arena (Party vs one Boss).
#   make        -> builds ./game_test (game_test.exe on Windows)
#   make run    -> builds and runs it from the project root (so assets/ is found)
#   make clean


CXX      ?= g++
CXXFLAGS := -std=c++17 -Wall -Iinclude
LIBS     := -lsfml-graphics -lsfml-window -lsfml-system

SRC := src/Boss.cpp \
       src/Character.cpp \
       src/Element.cpp \
       src/Enemy.cpp \
       src/Entity.cpp \
       src/Mitya.cpp \
       src/Odette.cpp \
       src/YaeMiko.cpp \
       src/Valeriy.cpp \
       src/Party.cpp \
       src/Weapon.cpp \
       src/main.cpp \
       src/CharacterFactory.cpp\
       src/Slime.cpp \
       src/Goblin.cpp \
       src/EnemyFactory.cpp \
       src/Wave.cpp

TARGET := game_test

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LIBS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe

.PHONY: run clean
