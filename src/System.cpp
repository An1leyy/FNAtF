#include "system.hpp"

FNAtF::TexturesContainer::TexturesContainer()
{
    for (const auto& path : _paths)
    {
        if (!_data[path.second].loadFromFile(path.first)) { exit(1); }
    }
}
const sf::Texture& FNAtF::TexturesContainer::getTexture(std::string name) const
{
    if (_data.count(name) != 0) { return _data.at(name); }
    exit(1);
}

FNAtF::Button::Button(const sf::Texture& mainTexture, const sf::Texture& inactiveTexture, const sf::Texture& pressTexture, sf::Vector2f pos)
: _mainTexture(mainTexture), _inactiveTexture(inactiveTexture), _pressTexture(pressTexture)
{
    _sprite.setTexture(_mainTexture);
    _sprite.setPosition(pos);
}
void FNAtF::Button::update(const sf::Vector2f& mousePosition, bool isMousePressed)
{
    if (_isActive)
    {
        if (_sprite.getGlobalBounds().contains(mousePosition) && isMousePressed)
        {
            _sprite.setTexture(_pressTexture);
            _status = press;
        }
        else
        {
            _sprite.setTexture(_mainTexture);
            _status = main;
        }
    }
    else
    {
        _sprite.setTexture(_inactiveTexture);
        _status = inactive;
    }
    
}
void FNAtF::Button::draw(sf::RenderTarget& target) const { target.draw(_sprite); }
FNAtF::status FNAtF::Button::getStatus() const { return _status; }
void FNAtF::Button::deReActivate() { _isActive = !_isActive; }
bool FNAtF::Button::cursorStatus(const sf::Vector2f& mousePosition)
{
    if (_sprite.getGlobalBounds().contains(mousePosition)) { return true; }
    return false;
}