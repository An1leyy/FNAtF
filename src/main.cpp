#include <SFML/Graphics.hpp>
#include <iostream>
#include <cstdlib>

//программа для проверки работы SFML

int main()
{
    std::cout << "Программа запущена!" << std::endl;
    std::cout << "Проверка SFML..." << std::endl;

    try {
        std::cout << "Пытаюсь создать окно..." << std::endl;
        sf::RenderWindow window(sf::VideoMode(1920, 1080), "FNAtF");
        
        if (!window.isOpen()) {
            std::cout << "Окно не открылось!" << std::endl;
            return 1;
        }
        
        std::cout << "Окно создано успешно!" << std::endl;
        std::cout << "Размер окна: " << window.getSize().x << "x" << window.getSize().y << std::endl;

        while (window.isOpen()) {
            sf::Event event;
            while (window.pollEvent(event)) {
                if (event.type == sf::Event::Closed) {
                    std::cout << "Окно закрыто" << std::endl;
                    window.close();
                }
            }
            
            window.clear(sf::Color::Blue);
            window.display();
        }
        
    } catch (const std::exception& e) {
        std::cout << "Ошибка: " << e.what() << std::endl;
    }
    
    std::cout << "Программа завершена" << std::endl;
    return 0;
}