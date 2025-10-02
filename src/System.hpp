#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <unordered_map>

namespace FNAtF
{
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
                {"../data/renders/cam1.png", "cam1"},
                {"../data/renders/cam1snowman.png", "cam1snowman"},
                {"../data/renders/cam1bear.png", "cam1bear"},
                {"../data/renders/cam1snowmanbear.png", "cam1snowmanbear"}
            };
            std::unordered_map<std::string, sf::Texture> _data;
        public:
            TexturesContainer();
            const sf::Texture& getTexture(std::string name) const;
    };

    enum status
    {
        main,
        cursor,
        press
    };

    class Button
    {
        private:
            sf::Texture _mainTexture;
            sf::Texture _cursorTexture;
            sf::Texture _pressTexture;
            sf::Sprite _sprite;
            status _status = main;
        public:
            Button(const sf::Texture& mainTexture, const sf::Texture& cursorTexture, const sf::Texture& pressTexture, sf::Vector2f pos);
            void update(const sf::Vector2f& mousePosition, bool isMousePressed);
            void draw(sf::RenderTarget& target) const;
            status getStatus() const;
    };
}
