#include "System.hpp"

unsigned FNAtF::readSave(const std::string& path)
{
    std::ifstream file(path);
    unsigned progress = 0;
    if (file) { file>>progress; }
    else { save(path, 0); }
    if (progress > 6)
    {
        progress = 0;
        save(path, 0);
    }
    return progress;
}
void FNAtF::save(const std::string& path, unsigned night)
{
    std::ofstream file(path, std::ios::trunc);
    if (file) { file<<night; }
    else { throw GameError("Failed to open save file."); }
}

FNAtF::GameError::GameError(const std::string& msg) : message(msg) {}
const char* FNAtF::GameError::what() const noexcept { return message.c_str(); }

FNAtF::TexturesContainer::TexturesContainer()
{
    for (const auto& path : _paths)
    {
        if (!_data[path.second].loadFromFile(path.first)) { throw GameError("Failed to open image file. File path: " + path.first); }
    }
}
const sf::Texture& FNAtF::TexturesContainer::getTexture(std::string name) const
{
    if (_data.count(name) != 0) { return _data.at(name); }
    throw GameError("Unable to get texture.");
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
void FNAtF::Button::setPosition(sf::Vector2f pos)
{
    _sprite.setPosition(pos);
}
bool FNAtF::Button::cursorStatus(const sf::Vector2f& mousePosition)
{
    if (_sprite.getGlobalBounds().contains(mousePosition)) { return true; }
    return false;
}

FNAtF::MenuBG::MenuBG(const sf::Texture& bg1, const sf::Texture& bg2, const sf::Texture& bg3)
{
    _data.push_back(bg1);
    _data.push_back(bg2);
    _data.push_back(bg3);
    _sprite0.setTexture(bg1);
    _sprite1.setTexture(bg2);
    _sprite1.setPosition(0, -1845);
    _black.setScale(1920, 1080);
    _black.setPosition(0, 0);
}
void FNAtF::MenuBG::update()
{
    if (_timer.getElapsedTime().asMilliseconds() >= menuBGMoveSpeed)
    {
        _sprite0.move(0, -1);
        _sprite1.move(0, -1);
        if (_activeSprite == 0 && _sprite0.getPosition().y <= -1845)
        {
            _alpha--;
            if (_alpha < 0) { _alpha = 0; }
            _sprite0.setColor(sf::Color(255, 255, 255, _alpha));
        }
        if (_activeSprite == 1 && _sprite1.getPosition().y <= -1845)
        {
            _alpha--;
            if (_alpha < 0) { _alpha = 0; }
            _sprite1.setColor(sf::Color(255, 255, 255, _alpha));
        }
        _timer.restart();
    }
    if (_sprite0.getPosition().y <= -3690)
    {
        ++_curBG %= 3;
        _sprite0.setPosition(0, 0);
        _activeSprite = 1;
        _sprite0.setTexture(_data[_curBG]);
        _alpha = 255;
        _sprite0.setColor(sf::Color(255, 255, 255, 255));
    }
    if (_sprite1.getPosition().y <= -3690)
    {
        ++_curBG %= 3;
        _sprite1.setPosition(0, 0);
        _activeSprite = 0;
        _sprite1.setTexture(_data[_curBG]);
        _alpha = 255;
        _sprite1.setColor(sf::Color(255, 255, 255, 255));
    }
    if (_randomTimer.getElapsedTime().asMilliseconds() >= _randomTime)
    {
        _black.setFillColor(sf::Color(0, 0, 0, 128));
        if (_randomTimer.getElapsedTime().asMilliseconds() >= _randomTime + 100)
        {
            _black.setFillColor(sf::Color(0, 0, 0, 0));
            _randomTimer.restart();
            _randomTime = std::rand() % 300 + 50;
        }
    }
}
void FNAtF::MenuBG::draw(sf::RenderTarget& target)
{
    if (_activeSprite == 0)
    {
        target.draw(_sprite1);
        target.draw(_sprite0);
    }
    else
    {
        target.draw(_sprite0);
        target.draw(_sprite1);
    }
    target.draw(_black);
}

FNAtF::Collision::Collision(sf::Vector2f leftTop, sf::Vector2f rightBot) : _leftTop(leftTop), _rightBot(rightBot) {}
FNAtF::Side FNAtF::Collision::checkCollision(sf::FloatRect getCharacterBounds) const
{
    auto characterLeftTopX = getCharacterBounds.left;
    auto characterLeftTopY = getCharacterBounds.top;
    auto characterRightBotX = getCharacterBounds.left + getCharacterBounds.width;
    auto characterRightBotY = getCharacterBounds.top + getCharacterBounds.height;
    if ((characterLeftTopX < _rightBot.x) && (characterRightBotX > _leftTop.x) && (characterLeftTopY < _rightBot.y) && (characterRightBotY > _leftTop.y))
    {
        auto overlapLeft = characterRightBotX - _leftTop.x;
        auto overlapRight = _rightBot.x - characterLeftTopX;
        auto overlapDown = characterRightBotY - _leftTop.y;
        auto overlapUp = _rightBot.y - characterLeftTopY;
        auto minimumOverlap = std::min({overlapLeft, overlapRight, overlapDown, overlapUp});
        if (minimumOverlap == overlapLeft) { return left; }
        else if (minimumOverlap == overlapRight) { return right; }
        else if (minimumOverlap == overlapUp) { return up; }
        else if (minimumOverlap == overlapDown) { return down; }
    }
    return none;
}