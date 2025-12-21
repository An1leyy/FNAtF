#include "System.hpp"

void FNAtF::WaitTimer::wait(unsigned time)
{
    if (!_waitTimerStatus)
    {
        _waitTimer.restart();
        _waitTimerStatus = true;
        _waitTo = time;
    }
}
bool FNAtF::WaitTimer::status()
{
    if (_waitTimer.getElapsedTime().asMilliseconds() >= _waitTo) { return _waitTimerStatus = false; }
    return true;
}
void FNAtF::WaitTimer::reset()
{
    _waitTimerStatus = false;
    _waitTo = 0;
    _waitTimer.restart();
}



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
FNAtF::Status FNAtF::Button::getStatus() const { return _status; }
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
void FNAtF::MenuBG::reset()
{
    _curBG = 0;
    _timer.restart();
    _activeSprite = 0;
    _alpha = 255;
    _randomTimer.restart();
    _randomTime = 1000;
    _sprite0.setPosition(0, 0);
    _sprite0.setTexture(_data[0]);
    _sprite1.setTexture(_data[1]);
    _sprite1.setPosition(0, -1845);
    _sprite0.setColor(sf::Color(255, 255, 255, 255));
    _sprite1.setColor(sf::Color(255, 255, 255, 0));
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



FNAtF::NightStartCutscene::NightStartCutscene()
{
    for (const auto& path : _paths)
    {
        if (!_data[path.second].loadFromFile(path.first)) { throw GameError("Failed to open image file. File path:" + path.first); }
    }
    _black.setScale(1920, 1080);
    _black.setPosition(0, 0);
    _black.setFillColor(sf::Color(0, 0, 0, 0));
}
void FNAtF::NightStartCutscene::play(unsigned currentNight)
{
    if (_status == FNAtF::CutsceneStatus::waiting)
    {
        _status = FNAtF::CutsceneStatus::playing;
        _timer.restart();
        _currentNight = currentNight;
        if (_currentNight == 0)
        {
            _mainSprite.setTexture(_data["newspaper"]);
            _newspaperStatus = true;
            _black.setFillColor(sf::Color(0, 0, 0, _blackTransparency));
            _blackTransparency = 255;
        }
        else
        {
            _blackTransparency = 0;
            if (_currentNight == 6) { _currentNight = 5; }
            _mainSprite.setTexture(_data["night" + std::to_string(_currentNight) + "screen"]);
        }
    }
}
void FNAtF::NightStartCutscene::reset()
{
    _timer.restart();
    _nightScreenStatus = true;
    _black.setFillColor(sf::Color(0, 0, 0, 0));
    _blackTransparency = 255;
    _status = FNAtF::CutsceneStatus::waiting;
}
void FNAtF::NightStartCutscene::update()
{
    if (_status == FNAtF::CutsceneStatus::playing)
    {
        if (_currentNight == 0)
        {
            if (_timer.getElapsedTime().asMilliseconds() >= NightStartCutsceneDarkeningSpeed && _blackTransparency > 0 && _newspaperStatus)
            {
                _blackTransparency--;
                _black.setFillColor(sf::Color(0, 0, 0, _blackTransparency));
                _timer.restart();
            }
            if (_blackTransparency == 0 && _newspaperStatus && _timer.getElapsedTime().asMilliseconds() >= NightStartCutsceneNewspaperTime)
            {
                _newspaperStatus = false;
                _timer.restart();
            }
            if (_timer.getElapsedTime().asMilliseconds() >= NightStartCutsceneDarkeningSpeed && _blackTransparency < 255 && !_newspaperStatus)
            {
                _blackTransparency++;
                _black.setFillColor(sf::Color(0, 0, 0, _blackTransparency));
                _timer.restart();_timer.restart();
            }
            if (_blackTransparency == 255 && !_newspaperStatus)
            {
                _currentNight = 1;
                _mainSprite.setTexture(_data["night1screen"]);
                _timer.restart();
                sf::sleep(sf::milliseconds(1000));
                _black.setFillColor(sf::Color(0, 0, 0, 0));
                _blackTransparency = 0;
            }
        }
        else
        {
            if (_timer.getElapsedTime().asMilliseconds() >= NightScreenOnScreenTime && _nightScreenStatus)
            {
                _nightScreenStatus = false;
                _timer.restart();
            }
            if (_timer.getElapsedTime().asMilliseconds() >= NightStartCutsceneDarkeningSpeed && _blackTransparency < 255 && !_nightScreenStatus)
            {
                _blackTransparency++;
                _black.setFillColor(sf::Color(0, 0, 0, _blackTransparency));
                _timer.restart();
            }
            if (_blackTransparency == 255 && !_nightScreenStatus)
            {
                _status = CutsceneStatus::end;
                sf::sleep(sf::milliseconds(1000));
            }
        }
    }
}
void FNAtF::NightStartCutscene::draw(sf::RenderTarget& target)
{
    if (_status == FNAtF::CutsceneStatus::playing)
    {
        target.draw(_mainSprite);
        target.draw(_black);
    }
}
FNAtF::CutsceneStatus FNAtF::NightStartCutscene::getStatus() const { return _status; }



FNAtF::NightEndCutscene::NightEndCutscene()
{
    for (const auto& path : _paths)
    {
        if (!_data[path.second].loadFromFile(path.first)) { throw GameError("Failed to open image file. File path:" + path.first); }
    }
    if (!_buffer.loadFromFile("../data/sounds/clockalarm.ogg")) { throw GameError("Failed to open sound file. File path: ../data/sounds/clockalarm.ogg"); }
    _sound.setBuffer(_buffer);
    _sound.setVolume(100 * soundVolume);
    _mainSprite.setTexture(_data["6am"]);
    _black.setScale(1920, 1080);
    _black.setPosition(0, 0);
    _black.setFillColor(sf::Color(0, 0, 0, 255));
    _mainSprite.setColor(sf::Color(0, 0, 0, 0));
}
void FNAtF::NightEndCutscene::play()
{
    if (_status == FNAtF::CutsceneStatus::waiting)
    {
        _status = FNAtF::CutsceneStatus::playing;
        _timer.restart();
        _sound.play();
    }
}
void FNAtF::NightEndCutscene::reset()
{
    _alarmClock = 0;
    _mainSprite.setColor(sf::Color(0, 0, 0, 0));
    _timer.restart();
    _sound.stop();
    _status = FNAtF::CutsceneStatus::waiting;
}
void FNAtF::NightEndCutscene::update()
{
    if (_status == FNAtF::CutsceneStatus::playing)
    {
        if (_alarmClock < 10 && _timer.getElapsedTime().asMilliseconds() >= alarmClockTickTime)
        {
            _mainSprite.setColor(sf::Color(255, 255, 255, 255));
            if (_timer.getElapsedTime().asMilliseconds() >= (alarmClockTickTime * 2))
            {
                _mainSprite.setColor(sf::Color(0, 0, 0, 0));
                _alarmClock++;
                _timer.restart();
            }
        }
        if (_alarmClock >= 10) { _sound.stop(); }
        if (_alarmClock >= 10 && _timer.getElapsedTime().asMilliseconds() >= 3000)
        {
            _status = FNAtF::CutsceneStatus::end;
        }
    }
}
void FNAtF::NightEndCutscene::draw(sf::RenderTarget& target)
{
    if (_status == FNAtF::CutsceneStatus::playing)
    {
        target.draw(_black);
        target.draw(_mainSprite);
    }
}
FNAtF::CutsceneStatus FNAtF::NightEndCutscene::getStatus() const { return _status; }



FNAtF::GameoverCutscene::GameoverCutscene()
{
    for (const auto& path : _paths)
    {
        if (!_data[path.second].loadFromFile(path.first)) { throw GameError("Failed to open image file. File path:" + path.first); }
    }
    _mainSprite.setTexture(_data["gameover"]);
    _black.setScale(1920, 1080);
    _black.setPosition(0, 0);
    _black.setFillColor(sf::Color(255, 0, 0, 255));
}
void FNAtF::GameoverCutscene::play()
{
    if (_status == FNAtF::CutsceneStatus::waiting)
    {
        _status = FNAtF::CutsceneStatus::playing;
        _timer.restart();
    }
}
void FNAtF::GameoverCutscene::reset()
{
    _redColorValue = 255;
    _timer.restart();
    _status = FNAtF::CutsceneStatus::waiting;
}
void FNAtF::GameoverCutscene::update()
{
    if (_status == FNAtF::CutsceneStatus::playing)
    {
        if (_timer.getElapsedTime().asMilliseconds() >= gameoverDarkeningTickTime && _redColorValue > 0)
        {
            _timer.restart();
            _redColorValue--;
            _black.setFillColor(sf::Color(_redColorValue, 0, 0, 255));
        }
        if (_redColorValue == 0 && _timer.getElapsedTime().asMilliseconds() >= 3000)
        {
            if (_timer.getElapsedTime().asMilliseconds() >= 4000) { _black.setFillColor(sf::Color(0, 0, 0, 0)); }
            if (_timer.getElapsedTime().asMilliseconds() >= 9000) { _status = FNAtF::CutsceneStatus::end; }
        }
    }
}
void FNAtF::GameoverCutscene::draw(sf::RenderTarget& target)
{
    if (_status == FNAtF::CutsceneStatus::playing)
    {
        target.draw(_mainSprite);
        if (_redColorValue > 0) { target.draw(_black); }
    }
}
FNAtF::CutsceneStatus FNAtF::GameoverCutscene::getStatus() const { return _status; }

FNAtF::MinigameEndCutscene::MinigameEndCutscene()
{
    if (!_buffer.loadFromFile("../data/sounds/minigameglitch.ogg")) { throw GameError("Failed to open sound file. File path: ../data/sounds/minigameglitch.ogg"); }
    _glitch.setBuffer(_buffer);
    _glitch.setVolume(100 * soundVolume);
    _glitch.setPitch(0.35);
    _white.setPosition(0, 0);
    _white.setFillColor(sf::Color(255, 255, 255, 255));
    _blackUp.setPosition(0, -1080);
    _blackUp.setFillColor(sf::Color(0, 0, 0, 255));
    _blackDown.setPosition(0, 1080);
    _blackDown.setFillColor(sf::Color(0, 0, 0, 255));
    _blackRight.setPosition(1920, 0);
    _blackRight.setFillColor(sf::Color(0, 0, 0, 255));
    _blackLeft.setPosition(-1920, 0);
    _blackLeft.setFillColor(sf::Color(0, 0, 0, 255));
}
void FNAtF::MinigameEndCutscene::play()
{
    if (_status == FNAtF::CutsceneStatus::waiting)
    {
        _status = FNAtF::CutsceneStatus::playing;
        _timer.restart();
    }
}
void FNAtF::MinigameEndCutscene::reset()
{
    _timer.restart();
    _white.setPosition(0, 0);
    _blackUp.setPosition(0, -1080);
    _blackDown.setPosition(0, 1080);
    _blackRight.setPosition(1920, 0);
    _blackLeft.setPosition(-1920, 0);
    _status = FNAtF::CutsceneStatus::waiting;
    _isSoundPlayed = false;
    _glitch.stop();
}
void FNAtF::MinigameEndCutscene::update()
{
    if (_status == FNAtF::CutsceneStatus::playing)
    {
        if (!_isSoundPlayed)
        {
            _glitch.play();
            _isSoundPlayed = true;
        }
        if (_timer.getElapsedTime().asMilliseconds() >= minigameEndCutsceneTickTime)
        {
            if (_blackUp.getPosition().y < 539 - minigameEndCutscenePixels && _blackDown.getPosition().y > 540 + minigameEndCutscenePixels)
            {
                _blackUp.move(0, 1);
                _blackDown.move(0, -1);
                _timer.restart();
            }
            else if (_blackLeft.getPosition().x < 959 && _blackRight.getPosition().x > 960)
            {
                _blackLeft.move(2, 0);
                _blackRight.move(-2, 0);
                _timer.restart();
            }
            else
            {
                if (_timer.getElapsedTime().asMilliseconds() >= 3000) { _status = FNAtF::CutsceneStatus::end; }
            }
        }
    }
}
void FNAtF::MinigameEndCutscene::draw(sf::RenderTarget& target)
{
    if (_status == FNAtF::CutsceneStatus::playing)
    {
        target.draw(_white);
        target.draw(_blackUp);
        target.draw(_blackDown);
        target.draw(_blackRight);
        target.draw(_blackLeft);
    }
}
FNAtF::CutsceneStatus FNAtF::MinigameEndCutscene::getStatus() const { return _status; }