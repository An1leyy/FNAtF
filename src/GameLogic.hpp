#pragma once
#include "Constants.hpp"
#include "System.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <functional>

namespace FNAtF
{
    enum Rooms
    {
        room1 = 1,
        room2,
        room3,
        room4,
        room5,
        room6,
        hall1,
        hall2,
        office
    };

    bool isMouseInRectangle(const sf::Vector2f& mousePos, const sf::Vector2f& topLeft, const sf::Vector2f& bottomRight);

    class NightClock
    {
        private:
            std::vector<sf::Texture> _data;
            sf::Clock _timer;
            bool _status = false;
            sf::Sprite _monitorSprite;
            sf::Sprite _officeSprite;
            unsigned _curHour = 0;
        public:
            NightClock(const sf::Texture& am12, const sf::Texture& am1, const sf::Texture& am2, const sf::Texture& am3, const sf::Texture& am4, const sf::Texture& am5);
            void start();
            bool getStatus() const;
            unsigned getHour() const;
            void draw(bool isMonitorUp, sf::RenderTarget& target);
            void restart();
    };

    class Jumpscare
    {
        private:
            std::vector<sf::Texture> _data;
            sf::Sprite _sprite;
            sf::RectangleShape _black{sf::Vector2f(100.0, 100.0)};
            sf::Clock _timer;
            CutsceneStatus _status = CutsceneStatus::waiting;
            bool _isAttack = false;
            unsigned _curFrame = 0;
            sf::SoundBuffer _buffer;
            sf::Sound _sound;
            bool _isSoundPlayed = false;
        public:
            Jumpscare(const std::string& imagesPath, const std::string& soundPath);
            void play();
            void reset();
            void update();
            void draw(sf::RenderTarget& target);
            CutsceneStatus getStatus() const;
    };

    class Camera
    {
        private:
            const sf::Texture& _cam;
            const sf::Texture& _camA;
            const sf::Texture& _camS;
            const sf::Texture& _camB;
            const sf::Texture& _camAS;
            const sf::Texture& _camAB;
            const sf::Texture& _camSB;
            const sf::Texture& _camASB;
            const sf::Texture& _camC;
            const sf::Texture& _camAC;
            Cam _curCam = cam;
            bool _isWorking = true;
            WaitTimer WT;
        public:
            Camera(const sf::Texture& cam, const sf::Texture& camA, const sf::Texture& camS, const sf::Texture& camB, const sf::Texture& camAS, const sf::Texture& camAB,
            const sf::Texture& camSB, const sf::Texture& camASB, const sf::Texture& camC, const sf::Texture& camAC);
            const sf::Texture& getTexture();
            bool isWorking();
            void removeAlarm();
            void breakCam();
            void switchAlarm();
            void addSnowman();
            void addBear();
            void addCat();
            void removeSnowman();
            void removeBear();
            void removeCat();
            void reset();
    };

    class Monitor
    {
        private:
            std::vector<std::pair<std::string, std::string>> _paths =
            {
                {"../data/textures/monitor0.png", "monitor1"},
                {"../data/textures/monitor1.png", "monitor2"},
                {"../data/textures/monitor2.png", "monitor3"},
                {"../data/textures/monitor3.png", "monitor4"},
                {"../data/textures/monitor4.png", "monitor5"},
                {"../data/textures/connectionlost.png", "connection"},
                {"../data/textures/cameraui1.png", "ui1"},
                {"../data/textures/cameraui2.png", "ui2"},
                {"../data/textures/cameraeffect.png", "effect"},
                {"../data/textures/c1.png", "c1"},
                {"../data/textures/c2.png", "c2"},
                {"../data/textures/c3.png", "c3"},
                {"../data/textures/c4.png", "c4"},
                {"../data/textures/c5.png", "c5"},
                {"../data/textures/c6.png", "c6"},
                {"../data/textures/map2.png", "map"},
                {"../data/textures/noise1.png", "noise0"},
                {"../data/textures/noise2.png", "noise1"},
                {"../data/textures/noise3.png", "noise2"},
                {"../data/textures/noise4.png", "noise3"},
                {"../data/textures/noise5.png", "noise4"},
                {"../data/textures/noise6.png", "noise5"},
                {"../data/textures/noise7.png", "noise6"},
                {"../data/textures/noise8.png", "noise7"},
                {"../data/textures/rec.png", "rec"},
                {"../data/textures/night1.png", "night1"},
                {"../data/textures/night2.png", "night2"},
                {"../data/textures/night3.png", "night3"},
                {"../data/textures/night4.png", "night4"},
                {"../data/textures/night5.png", "night5"},
                {"../data/textures/cameraeffect.png", "line"},
                {"../data/textures/consistent.png", "consistent"},
                {"../data/textures/lower.png", "lower"},
                {"../data/textures/lowering1.png", "lowering1"},
                {"../data/textures/lowering2.png", "lowering2"},
                {"../data/textures/lowering3.png", "lowering3"}
            };
            std::unordered_map<std::string, sf::Texture> _data;
            std::vector<std::reference_wrapper<Camera>> _cams;
            sf::Sprite _sprite;
            sf::Sprite _ui1;
            sf::Sprite _ui2;
            sf::Sprite _camInfo;
            sf::Sprite _map;
            sf::Sprite _noise;
            sf::Sprite _rec;
            sf::Sprite _night;
            sf::Sprite _line;
            sf::Sprite _fixButton;
            sf::Clock _timer;
            sf::Clock _noiseTimer;
            sf::Clock _recTimer;
            sf::Clock _fixTimer;
            bool _timerStatus = false;
            bool _isUp = false;
            bool _prevStatus = false;
            bool _isAlarmFixing = false;
            unsigned _fixingFrame = 0;
            unsigned _curCam = 1;
            unsigned _curNoise = 0;
            unsigned _monitorAnim = 0;
            unsigned _brokenCam = 0;
            WaitTimer WT;
            sf::SoundBuffer _buffer;
            sf::Sound _monitorSound;
        public:
            Monitor();
            Monitor(const Monitor&) = delete;
            Monitor& operator=(const Monitor&) = delete;
            void addCam(Camera& cam);
            void draw(sf::RenderTarget& target, unsigned currentNight);
            void use();
            void switchCam(unsigned num);
            void update(sf::Vector2f mousePositon, bool isMousePressed);
            bool getStatus() const;
            void breakCam(unsigned cam);
            bool isAlarmFixing() const;
            std::reference_wrapper<Camera> getCam(unsigned num) const;
            void playSound();
            void reset();
    };

    class Office
    {
        private:
            std::vector<std::pair<std::string, std::string>> _paths =
            {
                {"../data/renders/office0.png", "office0"},
                {"../data/renders/office0bear.png", "office0bear"},
                {"../data/renders/office0snowman.png", "office0snowman"},
                {"../data/renders/office0light.png", "office0light"},
                {"../data/renders/office1.png", "office1"},
                {"../data/renders/office2.png", "office2"},
                {"../data/renders/office3.png", "office3"},
                {"../data/renders/office4.png", "office4"},
                {"../data/renders/office5ventclosed1.png", "office5ventclosed0"},
                {"../data/renders/office5ventclosed2.png", "office5ventclosed1"},
                {"../data/renders/office5ventclosed3.png", "office5ventclosed2"},
                {"../data/renders/office5ventclosed4.png", "office5ventclosed3"},
                {"../data/renders/office5ventclosed5.png", "office5ventclosed4"},
                {"../data/renders/office5ventopened1.png", "office5ventopened4"},
                {"../data/renders/office5ventopened2.png", "office5ventopened3"},
                {"../data/renders/office5ventopened3.png", "office5ventopened2"},
                {"../data/renders/office5ventopened4.png", "office5ventopened1"},
                {"../data/renders/office5ventopened5.png", "office5ventopened0"},
                {"../data/renders/office5ventopened5light.png", "office5ventopened0light"},
                {"../data/renders/office6.png", "office6"},
                {"../data/renders/office7.png", "office7"},
                {"../data/renders/office8.png", "office8"},
                {"../data/renders/office9.png", "office9"},
                {"../data/renders/office10ventclosed1.png", "office10ventclosed0"},
                {"../data/renders/office10ventclosed2.png", "office10ventclosed1"},
                {"../data/renders/office10ventclosed3.png", "office10ventclosed2"},
                {"../data/renders/office10ventclosed4.png", "office10ventclosed3"},
                {"../data/renders/office10ventclosed5.png", "office10ventclosed4"},
                {"../data/renders/office10ventopened1.png", "office10ventopened4"},
                {"../data/renders/office10ventopened2.png", "office10ventopened3"},
                {"../data/renders/office10ventopened3.png", "office10ventopened2"},
                {"../data/renders/office10ventopened4.png", "office10ventopened1"},
                {"../data/renders/office10ventopened5.png", "office10ventopened0"},
                {"../data/renders/office10ventopened5light.png", "office10ventopened0light"},
                {"../data/renders/office11.png", "office11"},
                {"../data/renders/office12.png", "office12"},
                {"../data/renders/office13.png", "office13"},
                {"../data/renders/office14.png", "office14"},
                {"../data/renders/office15ventclosed1.png", "office15ventclosed0"},
                {"../data/renders/office15ventclosed2.png", "office15ventclosed1"},
                {"../data/renders/office15ventclosed3.png", "office15ventclosed2"},
                {"../data/renders/office15ventclosed4.png", "office15ventclosed3"},
                {"../data/renders/office15ventclosed5.png", "office15ventclosed4"},
                {"../data/renders/office15ventopened1.png", "office15ventopened4"},
                {"../data/renders/office15ventopened2.png", "office15ventopened3"},
                {"../data/renders/office15ventopened3.png", "office15ventopened2"},
                {"../data/renders/office15ventopened4.png", "office15ventopened1"},
                {"../data/renders/office15ventopened5.png", "office15ventopened0"},
                {"../data/renders/office15ventopened5light.png", "office15ventopened0light"},
                {"../data/renders/office16.png", "office16"},
                {"../data/renders/office17.png", "office17"},
                {"../data/renders/office18.png", "office18"},
                {"../data/renders/office19.png", "office19"},
            };
            std::unordered_map<std::string, sf::Texture> _data;
            sf::Clock _timer;
            bool _timerStatus = false;
            bool _isAvailableToRotate = true;
            sf::Sprite _sprite;
            Side _side;
            unsigned _view = 0;
            WaitTimer WT;
            unsigned _vent1 = 0;
            bool _vent1Status = false;
            unsigned _vent2 = 0;
            bool _vent2Status = false;
            unsigned _vent3 = 0;
            bool _vent3Status = false;
            sf::Clock _ventClock;
            WaitTimer _windowWT;
            bool _snowman = false;
            bool _bear = false;
            bool _cat = false;
            bool _isWindowBroken = false;
            bool _isBotAttacking = false;
            bool _snowmanAttack = false;
            bool _bearAttack = false;
            bool _catAttack = false;
            bool _cat1Attack = false;
            bool _cat2Attack = false;
            unsigned _attackedVent;
            sf::Clock _attackTimer;
            sf::SoundBuffer _crawlingBuffer;
            sf::SoundBuffer _flashlightBuffer;
            sf::SoundBuffer _ventKnockBuffer;
            sf::Sound _ventCrawlingSound;
            sf::Sound _flashlightSound;
            sf::Sound _ventKnockSound;
            bool _flashlight = true;
            unsigned _bearVentClicks = 0;
            std::reference_wrapper<Jumpscare> _snowmanJumpscare;
            std::reference_wrapper<Jumpscare> _bearJumpscare;
            std::reference_wrapper<Jumpscare> _catJumpscare;
            std::reference_wrapper<Monitor> _monitor;
        public:
            Office(Jumpscare& snowmanJumpscare, Jumpscare& bearJumpscare, Jumpscare& catJumpscare, Monitor& monitor);
            Office(const Office&) = delete;
            Office& operator=(const Office&) = delete;
            void update(bool isLeftPressed, bool isRightPressed, bool isAPressed, bool isDPressed, const sf::Vector2f& mousePosition, bool isMousePressed,  bool monitorStatus);
            void setView(unsigned view);
            void left();
            void right();
            void draw(sf::RenderTarget& target);
            void drawVent(unsigned view);
            void breakWindow();
            bool addSnowman();
            void removeSnowman();
            bool addBear();
            void removeBear();
            bool addCat();
            void removeCat();
            bool snowmanAttack(unsigned vent);
            bool bearAttack(unsigned vent);
            bool catAttack(unsigned vent);
            void reset();
    };

    class BreakingCams
    {
        private:
            std::vector<unsigned> _cams = {2, 3, 4, 5};
            unsigned _brokenCam = 0;
            WaitTimer WT;
            WaitTimer _sirenTimer;
            bool _isSirenSoundPlaying = false;
            std::reference_wrapper<Monitor> _monitor;
            sf::SoundBuffer _buffer;
            sf::Sound _sound;
            sf::Sprite _sprite;
            sf::Texture _alertTexture;
            bool _showAlert = false;
        public:
            BreakingCams(Monitor& monitor);
            BreakingCams(const BreakingCams&) = delete;
            BreakingCams& operator=(const BreakingCams&) = delete;
            void update();
            void draw(sf::RenderTarget& target);
            void fixCam(unsigned cam);
            bool isGameEnd();
            void reset();
    };

    class MinigameCharacter
    {
        private:
            std::vector<std::pair<std::string, std::string>> _paths =
            {
                {"../data/textures/character2.png", "up"},
                {"../data/textures/character2sprite1.png", "up"},
                {"../data/textures/character2sprite2.png", "up"},
                {"../data/textures/character1.png", "down"},
                {"../data/textures/character1sprite1.png", "down"},
                {"../data/textures/character1sprite2.png", "down"},
                {"../data/textures/character3.png", "left"},
                {"../data/textures/character3sprite1.png", "left"},
                {"../data/textures/character3sprite2.png", "left"},
                {"../data/textures/character4.png", "right"},
                {"../data/textures/character4sprite1.png", "right"},
                {"../data/textures/character4sprite2.png", "right"}
            };
            sf::Clock _timer;
            sf::Clock _spriteTimer;
            sf::Sprite _sprite;
            std::vector<sf::Texture> _upTexture;
            std::vector<sf::Texture> _downTexture;
            std::vector<sf::Texture> _leftTexture;
            std::vector<sf::Texture> _rightTexture;
            unsigned _curSprite = 0;
            Side _curCharacterSide = down;
        public:
            MinigameCharacter();
            MinigameCharacter(const MinigameCharacter&) = delete;
            MinigameCharacter& operator=(const MinigameCharacter&) = delete;
            sf::FloatRect getCharacterBounds() const;
            void update(bool isWPressed, bool isSPressed, bool isAPressed, bool isDPressed);
            void draw(sf::RenderTarget& target);
            void stop(Side stopSide);
            void reset();
    };

    class MinigameLocation
    {
        private:
            std::reference_wrapper<MinigameEndCutscene> _MGEnd;
            Rooms _position;
            unsigned _night;
            sf::Sprite _sprite;
            sf::Texture _room1;
            sf::Texture _room2;
            sf::Texture _room3;
            sf::Texture _room4;
            sf::Texture _room5;
            sf::Texture _room6;
            sf::Texture _hall1;
            sf::Texture _hall2;
            sf::Texture _office;
            sf::Sprite _catSprite;
            sf::Texture _cat1;
            sf::Texture _cat2;
            sf::Sprite _snowmanSprite;
            sf::Sprite _bunnySprite;
            sf::Sprite _bearSprite;
            sf::Texture _snowman;
            sf::Texture _bunny;
            sf::Texture _bear;
            sf::Sprite _keySprite;
            sf::Texture _key;
            bool _isKeyActive = false;
            sf::Sprite _doorSprite;
            sf::Texture _door;
            bool _isDoorActive = false;
            WaitTimer WT1;
            bool _MG1End = false;
            bool _isBlocked = false;
            std::vector<std::pair<std::string, std::string>> _paths =
            {
                {"../data/textures/mgr1.png", "room1"},
                {"../data/textures/mgr2.png", "room2"},
                {"../data/textures/mgr3.png", "room3"},
                {"../data/textures/mgr4.png", "room4"},
                {"../data/textures/mgr5.png", "room5"},
                {"../data/textures/mgr6.png", "room6"},
                {"../data/textures/mgh1.png", "hall1"},
                {"../data/textures/mgh2.png", "hall2"},
                {"../data/textures/mgof.png", "office"},
                {"../data/textures/cat1.png", "cat1"},
                {"../data/textures/cat2.png", "cat2"},
                {"../data/textures/snowmansprite.png", "snowman"},
                {"../data/textures/bunnysprite.png", "bunny"},
                {"../data/textures/bearsprite.png", "bear"},
                {"../data/textures/key.png", "key"},
                {"../data/textures/door.png", "door"}
            };
            std::unordered_map<Rooms, std::vector<Collision>> _collisionsData =
            {
                {room1, {Collision({384, 0}, {1919, 59}), Collision({1792, 0}, {1919, 1079}), Collision({384, 0}, {511, 539}),
                Collision({384, 480}, {1479, 539}), Collision({837, 540}, {961, 1079}), Collision({837, 1020}, {1151, 1100}),
                Collision({1536, 1020}, {1919, 1100}), Collision({814, 58}, {1308, 190}), Collision({1652, 851}, {1776, 1004}),
                Collision({1646, 83}, {1770, 237}), Collision({962, 646}, {1092, 836})}},
                {room2, {Collision({0, 0}, {1919, 59}), Collision({0, 0}, {127, 1100}), Collision({1792, 0}, {1919, 1100}),
                Collision({784, 274}, {1791, 320}), Collision({0, 347}, {333, 875}), Collision({1484, 321}, {1791, 831})}},
                {room3, {Collision({0, -100}, {1151, 59}), Collision({1536, 0}, {1919, 59}), Collision({0, -100}, {127, 1079}),
                Collision({1792, 780}, {2000, 1079}), Collision({1195, 1020}, {1919, 1100}), Collision({0, 1020}, {724, 1100}),
                Collision({1792, 0}, {2000, 299}), Collision({867, 60}, {1051, 164})}},
                {room4, {Collision({-100, -100}, {127, 299}), Collision({1792, -100}, {1919, 1079}), Collision({-100, 780}, {127, 1079}),
                Collision({0, 1020}, {1919, 1079}), Collision({1619, 59}, {1919, 885}), Collision({431, 287}, {1426, 430}),
                Collision({431, 647}, {1426, 790})}},
                {room5, {Collision({0, 0}, {127, 1100}), Collision({1195, 1020}, {1919, 1100}), Collision({0, 1020}, {724, 1100}),
                Collision({0, -100}, {724, 59}), Collision({1195, -100}, {1919, 59}), Collision({1792, 780}, {2000, 1079}),
                Collision({1792, 0}, {2000, 299}), Collision({128, 60}, {598, 201}), Collision({1270, 60}, {1791, 201}),
                Collision({128, 491}, {1069, 681})}},
                {room6, {Collision({1195, 1020}, {1919, 1100}), Collision({0, 1020}, {724, 1100}), Collision({1792, 0}, {1919, 1100}),
                Collision({0, 0}, {1919, 59}), Collision({-100, -100}, {127, 299}), Collision({-100, 780}, {127, 1079})}},
                {hall1, {Collision({374, 0}, {511, 1079}), Collision({374, -100}, {724, 59}), Collision({1195, -100}, {1919, 59}),
                Collision({374, 1020}, {1919, 1079}), Collision({1792, 780}, {2000, 1079}), Collision({1792, 0}, {2000, 299}),
                Collision({1491, 60}, {1791, 238}), Collision({921, 921}, {1438, 1019})}},
                {hall2, {Collision({0, -100}, {724, 59}), Collision({-100, -100}, {127, 299}), Collision({-100, 780}, {127, 1079}),
                Collision({0, 1020}, {1545, 1080}), Collision({1195, -100}, {1545, 59}), Collision({1408, 0}, {1545, 1079}),
                Collision({1253, 372}, {1407, 1019})}},
                {office, {Collision({1792, 780}, {2000, 1079}), Collision({1792, 0}, {2000, 299}), Collision({-100, -100}, {127, 299}),
                Collision({-100, 780}, {127, 1079}), Collision({0, 0}, {1919, 59}), Collision({0, 1020}, {1919, 1079}),
                Collision({640, 60}, {1279, 215})}}
            };
            std::vector<Collision> _blockCollisions =
            {
                Collision({0, -100}, {1920, 0}),
                Collision({-100, 0}, {0, 1080}),
                Collision({1920, 0}, {2000, 1080}),
                Collision({0, 1080}, {1920, 1100})
            };
            Collision _keyCollision{{640, 212}, {1279, 331}};
            Collision _doorCollision{{1152, 0}, {1535, 59}};
            Collision _doorOpenCollision{{1152, 0}, {1535, 109}};
        public:
            MinigameLocation(MinigameEndCutscene& MGEnd);
            MinigameLocation(const MinigameLocation&) = delete;
            MinigameLocation& operator=(const MinigameLocation&) = delete;
            void updateNight(unsigned night);
            void right();
            void left();
            void up();
            void down();
            void block();
            void unblock();
            void update(MinigameCharacter& character);
            void draw(sf::RenderTarget& target) const;
            void reset();
    };
}
