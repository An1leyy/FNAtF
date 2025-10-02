#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <unordered_map>

namespace FNAtF
{
    enum Move
    {
        right,
        left,
        up,
        down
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
                {"../data/renders/office5ventclosed1.png", "office5ventclosed1"},
                {"../data/renders/office5ventclosed2.png", "office5ventclosed2"},
                {"../data/renders/office5ventclosed3.png", "office5ventclosed3"},
                {"../data/renders/office5ventclosed4.png", "office5ventclosed4"},
                {"../data/renders/office5ventclosed5.png", "office5ventclosed5"},
                {"../data/renders/office5ventopened1.png", "office5ventopened1"},
                {"../data/renders/office5ventopened2.png", "office5ventopened2"},
                {"../data/renders/office5ventopened3.png", "office5ventopened3"},
                {"../data/renders/office5ventopened4.png", "office5ventopened4"},
                {"../data/renders/office5ventopened5.png", "office5"},
                {"../data/renders/office5ventopened5light.png", "office5ventopened5light"},
                {"../data/renders/office6.png", "office6"},
                {"../data/renders/office7.png", "office7"},
                {"../data/renders/office8.png", "office8"},
                {"../data/renders/office9.png", "office9"},
                {"../data/renders/office10ventclosed1.png", "office10ventclosed1"},
                {"../data/renders/office10ventclosed2.png", "office10ventclosed2"},
                {"../data/renders/office10ventclosed3.png", "office10ventclosed3"},
                {"../data/renders/office10ventclosed4.png", "office10ventclosed4"},
                {"../data/renders/office10ventclosed5.png", "office10ventclosed5"},
                {"../data/renders/office10ventopened1.png", "office10ventopened1"},
                {"../data/renders/office10ventopened2.png", "office10ventopened2"},
                {"../data/renders/office10ventopened3.png", "office10ventopened3"},
                {"../data/renders/office10ventopened4.png", "office10ventopened4"},
                {"../data/renders/office10ventopened5.png", "office10"},
                {"../data/renders/office10ventopened5light.png", "office10ventopened5light"},
                {"../data/renders/office11.png", "office11"},
                {"../data/renders/office12.png", "office12"},
                {"../data/renders/office13.png", "office13"},
                {"../data/renders/office14.png", "office14"},
                {"../data/renders/office15ventclosed1.png", "office15ventclosed1"},
                {"../data/renders/office15ventclosed2.png", "office15ventclosed2"},
                {"../data/renders/office15ventclosed3.png", "office15ventclosed3"},
                {"../data/renders/office15ventclosed4.png", "office15ventclosed4"},
                {"../data/renders/office15ventclosed5.png", "office15ventclosed5"},
                {"../data/renders/office15ventopened1.png", "office15ventopened1"},
                {"../data/renders/office15ventopened2.png", "office15ventopened2"},
                {"../data/renders/office15ventopened3.png", "office15ventopened3"},
                {"../data/renders/office15ventopened4.png", "office15ventopened4"},
                {"../data/renders/office15ventopened5.png", "office15"},
                {"../data/renders/office15ventopened5light.png", "office15ventopened5light"},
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
            Move _side;
            unsigned _view;
            WaitTimer WT;
        public:
            Office();
            void update(bool isLeftPressed, bool isRightPressed, bool isAPressed, bool isDPressed);
            void setView(unsigned view);
            void left();
            void right();
            void draw(sf::RenderTarget& target);
    };

    class Camera
    {
        private:
            const sf::Texture& _cam;
            const sf::Texture& _camS;
            const sf::Texture& _camB;
            const sf::Texture& _camAS;
            const sf::Texture& _camAB;
            const sf::Texture& _camSB;
            const sf::Texture& _camASB;
        public:
            Camera(const sf::Texture& cam, const sf::Texture& camS, const sf::Texture& camB, const sf::Texture& camAS, const sf::Texture& camAB,
            const sf::Texture& camSB, const sf::Texture& camASB);
            const sf::Texture& getTexture();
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
                {"../data/textures/map2.png", "map"}
            };
            std::unordered_map<std::string, sf::Texture> _data;
            std::vector<Camera*> _cams;
            sf::Sprite _sprite;
            sf::Sprite _ui1;
            sf::Sprite _ui2;
            sf::Sprite _camInfo;
            sf::Sprite _map;
            sf::Clock _timer;
            bool _timerStatus = false;
            bool _isUp = false;
            bool _prevStatus = false;
            unsigned _curCam = 1;
            unsigned _monitorAnim = 0;
        public:
            Monitor();
            void addCam(Camera* cam);
            void draw(sf::RenderTarget& target);
            void use();
            void switchCam(unsigned num);
            void update();
            bool getStatus() const;
    };
}
