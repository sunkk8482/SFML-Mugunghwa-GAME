#pragma once

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <array>
#include <random>
#include <string>
#include <vector>

class Game {
public:
    explicit Game(const std::string& assetDirectory);
    void run();

private:
    enum class Screen { Ready, Playing, Won, Lost };
    enum class DollState { Waiting, Singing, Watching };
    struct Runner {
        float x = 0.f;
        bool moving = false;
        bool dead = false;
        float animationTime = 0.f;
        float decisionTime = 0.f;
    };

    void startGame();
    void update(float elapsed);
    void updateDoll(float elapsed);
    void draw();
    void drawRunner(const Runner& runner, bool player);
    int randomInt(int min, int max);

    sf::RenderWindow window_;
    std::mt19937 random_;
    Screen screen_ = Screen::Ready;
    DollState dollState_ = DollState::Waiting;
    float gameTime_ = 0.f;
    float dollTime_ = 0.f;
    float waitDuration_ = 0.f;
    int songIndex_ = 0;
    Runner player_;
    std::vector<Runner> npcs_;

    sf::Texture background_, ready_, victory_, playerMove_, playerDeath_;
    sf::Texture npcMove_, npcDeath_, dollBack_, dollFront_;
    sf::Font font_;
    std::array<sf::SoundBuffer, 4> songBuffers_;
    sf::SoundBuffer backgroundBuffer_, readyBuffer_, gunBuffer_;
    std::array<sf::Sound, 4> songs_;
    sf::Sound backgroundMusic_, readyMusic_, gun_;
};
