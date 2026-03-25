#include "Game.h"

//Fields
std::vector<float> Game::previousLocations;

//Constructor
Game::Game(const std::vector<std::string> &vecFromMain) {
//    loading fonts
    if (!font1.loadFromFile("../assets/fonts/Silkscreen/SilkscreenRegular.ttf")) {
        std::cerr << "Error occurred (font issue)";
        exit(EXIT_FAILURE);
    }
    if (!font2.loadFromFile("../assets/fonts/OpenSans/OpenSans.ttf")) {
        std::cerr << "Error occurred (font issue)";
        exit(EXIT_FAILURE);
    }
    if (!font3.loadFromFile("../assets/fonts/RussoOne/RussoOneRegular.ttf")) {
        std::cerr << "Error occurred (font issue)";
        exit(EXIT_FAILURE);
    }
    if (!fontGameOver.loadFromFile("../assets/fonts/Silkscreen/SilkscreenBold.ttf")) {
        std::cerr << "Error occurred (font issue)";
        exit(EXIT_FAILURE);
    }

//    Setting default font
    fontCurrent = font1;

//    Setting default font color
    displayTextFontColor = sf::Color::Magenta;

//    Setting default characterSize
    characterSize = midCharacterSize;

//    Crating window
    window.create(sf::VideoMode::getDesktopMode(), "Monkey Typer", sf::Style::Fullscreen);
    window.setFramerateLimit(144);

//    Creating window color
    windowColor = sf::Color(30, 50, 100);

//    Creating score to display on screen
    scoreScreen.setFont(fontCurrent);
    scoreScreen.setCharacterSize(30);
    scoreScreen.setFillColor(sf::Color::White);
    scoreScreen.setPosition(15, 15);
    scoreScreen.setString("0");

//    Creating gameOver to display on screen
    gameOver.setFont(fontGameOver);
    gameOver.setCharacterSize(150);
    gameOver.setOutlineThickness(5);
    gameOver.setFillColor(sf::Color::Red);
    gameOver.setOutlineColor(sf::Color::Black);
    gameOver.setString("GAME OVER!");
    gameOver.setPosition(
            (window.getSize().x - gameOver.getGlobalBounds().width) / 2,
            (window.getSize().y - gameOver.getGlobalBounds().height) / 2
    );

//    Creating input to display on screen
    inputScreen.setFont(fontCurrent);
    inputScreen.setCharacterSize(characterSize);
    inputScreen.setFillColor(sf::Color::Green);
    inputScreen.setPosition(window.getSize().x / 2, 5);
    inputScreen.setString("...");

//    Creating words base
    words = vecFromMain;

//    Creating Hearts to display on screen according to amount lives
    heartShape1.setPointCount(9);
    heartShape1.setPoint(0, sf::Vector2f(50, 75));
    heartShape1.setPoint(1, sf::Vector2f(25, 42.5));
    heartShape1.setPoint(2, sf::Vector2f(30, 25));
    heartShape1.setPoint(3, sf::Vector2f(45, 25));
    heartShape1.setPoint(4, sf::Vector2f(50, 37.5));
    heartShape1.setPoint(5, sf::Vector2f(55, 25));
    heartShape1.setPoint(6, sf::Vector2f(70, 25));
    heartShape1.setPoint(7, sf::Vector2f(75, 42.5));
    heartShape1.setPoint(8, sf::Vector2f(50, 75));
    heartShape1.setFillColor(sf::Color::Red);
    heartShape1.setPosition(window.getSize().x - 2 * heartShape1.getGlobalBounds().getSize().x, 5);

    heartShape2.setPointCount(9);
    heartShape2.setPoint(0, sf::Vector2f(50, 75));
    heartShape2.setPoint(1, sf::Vector2f(25, 42.5));
    heartShape2.setPoint(2, sf::Vector2f(30, 25));
    heartShape2.setPoint(3, sf::Vector2f(45, 25));
    heartShape2.setPoint(4, sf::Vector2f(50, 37.5));
    heartShape2.setPoint(5, sf::Vector2f(55, 25));
    heartShape2.setPoint(6, sf::Vector2f(70, 25));
    heartShape2.setPoint(7, sf::Vector2f(75, 42.5));
    heartShape2.setPoint(8, sf::Vector2f(50, 75));
    heartShape2.setFillColor(sf::Color::Red);
    heartShape2.setPosition(window.getSize().x - 3 * heartShape2.getGlobalBounds().getSize().x - 10, 5);

    heartShape3.setPointCount(9);
    heartShape3.setPoint(0, sf::Vector2f(50, 75));
    heartShape3.setPoint(1, sf::Vector2f(25, 42.5));
    heartShape3.setPoint(2, sf::Vector2f(30, 25));
    heartShape3.setPoint(3, sf::Vector2f(45, 25));
    heartShape3.setPoint(4, sf::Vector2f(50, 37.5));
    heartShape3.setPoint(5, sf::Vector2f(55, 25));
    heartShape3.setPoint(6, sf::Vector2f(70, 25));
    heartShape3.setPoint(7, sf::Vector2f(75, 42.5));
    heartShape3.setPoint(8, sf::Vector2f(50, 75));
    heartShape3.setFillColor(sf::Color::Red);
    heartShape3.setPosition(window.getSize().x - 4 * heartShape3.getGlobalBounds().getSize().x - 20, 5);

//    Creating score
    score = 0;

//    Creating lives
    lives = 3;

//    Creating textSpawnTimer and textSpawnTimerMax to control velocity of spawning words
    textSpawnTimerMax = 100.f;
    textSpawnTimer = textSpawnTimerMax;
}

//Destructor
Game::~Game() {}

//Game power supply unit :)
auto Game::windowOpen() const -> bool {
    return window.isOpen();
}

//Game updater
auto Game::update() -> void {
//    Spawning text
    if (textSpawnTimer >= textSpawnTimerMax) {
        spawnText();
        textSpawnTimer = 0.f;
    } else {
        auto deviation = randomFloat(0, 2.f); //Randomizes SpawnTime
        textSpawnTimer += 0.4f * deviation;
    }

//    Text moving
    for (auto &t: textsScreen) {
        t.move(textMove, 0.f);
    }

//    Handling input
    auto event = sf::Event();
    while (window.pollEvent(event)) {
//        Closes window by clicking x on window (doesn't work in fullscreen mode)
        if (event.type == sf::Event::Closed) {
            window.close();
        }

//        Closes window by clicking on Escape
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape)) {
            window.close();
        }

//        Handles combinations of keys
        if (event.type == sf::Event::KeyPressed) {
//            Handles [Ctrl]+[ ]
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::LControl) ||
                sf::Keyboard::isKeyPressed(sf::Keyboard::RControl))
                //[Ctrl]
            {
                if ((event.key.code == sf::Keyboard::Add ||
                     event.key.code == sf::Keyboard::Equal)
                    && (characterSize < maxCharacterSize)) //[+]
                {
//                    Changes size of texts to display on screen
                    characterSize += 5;
//                    Changes size of texts already displayed on screen
                    for (auto &t: textsScreen) {
                        t.setCharacterSize(characterSize);
                    }
                } else if ((event.key.code == sf::Keyboard::Subtract ||
                            event.key.code == sf::Keyboard::Dash)
                           && (characterSize > minCharacterSize)) //[-]
                {
//                    Changes size of texts to display on screen
                    characterSize -= 5;
//                    Changes size of texts already displayed on screen
                    for (auto &t: textsScreen) {
                        t.setCharacterSize(characterSize);
                    }
                }
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num1)
                       || sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad1)) {
//                Changes of texts to display on screen
                windowColor = sf::Color(30, 50, 100);
                fontCurrent = font1;
                displayTextFontColor = sf::Color::Magenta;
//                Changes of texts to display on screen
                for (auto &t: textsScreen) {
                    t.setFont(fontCurrent);
                    t.setFillColor(displayTextFontColor);
                }
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num2)
                       || sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad2)) {
//                Changes of texts to display on screen
                windowColor = sf::Color(100, 100, 100);
                fontCurrent = font2;
                displayTextFontColor = sf::Color::Black;
//                Changes of texts already displayed on screen
                for (auto &t: textsScreen) {
                    t.setFont(fontCurrent);
                    t.setFillColor(displayTextFontColor);
                }
            } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num3)
                       || sf::Keyboard::isKeyPressed(sf::Keyboard::Numpad3)) {
//                Changes of texts to display on screen
                windowColor = sf::Color(40, 140, 240);
                fontCurrent = font3;
                displayTextFontColor = sf::Color::Yellow;
//                Changes of texts already displayed on screen
                for (auto &t: textsScreen) {
                    t.setFont(fontCurrent);
                    t.setFillColor(displayTextFontColor);
                }
            }
        }

//        Handles text inputs
        if (event.type == sf::Event::TextEntered) {
            if (lives != 0) {
                if (event.text.unicode == 8) { //Handles backspace
                    if (!input.empty()) {
                        input.pop_back();
                    }
                } else if (event.text.unicode == 9) {
//                    Handling tab
//                    (providing possibility to set amount of spawned text and its spped at once)
                    if (!textSpawnTimerIncrease && textSpawnTimerMax < 120) {
                        textSpawnTimerMax += 20;
                        textMove -= 0.20f;
                    } else if (textSpawnTimerIncrease && textSpawnTimerMax > 90) {
                        textMove += 0.20f;
                        textSpawnTimerMax -= 20;
                    }
                    if (textSpawnTimerMax == 120) {
                        textSpawnTimerIncrease = true;
                    } else if (textSpawnTimerMax == 80) {
                        textSpawnTimerIncrease = false;
                    }
                } else if (event.text.unicode == 32 && !input.empty() && input.back() != ' ') { //Handles space
                    // (if first or last char is space, then it's ignored)
                    input += ' ';
                } else if (event.text.unicode < 128 && event.text.unicode != 13 &&
                           event.text.unicode != 32 && event.text.unicode != 9 &&
                           //Handling unicode without space, tab, enter ^^
                           //Handling unicode without nums
                           event.text.unicode != 48 && event.text.unicode != 49 &&
                           event.text.unicode != 50 && event.text.unicode != 51 &&
                           event.text.unicode != 52 && event.text.unicode != 53 &&
                           event.text.unicode != 54 && event.text.unicode != 55 &&
                           event.text.unicode != 56 && event.text.unicode != 57) {
                    if ((!(sf::Keyboard::isKeyPressed(sf::Keyboard::LControl) && event.text.unicode != '-') ||
                         (sf::Keyboard::isKeyPressed(sf::Keyboard::RControl)) && event.text.unicode != '-')) {
                        // Handles regular characters, non-Enter, non-[Ctrl]+[-]
                        input += static_cast<char>(event.text.unicode);
                    }
                }
            } else { //Handles any input after losing game, by giving instruction to user
                colorChanger++;
                input = "Click Esc to leave";
                inputScreen.setPosition(20, 20);

//                Instruction color changing effect
//                activated by any click on keyboard
                if (colorChanger % 2) {
                    inputScreen.setFillColor(sf::Color::Green);
                } else {
                    inputScreen.setFillColor(sf::Color::Yellow);
                }
            }
        }

        //Updates previously modified input
        inputScreen.setString(input);
    }

//    Closing window (Esc)
//    Checking if input=expected and if so
//    deleting first matching word from begin of vector
//    aka first matching word from the right side of window
    for (auto it = textsScreen.begin(); it != textsScreen.end();) {
//        auto someStr = static_cast<std::string>((*it).getString());       //??
        if ((*it).getString() == input && lives != 0) {
            score++;
            std::string scoreStr = std::to_string(score);
            input.clear();
            textsScreen.erase(it);
            inputScreen.setString("...");       //visual effect of loading input
            // - three dots visible for a while
            scoreScreen.setString(scoreStr);
            break;
        } else {
            ++it;       //increasing iterator in case of non-match
        }
    }

//    Checking if the oldest word has crossed right side of window and if so
//    decreasing count of lives and erasing this element from vector
    auto oldestWord = textsScreen.begin();
    if (oldestWord != textsScreen.end() && (*oldestWord).getPosition().x > window.getSize().x) {
        if (lives == 3) {
            heartShape3.setFillColor(sf::Color::Black);
        } else if (lives == 2) {
            heartShape2.setFillColor(sf::Color::Black);
        } else if (lives == 1) {
            heartShape1.setFillColor(sf::Color::Black);
            //score -> finalScore
            auto scoreToString = std::to_string(score);
            auto finalScore = "Score: " + scoreToString;
            scoreScreen.setCharacterSize(40);
            scoreScreen.setFont(font1);
            scoreScreen.setString(finalScore);
            scoreScreen.setPosition(
                    gameOver.getPosition().x,
                    gameOver.getPosition().y + gameOver.getCharacterSize() + 20
            );
        }

//        Decreasing count of lives
        if (lives > 0) {
            lives--;
        }

//        Erasing the oldest word from vec
        textsScreen.erase(oldestWord);
    }
}

//Game renderer
auto Game::render() -> void {
//    Clearing previous screen
    window.clear(windowColor);

//    Drawing newly generated words
    for (auto &t: textsScreen) {
        window.draw(t);
    }

//    Drawing users input, heart shapes, score/finalScore
    window.draw(inputScreen);
    window.draw(heartShape1);
    window.draw(heartShape2);
    window.draw(heartShape3);
    if (lives != 0) {
        window.draw(scoreScreen);
    }
    if (lives == 0) {
        window.draw(gameOver);
        window.draw(scoreScreen);
    }
    window.display();
}

//Text spawner
auto Game::spawnText() -> void {
//    Generating random int from given range
    auto randomIntNum = randomInt(0, words.size() - 1);
    auto loopContinue = true;

//    Setting parameters of text to be displayed on screen
    displayText.setFont(fontCurrent);
    displayText.setCharacterSize(characterSize);
    displayText.setFillColor(displayTextFontColor);
    displayText.setString(words[randomIntNum]);

//    Setting range of possible locations for previously generated text to display on screen
    auto minHeight = 0.f;
    auto maxHeight = window.getSize().y - displayText.getGlobalBounds().height - 15;

//    Generating random location for previously generated text
//    with ensuring that it wonn't cover previously generated texts
    auto randomFloatNum = generateRandomWithoutCollision(minHeight, maxHeight, characterSize);
    auto previousLocatinCapacityLimit = 8;     //Because of randomness of locations
    // different words lenghts and possible speeds
    // - cannot be computed and needs to be set manually

//    Pushing new location into previousLocations vec
    Game::previousLocations.push_back(randomFloatNum);

//    Getting rid of the oldest location
    if (Game::previousLocations.size() >= previousLocatinCapacityLimit) {
        Game::previousLocations.erase(Game::previousLocations.begin());
    }

//    Setting non-collision position of generated text
    displayText.setPosition(0.f, randomFloatNum);
    textsScreen.push_back(displayText);
}

//Random int generator
auto Game::randomInt(int min, int max) -> int {
//    Generating random int from range given by arguments
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distr(min, max);
    return distr(gen);
}

//Random float generator
auto Game::randomFloat(float min, float max) -> float {
//    Generating random float from range given by arguments
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> distr(min, max);
    return distr(gen);
}

//Collision checker
auto Game::hasCollision(float randomFloatNum, float margin) -> bool {
//    Checking if collision (within margin rage) with previously generated text occurred
//    if so returning false
    for (const auto &location: Game::previousLocations) {
        if (
                randomFloatNum < location + static_cast<float>(margin)
                && randomFloatNum > location - static_cast<float>(margin)) {
            return true;
        }
    }
    return false;
}

//Random float generator + Collision checker
auto Game::generateRandomWithoutCollision(float minHeight, float maxHeight,
                                          float margin) -> float {
//    Generating random float from range given by arguments
//    and checking if collision (within margin rage) with previously generated text occured
//    if so returning false
    auto randomFloatNum = float();
    auto collision = true;

    do {
        randomFloatNum = randomFloat(minHeight, maxHeight);
        collision = hasCollision(randomFloatNum, margin);
    } while (collision);

    return randomFloatNum;
}
