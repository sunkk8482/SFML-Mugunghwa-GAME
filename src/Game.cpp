#include "Game.h"

#include <algorithm>
#include <filesystem>
#include <stdexcept>

namespace {
constexpr unsigned int width = 1490;
constexpr unsigned int height = 400;
constexpr float gameDuration = 149.f;
constexpr float playerSpeed = 160.f;
constexpr float npcSpeed = 220.f;
constexpr std::array<float, 4> songDurations{{6.5f, 3.25f, 1.625f, 1.f}};

template <typename Resource>
void load(Resource& resource, const std::filesystem::path& directory, const char* name) {
    const auto path = directory / name;
    if (!resource.loadFromFile(path.string())) {
        throw std::runtime_error("Failed to load asset: " + path.string());
    }
}
}

Game::Game(const std::string& assetDirectory)
    : window_(sf::VideoMode(width, height), "Mugunghwa"), random_(std::random_device{}()) {
    const std::filesystem::path assets(assetDirectory);
    load(background_, assets, "background.png");
    load(ready_, assets, "press.png");
    load(victory_, assets, "victory.png");
    load(playerMove_, assets, "mymove.png");
    load(npcMove_, assets, "npcmove.png");
    load(doll_, assets, "doll.png");
    load(font_, assets, "PressStart2P-Regular.ttf");
    const std::array<const char*, 4> songNames{{"sou.wav", "sou2.wav", "sou4.wav", "sou8.wav"}};
    for (std::size_t i = 0; i < songs_.size(); ++i) {
        load(songBuffers_[i], assets, songNames[i]);
        songs_[i].setBuffer(songBuffers_[i]);
    }
    load(backgroundBuffer_, assets, "backmusic.wav");
    load(readyBuffer_, assets, "degimusic.wav");
    load(gunBuffer_, assets, "GUNSHOT.wav");
    backgroundMusic_.setBuffer(backgroundBuffer_);
    backgroundMusic_.setVolume(60.f);
    backgroundMusic_.setLoop(true);
    readyMusic_.setBuffer(readyBuffer_);
    readyMusic_.setLoop(true);
    gun_.setBuffer(gunBuffer_);
    window_.setFramerateLimit(60);
    readyMusic_.play();
}

int Game::randomInt(int min, int max) {
    return std::uniform_int_distribution<int>(min, max)(random_);
}

void Game::startGame() {
    player_ = Runner{};
    npcs_.assign(20, Runner{});
    for (auto& npc : npcs_) {
        npc.x = static_cast<float>(randomInt(0, 200));
        npc.moving = randomInt(0, 1) == 1;
    }
    gameTime_ = dollTime_ = 0.f;
    waitDuration_ = static_cast<float>(randomInt(1, 7));
    dollState_ = DollState::Waiting;
    screen_ = Screen::Playing;
    readyMusic_.stop();
    backgroundMusic_.play();
}

void Game::run() {
    sf::Clock clock;
    while (window_.isOpen()) {
        sf::Event event{};
        while (window_.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window_.close();
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Space) {
                if (screen_ == Screen::Ready) startGame();
                else if (screen_ == Screen::Won || screen_ == Screen::Lost) {
                    screen_ = Screen::Ready;
                    readyMusic_.play();
                }
            }
        }
        const float elapsed = clock.restart().asSeconds();
        if (screen_ == Screen::Playing) update(elapsed);
        draw();
    }
}

void Game::updateDoll(float elapsed) {
    dollTime_ += elapsed;
    if (dollState_ == DollState::Waiting && dollTime_ >= waitDuration_) {
        songIndex_ = randomInt(0, 3);
        songs_[songIndex_].play();
        dollState_ = DollState::Singing;
        dollTime_ = 0.f;
    } else if (dollState_ == DollState::Singing && dollTime_ >= songDurations[songIndex_]) {
        dollState_ = DollState::Watching;
        dollTime_ = 0.f;
    } else if (dollState_ == DollState::Watching && dollTime_ >= 3.f) {
        dollState_ = DollState::Waiting;
        waitDuration_ = static_cast<float>(randomInt(1, 7));
        dollTime_ = 0.f;
    }
}

void Game::update(float elapsed) {
    gameTime_ += elapsed;
    updateDoll(elapsed);
    const bool watching = dollState_ == DollState::Watching;
    player_.moving = sf::Keyboard::isKeyPressed(sf::Keyboard::Right);
    if (!player_.dead && (gameTime_ >= gameDuration || (watching && player_.moving))) {
        player_.dead = true;
        player_.animationTime = 0.f;
        gun_.play();
    }
    if (player_.dead) {
        player_.animationTime += elapsed;
        if (player_.animationTime >= 3.f) {
            screen_ = Screen::Lost;
            backgroundMusic_.stop();
            for (auto& song : songs_) song.stop();
        }
    } else if (player_.moving) {
        player_.x += playerSpeed * elapsed;
        player_.animationTime += elapsed;
        if (player_.x > 1400.f) {
            screen_ = Screen::Won;
            backgroundMusic_.stop();
            for (auto& song : songs_) song.stop();
        }
    }
    for (auto& npc : npcs_) {
        if (npc.dead) { npc.animationTime += elapsed; continue; }
        npc.decisionTime += elapsed;
        if (npc.decisionTime >= 2.5f && !watching) {
            npc.moving = randomInt(0, dollState_ == DollState::Singing ? 10 : 1) == 1;
            npc.decisionTime = 0.f;
        }
        if (gameTime_ >= gameDuration || (watching && npc.moving)) {
            npc.dead = true;
            npc.animationTime = 0.f;
        } else if (npc.moving) {
            npc.x += npcSpeed * elapsed;
            npc.animationTime += elapsed;
        }
    }
}

void Game::drawRunner(const Runner& runner, bool player) {
    const sf::Texture& texture = player ? playerMove_ : npcMove_;
    sf::Sprite sprite(texture);
    const int frame = runner.dead ? 0 : static_cast<int>(runner.animationTime / 0.12f) % 4;
    const int frameWidth = static_cast<int>(texture.getSize().x / 4);
    const int frameHeight = static_cast<int>(texture.getSize().y);
    sprite.setTextureRect(sf::IntRect(frame * frameWidth, 0, frameWidth, frameHeight));
    sprite.setScale(100.f / frameWidth, 100.f / frameHeight);
    if (runner.dead) sprite.setColor(sf::Color(150, 150, 150));
    sprite.setPosition(runner.x, 300.f);
    window_.draw(sprite);
}

void Game::draw() {
    window_.clear();
    if (screen_ == Screen::Ready || screen_ == Screen::Won) {
        const auto& texture = screen_ == Screen::Ready ? ready_ : victory_;
        sf::Sprite screen(texture);
        screen.setScale(static_cast<float>(width) / texture.getSize().x,
                        static_cast<float>(height) / texture.getSize().y);
        window_.draw(screen);
        sf::Text title(screen_ == Screen::Ready ? "RED LIGHT GREEN LIGHT" : "YOU WIN!", font_, 36);
        title.setFillColor(sf::Color(43, 49, 71));
        const auto bounds = title.getLocalBounds();
        title.setPosition((width - bounds.width) / 2.f, 100.f);
        window_.draw(title);
        sf::Text prompt("PRESS SPACE", font_, 20);
        prompt.setFillColor(sf::Color(43, 49, 71));
        prompt.setPosition((width - prompt.getLocalBounds().width) / 2.f, 180.f);
        window_.draw(prompt);
    }
    else {
        sf::Sprite background(background_);
        background.setScale(static_cast<float>(width) / background_.getSize().x,
                            static_cast<float>(height) / background_.getSize().y);
        window_.draw(background);
        sf::RectangleShape ground(sf::Vector2f(static_cast<float>(width), 10.f));
        ground.setPosition(0.f, 390.f);
        ground.setFillColor(sf::Color::Yellow);
        window_.draw(ground);
        sf::Text timer("Time : " + std::to_string(std::max(0, static_cast<int>(gameDuration - gameTime_ + 0.999f))), font_, 28);
        timer.setPosition(500.f, 100.f);
        timer.setFillColor(sf::Color::Black);
        window_.draw(timer);
        sf::Sprite doll(doll_);
        const int dollWidth = static_cast<int>(doll_.getSize().x / 2);
        const int dollHeight = static_cast<int>(doll_.getSize().y);
        doll.setTextureRect(sf::IntRect(dollState_ == DollState::Watching ? dollWidth : 0, 0, dollWidth, dollHeight));
        doll.setScale(150.f / dollWidth, 240.f / dollHeight);
        doll.setPosition(1300.f, 30.f);
        window_.draw(doll);
        for (const auto& npc : npcs_) drawRunner(npc, false);
        drawRunner(player_, true);
        if (screen_ == Screen::Lost) {
            sf::Text message("Game Over - Press Space", font_, 24);
            message.setPosition(400.f, 180.f);
            message.setFillColor(sf::Color::Red);
            window_.draw(message);
        }
    }
    window_.display();
}
