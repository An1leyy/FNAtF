#pragma once
#include "Constants.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <fstream>
#include <exception>
#include <algorithm>
#include <utility>

namespace FNAtF
{
    enum Position
    {
        menu,
        night,
        minigame,
        cutscene
    };

    enum CutsceneStatus
    {
        waiting,
        playing,
        end
    };

    enum Status
    {
        main,
        inactive,
        press
    };

    enum Side
    {
        none,
        right,
        left,
        up,
        down
    };

    enum BotDifficulty
    {
        easy,
        normal,
        hard
    };

    enum Cam
    {
        cam,
        camA,
        camS,
        camB,
        camAS,
        camAB,
        camSB,
        camASB,
        camC,
        camAC
    };

    class WaitTimer
    {
        private:
            bool _waitTimerStatus = false;
            unsigned _waitTo = 0;
            sf::Clock _waitTimer;
        public:
            void wait(unsigned time);
            bool status();
            void reset();
    };

    unsigned readSave(const std::string& path);
    void save(const std::string& path, unsigned night);

    class GameError : public std::exception
    {
        private:
            std::string message;
            
        public:
            GameError(const std::string& msg);
            const char* what() const noexcept override;
    };

    class TexturesContainer
    {
        private:
            std::vector<std::pair<std::string, std::string>> _paths =
            {
                {"../data/textures/menuloop1ver2.png", "menuBg1"},
                {"../data/textures/menuloop2ver2.png", "menuBg2"},
                {"../data/textures/logo.png", "menuLogo"},
                {"../data/textures/menucredits.png", "menuCredits"},
                {"../data/textures/menunewgame.png", "newGame"},
                {"../data/textures/menucontinue.png", "continue"},
                {"../data/textures/menuquit.png", "quit"},
                {"../data/textures/menuarrow.png", "menuArrow"},
                {"../data/textures/menuc1.png", "menuc1"},
                {"../data/textures/menuc2.png", "menuc2"},
                {"../data/textures/menuc3.png", "menuc3"},
                {"../data/textures/menuc4.png", "menuc4"},
                {"../data/textures/menuc5.png", "menuc5"},
                {"../data/textures/menustar.png", "menuStar"},
                {"../data/textures/windowmode.png", "windowMode"},
                {"../data/textures/12am.png", "12am"},
                {"../data/textures/1am.png", "1am"},
                {"../data/textures/2am.png", "2am"},
                {"../data/textures/3am.png", "3am"},
                {"../data/textures/4am.png", "4am"},
                {"../data/textures/5am.png", "5am"},
                {"../data/textures/camsign1.png", "camsign1"},
                {"../data/textures/camsign1un.png", "camsign1un"},
                {"../data/textures/camsign1act.png", "camsign1act"},
                {"../data/textures/camsign2.png", "camsign2"},
                {"../data/textures/camsign2un.png", "camsign2un"},
                {"../data/textures/camsign2act.png", "camsign2act"},
                {"../data/textures/camsign3.png", "camsign3"},
                {"../data/textures/camsign3un.png", "camsign3un"},
                {"../data/textures/camsign3act.png", "camsign3act"},
                {"../data/textures/camsign4.png", "camsign4"},
                {"../data/textures/camsign4un.png", "camsign4un"},
                {"../data/textures/camsign4act.png", "camsign4act"},
                {"../data/textures/camsign5.png", "camsign5"},
                {"../data/textures/camsign5un.png", "camsign5un"},
                {"../data/textures/camsign5act.png", "camsign5act"},
                {"../data/textures/camsign6.png", "camsign6"},
                {"../data/textures/camsign6un.png", "camsign6un"},
                {"../data/textures/camsign6act.png", "camsign6act"},
                {"../data/renders/cam1.png", "cam1"},
                {"../data/renders/cam1snowman.png", "cam1snowman"},
                {"../data/renders/cam1bear.png", "cam1bear"},
                {"../data/renders/cam1snowmanbear.png", "cam1snowmanbear"},
                {"../data/renders/cam2.png", "cam2"},
                {"../data/renders/cam2alert.png", "cam2alert"},
                {"../data/renders/cam2snowman.png", "cam2snowman"},
                {"../data/renders/cam2bear.png", "cam2bear"},
                {"../data/renders/cam2alertsnowman.png", "cam2alertsnowman"},
                {"../data/renders/cam2alertbear.png", "cam2alertbear"},
                {"../data/renders/cam2snowmanbear.png", "cam2snowmanbear"},
                {"../data/renders/cam2alertsnowmanbear.png", "cam2alertsnowmanbear"},
                {"../data/renders/cam3.png", "cam3"},
                {"../data/renders/cam3alert.png", "cam3alert"},
                {"../data/renders/cam3snowman.png", "cam3snowman"},
                {"../data/renders/cam3bear.png", "cam3bear"},
                {"../data/renders/cam3alertsnowman.png", "cam3alertsnowman"},
                {"../data/renders/cam3alertbear.png", "cam3alertbear"},
                {"../data/renders/cam3snowmanbear.png", "cam3snowmanbear"},
                {"../data/renders/cam3alertsnowmanbear.png", "cam3alertsnowmanbear"},
                {"../data/renders/cam4.png", "cam4"},
                {"../data/renders/cam4alert.png", "cam4alert"},
                {"../data/renders/cam4snowman.png", "cam4snowman"},
                {"../data/renders/cam4bear.png", "cam4bear"},
                {"../data/renders/cam4alertsnowman.png", "cam4alertsnowman"},
                {"../data/renders/cam4alertbear.png", "cam4alertbear"},
                {"../data/renders/cam4snowmanbear.png", "cam4snowmanbear"},
                {"../data/renders/cam4alertsnowmanbear.png", "cam4alertsnowmanbear"},
                {"../data/renders/cam5.png", "cam5"},
                {"../data/renders/cam5alert.png", "cam5alert"},
                {"../data/renders/cam5snowman.png", "cam5snowman"},
                {"../data/renders/cam5bear.png", "cam5bear"},
                {"../data/renders/cam5alertsnowman.png", "cam5alertsnowman"},
                {"../data/renders/cam5alertbear.png", "cam5alertbear"},
                {"../data/renders/cam5snowmanbear.png", "cam5snowmanbear"},
                {"../data/renders/cam5alertsnowmanbear.png", "cam5alertsnowmanbear"},
                {"../data/renders/cam6.png", "cam6"},
                {"../data/renders/cam6bear.png", "cam6bear"},
            };
            std::unordered_map<std::string, sf::Texture> _data;
        public:
            TexturesContainer();
            const sf::Texture& getTexture(std::string name) const;
    };

    class Button
    {
        private:
            sf::Texture _mainTexture;
            sf::Texture _inactiveTexture;
            sf::Texture _pressTexture;
            sf::Sprite _sprite;
            Status _status = main;
            bool _isActive = true;
        public:
            Button() = delete;
            Button(const sf::Texture& mainTexture, const sf::Texture& inactiveTexture, const sf::Texture& pressTexture, sf::Vector2f pos);
            void update(const sf::Vector2f& mousePosition, bool isMousePressed);
            void draw(sf::RenderTarget& target) const;
            Status getStatus() const;
            void deReActivate();
            void setPosition(sf::Vector2f pos);
            bool cursorStatus(const sf::Vector2f& mousePosition);
    };

    class MenuBG
    {
        private:
            std::vector<sf::Texture> _data;
            unsigned _curBG = 0;
            sf::Sprite _sprite0;
            sf::Sprite _sprite1;
            sf::Clock _timer;
            bool _activeSprite = 0;
            int _alpha = 255;
            sf::RectangleShape _black{sf::Vector2f(100.0, 100.0)};
            sf::Clock _randomTimer;
            unsigned _randomTime = 1000;
        public:
            MenuBG(const sf::Texture& bg1, const sf::Texture& bg2, const sf::Texture& bg3);
            MenuBG(const MenuBG&) = delete;
            MenuBG& operator=(const MenuBG&) = delete;
            void update();
            void draw(sf::RenderTarget& target);
            void reset();
    };

    class Collision
    {
        private:
            sf::Vector2f _leftTop;
            sf::Vector2f _rightBot;
        public:
            Collision(sf::Vector2f leftTop, sf::Vector2f rightBot);
            Side checkCollision(sf::FloatRect getCharacterBounds) const;
    };

    class NightStartCutscene
    {
        private:
            std::vector<std::pair<std::string, std::string>> _paths =
            {
                {"../data/textures/news.png", "newspaper"},
                {"../data/textures/night1screen.png", "night1screen"},
                {"../data/textures/night2screen.png", "night2screen"},
                {"../data/textures/night3screen.png", "night3screen"},
                {"../data/textures/night4screen.png", "night4screen"},
                {"../data/textures/night5screen.png", "night5screen"}
            };
            std::unordered_map<std::string, sf::Texture> _data;
            sf::Clock _timer;
            CutsceneStatus _status = CutsceneStatus::waiting;
            unsigned _currentNight;
            sf::Sprite _mainSprite;
            sf::RectangleShape _black{sf::Vector2f(100.0, 100.0)};
            unsigned _blackTransparency;
            bool _newspaperStatus = true;
            bool _nightScreenStatus = true;
        public:
            NightStartCutscene();
            NightStartCutscene(const NightStartCutscene&) = delete;
            NightStartCutscene& operator=(const NightStartCutscene&) = delete;
            void play(unsigned currentNight);
            void reset();
            void update();
            void draw(sf::RenderTarget& target);
            CutsceneStatus getStatus() const;
    };

    class NightEndCutscene
    {
        private:
            std::vector<std::pair<std::string, std::string>> _paths =
            {
                {"../data/textures/6am.png", "6am"}
            };
            std::unordered_map<std::string, sf::Texture> _data;
            sf::Clock _timer;
            CutsceneStatus _status = CutsceneStatus::waiting;
            sf::Sprite _mainSprite;
            sf::RectangleShape _black{sf::Vector2f(100.0, 100.0)};
            unsigned _alarmClock = 0;
            sf::SoundBuffer _buffer;
            sf::Sound _sound;
        public:
            NightEndCutscene();
            NightEndCutscene(const NightEndCutscene&) = delete;
            NightEndCutscene& operator=(const NightEndCutscene&) = delete;
            void play();
            void reset();
            void update();
            void draw(sf::RenderTarget& target);
            CutsceneStatus getStatus() const;
    };

    class GameoverCutscene
    {
        private:
            std::vector<std::pair<std::string, std::string>> _paths =
            {
                {"../data/textures/gameover.png", "gameover"}
            };
            std::unordered_map<std::string, sf::Texture> _data;
            sf::Clock _timer;
            CutsceneStatus _status = CutsceneStatus::waiting;
            sf::Sprite _mainSprite;
            sf::RectangleShape _black{sf::Vector2f(100.0, 100.0)};
            unsigned _redColorValue = 255;
        public:
            GameoverCutscene();
            GameoverCutscene(const GameoverCutscene&) = delete;
            GameoverCutscene& operator=(const GameoverCutscene&) = delete;
            void play();
            void reset();
            void update();
            void draw(sf::RenderTarget& target);
            CutsceneStatus getStatus() const;
    };

    class MinigameEndCutscene
    {
        private:
            sf::Sound _glitch;
            sf::SoundBuffer _buffer;
            bool _isSoundPlayed = false;
            sf::Clock _timer;
            CutsceneStatus _status = CutsceneStatus::waiting;
            sf::RectangleShape _white{sf::Vector2f(1920, 1080)};
            sf::RectangleShape _blackUp{sf::Vector2f(1920, 1080)};
            sf::RectangleShape _blackDown{sf::Vector2f(1920, 1080)};
            sf::RectangleShape _blackRight{sf::Vector2f(1920, 1080)};
            sf::RectangleShape _blackLeft{sf::Vector2f(1920, 1080)};
        public:
            MinigameEndCutscene();
            MinigameEndCutscene(const MinigameEndCutscene&) = delete;
            MinigameEndCutscene& operator=(const MinigameEndCutscene&) = delete;
            void play();
            void reset();
            void update();
            void draw(sf::RenderTarget& target);
            CutsceneStatus getStatus() const;
    };
}

