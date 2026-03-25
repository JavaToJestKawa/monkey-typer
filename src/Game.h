#pragma once

#include <iostream>
#include <ctime>
#include <random>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <fmt/core.h>
#include <fmt/ranges.h>
class Game {
private:
//Fields
    sf::RenderWindow window;                //window
    sf::Font font1;                         //font1
    sf::Font font2;                         //font2
    sf::Font font3;                         //font3
    sf::Color windowColor;                  //windowColor
    sf::Font fontGameOver;                  //fontGameOver
    sf::Font fontCurrent;                   //fontCurrent
    int characterSize;                      //characterSize
    int maxCharacterSize = 30;              //maxCharacterSize
    int midCharacterSize = 20;              //midCharacterSize
    int minCharacterSize = 10;              //minCharacterSize
    float textSpawnTimerMax;                //spawn speed limiter
    float textSpawnTimer;                   //spawn speed
    bool textSpawnTimerIncrease = false;    //increase/decrease of spawned text velocity
    float textMove = 0.35f;                 //text speed
    int textMargin;                         //arg of generateRandomWithoutCollision()
    std::mt19937 rng;                       //random number generator
    static std::vector<float> previousLocations;//holds n previous textsScreen locations

    std::vector<std::string> words;         //words holder
    sf::Text displayText;                   //displayText
    sf::Color displayTextFontColor;         //displayTextFontColor
    std::vector<sf::Text> textsScreen;      //texts from words to display on screen
    std::string input;                      //user text input
    sf::Text inputScreen;                   //user text input to display on screen
    int score;                              //score
    sf::Text scoreScreen;                   //score to display on screen
    int lives = 3;                          //lives
    sf::ConvexShape heartShape1;            //heartShape1 to display on screen
    sf::ConvexShape heartShape2;            //heartShape2 to display on screen
    sf::ConvexShape heartShape3;            //heartShape3 to display on screen
    sf::Text gameOver;                      //GameOver to display on screen
    int colorChanger;                       //colorChanger effect to display on
    //screen if input is detected after losing game
    sf::Text livesScreen;                   //lives to display on screen

//Private functions
    //Text spawner - spawns text on screen
    auto spawnText() -> void;

    //Random int generator - generates random int between min, max
    static auto randomInt(int min, int max) -> int;

    //Random float generator - generates random float between min, max
    static auto randomFloat(float min, float max) -> float;

    //Collision checker - checks if collision occurred with previously displayed text
    static auto hasCollision(float randomFloatNum, float margin) -> bool;

    //Random float generator + Collision checker
    static auto generateRandomWithoutCollision(float minHeight, float maxHeight, float margin) -> float;

//    Changes style mode of displayed texts
//    static auto changeMode(sf::Color windowColor, sf::Color displayTextFontColor) -> void;

public:

//Constructor
    Game(const std::vector<std::string> &vecFromMain);

//Destructor
    virtual ~Game();

//Public functions
    //Game power supply unit :) - keeps game going
    auto windowOpen() const -> bool;

    //Game updater - updates game
    auto update() -> void;

    //Game renderer - renders previously updated game
    auto render() -> void;
};
