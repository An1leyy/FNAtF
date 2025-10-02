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

FNAtF::Camera::Camera(const sf::Texture& cam, const sf::Texture& camS, const sf::Texture& camB, const sf::Texture& camAS, const sf::Texture& camAB,
const sf::Texture& camSB, const sf::Texture& camASB)
: _cam(cam), _camS(camS), _camB(camB), _camAS(camAS), _camAB(camAB), _camSB(camSB), _camASB(camASB) {}
const sf::Texture& FNAtF::Camera::getTexture()
{
    return _cam;
}

FNAtF::Monitor::Monitor()
{
    for (const auto& path : _paths)
    {
        if (!_data[path.second].loadFromFile(path.first)) { exit(1); }
    }
    _ui1.setTexture(_data["ui1"]);
    _ui2.setTexture(_data["ui2"]);
}
void FNAtF::Monitor::addCam(FNAtF::Camera* cam)
{
    _cams.push_back(cam);
}
void FNAtF::Monitor::draw(sf::RenderTarget& target)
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
        target.draw(_ui1);
        target.draw(_ui2);
        _camInfo.setTexture(_data["c" + std::to_string(_curCam)]);
        _camInfo.setPosition(90, 955);
        target.draw(_camInfo);
        _map.setTexture(_data["map"]);
        _map.setPosition(1286, 535);
        target.draw(_map);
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
    if (_timerStatus && _timer.getElapsedTime().asMilliseconds() >= 25)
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
}
bool FNAtF::Monitor::getStatus() const { return _isUp; }