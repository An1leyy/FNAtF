#include "game.hpp"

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
        std::cout<<"A"<<std::endl;
        _timerStatus = false;
        _isAvailableToRotate = true;
        _timer.restart();
        WT.wait(150);
    }
    if (_timerStatus && _timer.getElapsedTime().asMilliseconds() >= 20)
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