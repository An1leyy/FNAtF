#include <iostream>
#include <string>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>
#include "System.hpp"
#include "Game.hpp"

enum Position
{
    menu,
    night,
    minigame
};

int main()
{
    sf::RenderWindow window(sf::VideoMode(1920, 1080), "FNAtF");
    sf::Image icon;
    if (icon.loadFromFile("../assets/icon.png")) { window.setIcon(icon.getSize().x, icon.getSize().y, icon.getPixelsPtr()); }
    window.clear(sf::Color::Black);
    window.display(); 

    window.setFramerateLimit(60);

    FNAtF::TexturesContainer textures;
    Position inGamePosition = menu;

    sf::Clock menuTimer;

    sf::Sprite menuBackground;
    menuBackground.setPosition(0, 0);
    sf::Sprite menuLogo(textures.getTexture("menuLogo"));
    menuLogo.setPosition(20, 25);
    sf::Sprite menuCredits(textures.getTexture("menuCredits"));
    menuCredits.setPosition(1599, 1002);
    sf::Sprite menuArrow(textures.getTexture("menuArrow"));

    // Создание кнопок
    FNAtF::Button newGameButton(textures.getTexture("newGame"), textures.getTexture("newGame"), textures.getTexture("newGame"), {220, 674});
    FNAtF::Button continueButton(textures.getTexture("continue"), textures.getTexture("continue"), textures.getTexture("continue"), {220, 760});
    FNAtF::Button quitButton(textures.getTexture("quit"), textures.getTexture("quit"), textures.getTexture("quit"), {220, 846});

    //Создание офиса
    FNAtF::Office office;

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            //Обработка кнопок в меню
            if (quitButton.getStatus() == FNAtF::status::press && event.type == sf::Event::MouseButtonReleased)
            {
                window.close();
                break;
            }
            if (newGameButton.getStatus() == FNAtF::status::press && event.type == sf::Event::MouseButtonReleased)
            {
                inGamePosition = night;
                break;
            }
            
            //Обработка остального
            switch (event.type)
            {
                case sf::Event::Closed:
                    window.close();
                    break;
                case sf::Event::KeyPressed:
                    switch (event.key.code)
                    {
                        case sf::Keyboard::Escape:
                            window.close();
                            break;
                    }
                    break;
            }
        }
        //Получение информации о мыши
        sf::Vector2f mousePositon = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        bool isMousePressed = sf::Mouse::isButtonPressed(sf::Mouse::Left);

        //Обработка нажатий в офисе
        bool APressed = sf::Keyboard::isKeyPressed(sf::Keyboard::A);
        bool DPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::D);
        bool RightPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Right);
        bool LeftPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Left);

        window.clear(sf::Color::Black);

        switch (inGamePosition)
        {
            case menu:
                // Меню
                {
                    sf::Time menuTime = menuTimer.getElapsedTime();
                    menuBackground.setTexture(textures.getTexture("menuBg1"));
                    window.draw(menuBackground);
                    if (menuTime.asMilliseconds() >= 10)
                    {
                        menuBackground.move(0, -1);
                        menuTimer.restart();
                    }
                    window.draw(menuLogo);
                    window.draw(menuCredits);
                    newGameButton.update(mousePositon, isMousePressed);
                    continueButton.update(mousePositon, isMousePressed);
                    quitButton.update(mousePositon, isMousePressed);
                    if (newGameButton.getStatus() == FNAtF::status::cursor)
                    {
                        menuArrow.setPosition(105, 685);
                        window.draw(menuArrow);
                    }
                    if (continueButton.getStatus() == FNAtF::status::cursor)
                    {
                        menuArrow.setPosition(105, 771);
                        window.draw(menuArrow);
                    }
                    if (quitButton.getStatus() == FNAtF::status::cursor)
                    {
                        menuArrow.setPosition(105, 857);
                        window.draw(menuArrow);
                    }
                    newGameButton.draw(window);
                    continueButton.draw(window);
                    quitButton.draw(window);
                }
                break;
            case night:
                office.update(LeftPressed, RightPressed, APressed, DPressed);
                office.draw(window);
                break;
            case minigame:
                
                break;
        }

        window.display();
    }
    return 0;
}