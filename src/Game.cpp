#include "game.hpp"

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
    if (_waitTimer.getElapsedTime().asMilliseconds() >= _waitTo)
    {
        return _waitTimerStatus = false;
    }
    return true;
}

FNAtF::Office::Office()
{
    for (const auto& path : _paths)
    {
        if (!_data[path.second].loadFromFile(path.first)) { exit(1); }
    }
}
void FNAtF::Office::setView(unsigned view)
{
    _view = view % 20;
}
void FNAtF::Office::draw(sf::RenderTarget& target)
{
    _sprite.setTexture(_data["office" + std::to_string(_view)]);
    target.draw(_sprite);
}
void FNAtF::Office::left()
{
    if (_isAvailableToRotate)
    {
        _isAvailableToRotate = false;
        _timer.restart();
        _timerStatus = true;
        _view++;
        _side = FNAtF::Move::left;
    }
}
void FNAtF::Office::right()
{
    if (_isAvailableToRotate)
    {
        _isAvailableToRotate = false;
        _timer.restart();
        _timerStatus = true;
        if (_view == 0) { _view = 19;}
        else { _view--; }
        _side = FNAtF::Move::right;
    }
}
void FNAtF::Office::update(bool isLeftPressed, bool isRightPressed, bool isAPressed, bool isDPressed)
{
    if (_view % 5 == 0 && !_isAvailableToRotate)
    {
        _timerStatus = false;
        _isAvailableToRotate = true;
        _timer.restart();
        WT.wait(200);
    }
    if (_timerStatus && _timer.getElapsedTime().asMilliseconds() >= 16)
    {
        switch (_side)
        {
            case FNAtF::Move::right:
                --_view %= 20;
                _timer.restart();
                break;
            case FNAtF::Move::left:
                ++_view %= 20;
                _timer.restart();
                break;
        }
    }
    if ((isLeftPressed || isAPressed) && !WT.status()) { left(); }
    if ((isRightPressed || isDPressed) && !WT.status()) { right(); }
}

FNAtF::Camera::Camera(const sf::Texture& cam, const sf::Texture& camA, const sf::Texture& camS, const sf::Texture& camB, const sf::Texture& camAS, const sf::Texture& camAB,
const sf::Texture& camSB, const sf::Texture& camASB)
: _cam(cam), _camA(camA), _camS(camS), _camB(camB), _camAS(camAS), _camAB(camAB), _camSB(camSB), _camASB(camASB) {}
const sf::Texture& FNAtF::Camera::getTexture()
{
    return _cam;
}
bool FNAtF::Camera::isWorking()
{
    if (WT.status()) { return _isWorking = false; }
    return _isWorking = true;
}
void FNAtF::Camera::breakCam()
{
    WT.wait(100);
}

FNAtF::Monitor::Monitor()
{
    for (const auto& path : _paths)
    {
        if (!_data[path.second].loadFromFile(path.first)) { exit(1); }
    }
    _ui1.setTexture(_data["ui1"]);
    _ui2.setTexture(_data["ui2"]);
    _line.setTexture(_data["line"]);
}
void FNAtF::Monitor::addCam(FNAtF::Camera* cam)
{
    _cams.push_back(cam);
}
void FNAtF::Monitor::draw(sf::RenderTarget& target, unsigned currentNight, unsigned currentNightTime)
{
    if (_timerStatus)
    {
        if (_monitorAnim >= 1 && _monitorAnim <= 5)
        {
            _sprite.setTexture(_data["monitor" + std::to_string(_monitorAnim)]);
            target.draw(_sprite);
        }
        else if (_monitorAnim == 6)
        {
            _sprite.setTexture(_data["monitor5"]);
            target.draw(_sprite);
        }
    }
    else if (_isUp)
    {
        _sprite.setTexture(_cams[_curCam - 1]->getTexture());
        target.draw(_sprite);
        if (_cams[_curCam - 1]->isWorking())
        {
            _noise.setTexture(_data["noise" + std::to_string(_curNoise)]);
            target.draw(_noise);
            target.draw(_line);
        }
        target.draw(_ui1);
        target.draw(_ui2);
        _camInfo.setTexture(_data["c" + std::to_string(_curCam)]);
        _camInfo.setPosition(82, 952);
        target.draw(_camInfo);
        _map.setTexture(_data["map"]);
        _map.setPosition(1286, 535);
        target.draw(_map);
        switch (currentNight)
        {
            case 0:
            case 1:
                _night.setTexture(_data["night1"]);
                break;
            case 2:
                _night.setTexture(_data["night2"]);
                break;
            case 3:
                _night.setTexture(_data["night3"]);
                break;
            case 4:
                _night.setTexture(_data["night4"]);
                break;
            case 5:
            case 6:
                _night.setTexture(_data["night5"]);
                break;
        }
        target.draw(_night);
        switch (currentNightTime)
        {
            case 0:
                _nightTime.setTexture(_data["12am"]);
                break;
            case 1:
                _nightTime.setTexture(_data["1am"]);
                break;
            case 2:
                _nightTime.setTexture(_data["2am"]);
                break;
            case 3:
                _nightTime.setTexture(_data["3am"]);
                break;
            case 4:
                _nightTime.setTexture(_data["4am"]);
                break;
            case 5:
                _nightTime.setTexture(_data["5am"]);
                break;
        }
        _nightTime.setPosition(1603, 96);
        target.draw(_nightTime);
        if (_recTimer.getElapsedTime().asMilliseconds() >= 500)
        {
            _rec.setTexture(_data["rec"]);
            _rec.setPosition(100, 100);
            target.draw(_rec);
            if (_recTimer.getElapsedTime().asMilliseconds() >= 1000) { _recTimer.restart(); }
        }
    }
}
void FNAtF::Monitor::use()
{
    if (!_timerStatus)
    {
        _timerStatus = true;
        _timer.restart();
        if (_isUp)
        {
            _monitorAnim--;
            _isUp = false;
        }
        else { _monitorAnim++; }
    }
}
void FNAtF::Monitor::switchCam(unsigned num)
{
    _curCam = num;
}
void FNAtF::Monitor::update()
{
    if ((_monitorAnim == 0 || _monitorAnim == 6) && _timerStatus)
    {
        if (_monitorAnim == 6) { _isUp = true; }
        _timerStatus = false;
        _prevStatus = _isUp;
    }
    if (_timerStatus && _timer.getElapsedTime().asMilliseconds() >= 21)
    {
        switch (_prevStatus)
        {
            case true:
                _monitorAnim--;
                _timer.restart();
                break;
            case false:
                _monitorAnim++;
                _timer.restart();
                break;
        }
    }
    if (_noiseTimer.getElapsedTime().asMilliseconds() >= 25)
    {
        ++_curNoise %= 8;
        _noiseTimer.restart();
        _line.move(0, 10);
    }
    if (_line.getPosition().y >= 1097) { _line.setPosition(0, -16); }
}
bool FNAtF::Monitor::getStatus() const { return _isUp; }