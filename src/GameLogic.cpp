#include "GameLogic.hpp"

bool FNAtF::isMouseInRectangle(const sf::Vector2f& mousePos, const sf::Vector2f& topLeft, const sf::Vector2f& bottomRight)
{
    return ((mousePos.x >= topLeft.x) && (mousePos.y >= topLeft.y) && (mousePos.x <= bottomRight.x) && (mousePos.y <= bottomRight.y));
}



FNAtF::NightClock::NightClock(const sf::Texture& am12, const sf::Texture& am1, const sf::Texture& am2, const sf::Texture& am3, const sf::Texture& am4, const sf::Texture& am5)
{
    _data.push_back(am12);
    _data.push_back(am1);
    _data.push_back(am2);
    _data.push_back(am3);
    _data.push_back(am4);
    _data.push_back(am5);
    _monitorSprite.setPosition(1603, 96);
    _officeSprite.setPosition(1707, 6);
}
void FNAtF::NightClock::start()
{
    if (!_status)
    {
         _status = true;
        _timer.restart();
    }
}
bool FNAtF::NightClock::getStatus() const
{
    if (_curHour < 6 && _status) { return true; }
    return false;
}
void FNAtF::NightClock::draw(bool isMonitorUp, sf::RenderTarget& target)
{
    if (_status)
    {
        if (isMonitorUp)
        {
            _monitorSprite.setTexture(_data[_curHour]);
            target.draw(_monitorSprite);
        }
        else
        {
            _officeSprite.setTexture(_data[_curHour]);
            target.draw(_officeSprite);
        }
        auto time = _timer.getElapsedTime().asSeconds();
        if (time >= hourLength)
        {
            _curHour++;
            if (_curHour > 5)
            {
                _status = false;
            }
            _timer.restart();
        }
    }
}
unsigned FNAtF::NightClock::getHour() const { return _curHour; }
void FNAtF::NightClock::restart()
{
    _curHour = 0;
    _status = false;
    _timer.restart();
}



FNAtF::Office::Office(Jumpscare& snowmanJumpscare, Jumpscare& bearJumpscare, Jumpscare& catJumpscare, Monitor& monitor) : _snowmanJumpscare(std::ref(snowmanJumpscare)),
_bearJumpscare(std::ref(bearJumpscare)), _catJumpscare(std::ref(catJumpscare)), _monitor(std::ref(monitor))
{
    for (const auto& path : _paths)
    {
        if (!_data[path.second].loadFromFile(path.first)) { throw GameError("Failed to open image file. File path:" + path.first); }
    }
    if (!_crawlingBuffer.loadFromFile("../data/sounds/ventcrawling.ogg")) { throw GameError("Failed to open sound file. File path: ../data/sounds/ventcrawling.ogg"); }
    if (!_flashlightBuffer.loadFromFile("../data/sounds/windowlamp.ogg")) { throw GameError("Failed to open sound file. File path: ../data/sounds/windowlamp.ogg"); }
    if (!_ventKnockBuffer.loadFromFile("../data/sounds/ventknock.ogg")) { throw GameError("Failed to open sound file. File path: ../data/sounds/ventknock.ogg"); }
    _ventCrawlingSound.setBuffer(_crawlingBuffer);
    _ventCrawlingSound.setVolume(100 * soundVolume);
    _ventCrawlingSound.setAttenuation(50); 
    _flashlightSound.setBuffer(_flashlightBuffer);
    _flashlightSound.setVolume(10 * soundVolume);
    _ventKnockSound.setBuffer(_ventKnockBuffer);
    _ventKnockSound.setAttenuation(50);
    _ventKnockSound.setVolume(100 * soundVolume);
}
void FNAtF::Office::setView(unsigned view)
{
    _view = view % 20;
}
void FNAtF::Office::left()
{
    if (_isAvailableToRotate)
    {
        _isAvailableToRotate = false;
        _timer.restart();
        _timerStatus = true;
        _view++;
        _side = FNAtF::Side::left;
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
        _side = FNAtF::Side::right;
    }
}
void FNAtF::Office::update(bool isLeftPressed, bool isRightPressed, bool isAPressed, bool isDPressed, const sf::Vector2f& mousePosition, bool isMousePressed, bool monitorStatus)
{
    if (_windowWT.status()) { _isWindowBroken = true; }
    else { _isWindowBroken = false; }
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
            case FNAtF::Side::right:
                --_view %= 20;
                _timer.restart();
                break;
            case FNAtF::Side::left:
                ++_view %= 20;
                _timer.restart();
                break;
        }
    }
    if ((isLeftPressed || isAPressed) && !WT.status() && !isMousePressed && ((_vent1 + _vent2 + _vent3) == 0) && !monitorStatus) { left(); }
    if ((isRightPressed || isDPressed) && !WT.status() && !isMousePressed && ((_vent1 + _vent2 + _vent3) == 0) && !monitorStatus) { right(); }

    // Отрисовка офиса
    switch (_view)
    {
        case 0:
            if (isMousePressed && !monitorStatus && !_isWindowBroken)
            {
                if (_flashlightSound.getStatus() != sf::Music::Playing) { _flashlightSound.play(); }
                if (_snowman) { _sprite.setTexture(_data["office0snowman"]); }
                else if (_bear) { _sprite.setTexture(_data["office0bear"]); }
                else if (_cat) { _sprite.setTexture(_data["office0bear"]); }
                else { _sprite.setTexture(_data["office0light"]); }
            }
            else
            {
                _sprite.setTexture(_data["office0"]);
                _flashlightSound.stop();
            }
            break;
        case 5:
            if (_vent1 == 0 || _vent1 == 4)
            {
                if (isMouseInRectangle(mousePosition, {905, 852}, {1002, 950}) && !monitorStatus) { _vent1Status = isMousePressed; }
                else { _vent1Status = false; }
            }
            
            if (_ventClock.getElapsedTime().asMilliseconds() >= ventClosingTime)
            {
                if (_vent1Status && _vent1 < 4)
                {
                    _ventClock.restart();
                    _vent1++;
                }
                if (!_vent1Status && _vent1 > 0)
                {
                    _ventClock.restart();
                    _vent1--;
                }
            }
            drawVent(5);
            if (isMouseInRectangle(mousePosition, {747, 357}, {1166, 776}) && isMousePressed && _vent1 == 0 && !monitorStatus)
            {
                if (_flashlightSound.getStatus() != sf::Music::Playing) { _flashlightSound.play(); }
                _sprite.setTexture(_data["office5ventopened0light"]);
            }
            else { _flashlightSound.stop(); }
            break;
        case 10:
            if (_vent2 == 0 || _vent2 == 4)
            {
                if (isMouseInRectangle(mousePosition, {914, 848}, {1009, 944}) && !monitorStatus) { _vent2Status = isMousePressed; }
                else { _vent2Status = false; }
            }
            if (_ventClock.getElapsedTime().asMilliseconds() >= ventClosingTime)
            {
                if (_vent2Status && _vent2 < 4)
                {
                    _ventClock.restart();
                    _vent2++;
                }
                if (!_vent2Status && _vent2 > 0)
                {
                    _ventClock.restart();
                    _vent2--;
                }
            }
            drawVent(10);
            if (isMouseInRectangle(mousePosition, {757, 359}, {1171, 773}) && isMousePressed && _vent2 == 0 && !monitorStatus)
            {
                if (_flashlightSound.getStatus() != sf::Music::Playing) { _flashlightSound.play(); }
                _sprite.setTexture(_data["office10ventopened0light"]);
            }
            else { _flashlightSound.stop(); }
            break;
        case 15:
            if (_vent3 == 0 || _vent3 == 4)
            {
                if (isMouseInRectangle(mousePosition, {909, 867}, {1010, 970}) && !monitorStatus) { _vent3Status = isMousePressed; }
                else { _vent3Status = false; }
            }
            if (_ventClock.getElapsedTime().asMilliseconds() >= ventClosingTime)
            {
                if (_vent3Status && _vent3 < 4)
                {
                    _ventClock.restart();
                    _vent3++;
                }
                if (!_vent3Status && _vent3 > 0)
                {
                    _ventClock.restart();
                    _vent3--;
                }
            }
            drawVent(15);
            if (isMouseInRectangle(mousePosition, {743, 348}, {1182, 787}) && isMousePressed && _vent3 == 0 && !monitorStatus)
            {
                if (_flashlightSound.getStatus() != sf::Music::Playing) { _flashlightSound.play(); }
                _sprite.setTexture(_data["office15ventopened0light"]);
            }
            else { _flashlightSound.stop(); }
            break;
        default:
             _sprite.setTexture(_data["office" + std::to_string(_view)]);
             break;
    }

    // Атаки аниматроников
    if (_isBotAttacking == true && _attackTimer.getElapsedTime().asMilliseconds() > 8000)
    {
        if (_snowmanAttack)
        {
            switch (_attackedVent)
            {
                case 1:
                    if (!_vent1Status)
                    {
                        if (_monitor.get().getStatus())
                        {
                            _monitor.get().use();
                            isMousePressed = false;
                        }
                        _snowmanJumpscare.get().play();
                    }
                    else
                    {
                        if (_ventKnockSound.getStatus() != sf::Sound::Playing) { _ventKnockSound.play(); }
                    }
                    break;
                case 2:
                    if (!_vent2Status)
                    {
                        if (_monitor.get().getStatus())
                        {
                            _monitor.get().use();
                            isMousePressed = false;
                        }
                        _snowmanJumpscare.get().play();
                    }
                    else
                    {
                        if (_ventKnockSound.getStatus() != sf::Sound::Playing) { _ventKnockSound.play(); }
                    }
                    break;
                case 3:
                    if (!_vent3Status)
                    {
                        if (_monitor.get().getStatus())
                        {
                            _monitor.get().use();
                            isMousePressed = false;
                        }
                        _snowmanJumpscare.get().play();
                    }
                    else
                    {
                        if (_ventKnockSound.getStatus() != sf::Sound::Playing) { _ventKnockSound.play(); }
                    }
                    break;
            }
            if (_attackTimer.getElapsedTime().asMilliseconds() > 11000)
            {
                _snowmanAttack = false;
                _isBotAttacking = false;
            }
        }
        if (_bearAttack)
        {
            if (_attackTimer.getElapsedTime().asMilliseconds() > 10000)
            {
                if (_bearVentClicks >= ((rand() % 4) + 3))
                {
                    _bearVentClicks = 0;
                }
                else
                {
                    if (_monitor.get().getStatus())
                    {
                        _monitor.get().use();
                        isMousePressed = false;
                    }
                    _bearJumpscare.get().play();
                    _ventCrawlingSound.stop();
                }
                _bearAttack = false;
                _isBotAttacking = false;
            }
            else
            {
                switch (_attackedVent)
                {
                    case 1:
                        if (isMousePressed && _flashlight && _view == 5)
                        {
                            _bearVentClicks++;
                            _flashlight = false;
                        }
                        break;
                    case 2:
                        if (isMousePressed && _flashlight && _view == 10)
                        {
                            _bearVentClicks++;
                            _flashlight = false;
                        }
                        break;
                    case 3:
                        if (isMousePressed && _flashlight && _view == 15)
                        {
                            _bearVentClicks++;
                            _flashlight = false;
                        }
                        break;
                }
                if (!isMousePressed) { _flashlight = true; }
            }
        }
        if (_catAttack)
        {
            if (_cat1Attack)
            {
                switch (_attackedVent)
                {
                    case 1:
                        if (!_vent1Status)
                        {
                            if (_monitor.get().getStatus())
                            {
                                _monitor.get().use();
                                isMousePressed = false;
                            }
                            _catJumpscare.get().play();
                        }
                        else
                        {
                            if (_ventKnockSound.getStatus() != sf::Sound::Playing) { _ventKnockSound.play(); }
                        }
                        break;
                    case 2:
                        if (!_vent2Status)
                        {
                            if (_monitor.get().getStatus())
                            {
                                _monitor.get().use();
                                isMousePressed = false;
                            }
                            _catJumpscare.get().play();
                        }
                        else
                        {
                            if (_ventKnockSound.getStatus() != sf::Sound::Playing) { _ventKnockSound.play(); }
                        }
                        break;
                    case 3:
                        if (!_vent3Status)
                        {
                            if (_monitor.get().getStatus())
                            {
                                _monitor.get().use();
                                isMousePressed = false;
                            }
                            _catJumpscare.get().play();
                        }
                        else
                        {
                            if (_ventKnockSound.getStatus() != sf::Sound::Playing) { _ventKnockSound.play(); }
                        }
                        break;
                }
                if (_attackTimer.getElapsedTime().asMilliseconds() > 11000)
                {
                    _cat1Attack = false;
                    _cat2Attack = true;
                }
            }
            if (_cat2Attack)
            {
                if (_attackTimer.getElapsedTime().asMilliseconds() > 13000)
                {
                    if (_bearVentClicks >= ((rand() % 4) + 3))
                    {
                        _bearVentClicks = 0;
                    }
                    else
                    {
                        if (_monitor.get().getStatus())
                        {
                            _monitor.get().use();
                            isMousePressed = false;
                        }
                        _catJumpscare.get().play();
                        _ventCrawlingSound.stop();
                    }
                    _catAttack = false;
                    _cat2Attack = false;
                    _isBotAttacking = false;
                }
                else
                {
                    switch (_attackedVent)
                    {
                        case 1:
                            if (isMousePressed && _flashlight && _view == 5)
                            {
                                _bearVentClicks++;
                                _flashlight = false;
                            }
                            break;
                        case 2:
                            if (isMousePressed && _flashlight && _view == 10)
                            {
                                _bearVentClicks++;
                                _flashlight = false;
                            }
                            break;
                        case 3:
                            if (isMousePressed && _flashlight && _view == 15)
                            {
                                _bearVentClicks++;
                                _flashlight = false;
                            }
                            break;
                    }
                    if (!isMousePressed) { _flashlight = true; }
                }
            }
            
        }
    }
}
void FNAtF::Office::draw(sf::RenderTarget& target)
{
    target.draw(_sprite);
}
void FNAtF::Office::drawVent(unsigned view)
{
    std::string toDraw = "office" + std::to_string(view) + "vent";
    std::string ventStatus;
    switch (view)
    {
        case 5:
            if (!_vent1Status) { ventStatus = "opened"; }
            else { ventStatus = "closed"; }
            ventStatus += std::to_string(_vent1);
            break;
        case 10:
            if (!_vent2Status) { ventStatus = "opened"; }
            else { ventStatus = "closed"; }
            ventStatus += std::to_string(_vent2);
            break;
        case 15:
            if (!_vent3Status) { ventStatus = "opened"; }
            else { ventStatus = "closed"; }
            ventStatus += std::to_string(_vent3);
            break;
    }
    toDraw += ventStatus;
    _sprite.setTexture(_data[toDraw]);
}
void FNAtF::Office::breakWindow()
{
    _windowWT.wait(1500);
}
bool FNAtF::Office::addSnowman()
{
    if (_bear == false)
    {
        _snowman = true;
        return true;
    }
    return false;
}
void FNAtF::Office::removeSnowman()
{
    _snowman = false;
}
bool FNAtF::Office::addBear()
{
    if (_snowman == false)
    {
        _bear = true;
        return true;
    }
    return false;
}
void FNAtF::Office::removeBear()
{
    _bear = false;
}
bool FNAtF::Office::addCat()
{
    _cat = true;
    return true;
}
void FNAtF::Office::removeCat()
{
    _cat = false;
}
bool FNAtF::Office::snowmanAttack(unsigned vent)
{
    if (_isBotAttacking == false)
    {
        _isBotAttacking = true;
        _snowmanAttack = true;
        _attackTimer.restart();
        _ventCrawlingSound.play();
        _attackedVent = vent;
        return true;
    }
    return false;
}
bool FNAtF::Office::bearAttack(unsigned vent)
{
    if (_isBotAttacking == false)
    {
        _isBotAttacking = true;
        _bearAttack = true;
        _attackTimer.restart();
        _ventCrawlingSound.play();
        _attackedVent = vent;
        return true;
    }
    return false;
}
bool FNAtF::Office::catAttack(unsigned vent)
{
    if (_isBotAttacking == false)
    {
        _isBotAttacking = true;
        _catAttack = true;
        _cat1Attack = true;
        _attackTimer.restart();
        _ventCrawlingSound.play();
        _attackedVent = vent;
        return true;
    }
    return false;
}
void FNAtF::Office::reset()
{
    _timerStatus = false;
    _isAvailableToRotate = true;
    _view = 0;
    _vent1 = 0;
    _vent1Status = false;
    _vent2 = 0;
    _vent2Status = false;
    _vent3 = 0;
    _vent3Status = false;
    WT.reset();
    _ventClock.restart();
    _windowWT.reset();
    _flashlight = true;
    _bearVentClicks = 0;
    _snowman = false;
    _bear = false;
    _isWindowBroken = false;
    _isBotAttacking = false;
    _snowmanAttack = false;
    _bearAttack = false;
    _ventCrawlingSound.stop();
    _flashlightSound.stop();
}



FNAtF::Camera::Camera(const sf::Texture& cam, const sf::Texture& camA, const sf::Texture& camS, const sf::Texture& camB, const sf::Texture& camAS, const sf::Texture& camAB,
const sf::Texture& camSB, const sf::Texture& camASB, const sf::Texture& camC, const sf::Texture& camAC)
: _cam(cam), _camA(camA), _camS(camS), _camB(camB), _camAS(camAS), _camAB(camAB), _camSB(camSB), _camASB(camASB), _camC(camC), _camAC(camAC) {}
const sf::Texture& FNAtF::Camera::getTexture()
{
    switch (_curCam)
    {
        case cam:
            return _cam;
        case camA:
            return _camA;
        case camAB:
            return _camAB;
        case camAS:
            return _camAS;
        case camASB:
            return _camASB;
        case camB:
            return _camB;
        case camS:
            return _camS;
        case camSB:
            return _camSB;
        case camC:
            return _camC;
        case camAC:
            return _camAC;
        default:
            return _cam;
    }
}
bool FNAtF::Camera::isWorking()
{
    if (WT.status()) { return _isWorking = false; }
    return _isWorking = true;
}
void FNAtF::Camera::breakCam()
{
    WT.wait(500);
    
}
void FNAtF::Camera::removeAlarm()
{
    switch (_curCam)
    {
        case camA:
            _curCam = cam;
            break;
        case camAB:
            _curCam = camB;
            break;
        case camAS:
            _curCam = camS;
            break;
        case camASB:
            _curCam = camSB;
            break;
        case camAC:
            _curCam = camC;
        default:
            break;
    }
}
void FNAtF::Camera::switchAlarm()
{
    switch (_curCam)
    {
        case cam:
            _curCam = camA;
            break;
        case camA:
            _curCam = cam;
            break;
        case camAB:
            _curCam = camB;
            break;
        case camAS:
            _curCam = camS;
            break;
        case camASB:
            _curCam = camSB;
            break;
        case camB:
            _curCam = camAB;
            break;
        case camS:
            _curCam = camAS;
            break;
        case camSB:
            _curCam = camASB;
            break;
        case camC:
            _curCam = camAC;
        case camAC:
            _curCam = camC;
        default:
            break;
    }
}
void FNAtF::Camera::addSnowman()
{
    switch (_curCam)
    {
        case cam:
            _curCam = camS;
            break;
        case camA:
            _curCam = camAS;
            break;
        case camAB:
            _curCam = camASB;
            break;
        case camB:
            _curCam = camSB;
            break;
        default:
            break;
    }
}
void FNAtF::Camera::addBear()
{
    switch (_curCam)
    {
        case cam:
            _curCam = camB;
            break;
        case camA:
            _curCam = camAB;
            break;
        case camAS:
            _curCam = camASB;
            break;
        case camS:
            _curCam = camSB;
            break;
        default:
            break;
    }
}
void FNAtF::Camera::addCat()
{
    switch (_curCam)
    {
        case cam:
            _curCam = camC;
            break;
        case camA:
            _curCam = camAC;
        default:
            break;
    }
}
void FNAtF::Camera::removeSnowman()
{
    switch (_curCam)
    {
        case camAS:
            _curCam = camA;
            break;
        case camASB:
            _curCam = camAB;
            break;
        case camS:
            _curCam = cam;
            break;
        case camSB:
            _curCam = camB;
            break;
        default:
            break;
    }
}
void FNAtF::Camera::removeBear()
{
    switch (_curCam)
    {
        case camAB:
            _curCam = camA;
            break;
        case camASB:
            _curCam = camAS;
            break;
        case camB:
            _curCam = cam;
            break;
        case camSB:
            _curCam = camS;
            break;
        default:
            break;
    }
}
void FNAtF::Camera::removeCat()
{
    switch (_curCam)
    {
        case camC:
            _curCam = cam;
            break;
        case camAC:
            _curCam = camA;
        default:
            break;
    }
}
void FNAtF::Camera::reset()
{
    _curCam = cam;
    _isWorking = true;
    WT.reset();
}



FNAtF::Monitor::Monitor()
{
    for (const auto& path : _paths)
    {
        if (!_data[path.second].loadFromFile(path.first)) { throw GameError("Failed to open image file. File path:" + path.first); }
    }
    _ui1.setTexture(_data["ui1"]);
    _ui2.setTexture(_data["ui2"]);
    _line.setTexture(_data["line"]);
    _fixButton.setTexture(_data["consistent"]);
    _fixButton.setPosition(465, 692);
    if (!_buffer.loadFromFile("../data/sounds/monitorsound.ogg")) { throw GameError("Failed to open sound file. File path: ../data/sounds/monitorsound.ogg"); }
    _monitorSound.setBuffer(_buffer);
    _monitorSound.setVolume(100 * soundVolume);
}
void FNAtF::Monitor::addCam(FNAtF::Camera& cam)
{
    _cams.push_back(std::ref(cam));
}
void FNAtF::Monitor::draw(sf::RenderTarget& target, unsigned currentNight)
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
        if (_cams[_curCam - 1].get().isWorking()) { _sprite.setTexture(_cams[_curCam - 1].get().getTexture()); }
        else { _sprite.setTexture(_data["connection"]); }
        target.draw(_sprite);
        if (_cams[_curCam - 1].get().isWorking())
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
        if (_recTimer.getElapsedTime().asMilliseconds() >= recTickTime)
        {
            _rec.setTexture(_data["rec"]);
            _rec.setPosition(100, 100);
            target.draw(_rec);
            if (_recTimer.getElapsedTime().asMilliseconds() >= (recTickTime * 2)) { _recTimer.restart(); }
        }
        if (_fixTimer.getElapsedTime().asMilliseconds() >= alarmFixTickTime)
        {
            ++_fixingFrame %= 3;
            _fixTimer.restart();
            if (_fixingFrame == 0 && _curCam == _brokenCam)
            {
                _cams[_brokenCam - 1].get().switchAlarm();
            }
        }
        switch (_curCam)
        {
            case 2:
            case 3:
            case 4:
            case 5:
                if (_brokenCam == _curCam)
                {
                    if (_isAlarmFixing) { _fixButton.setTexture(_data["lowering" + std::to_string(_fixingFrame + 1)]); }
                    else { _fixButton.setTexture(_data["lower"]); }
                }
                else { _fixButton.setTexture(_data["consistent"]); }
                target.draw(_fixButton);
                break;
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
    if (!_isAlarmFixing) { _curCam = num; }
}
void FNAtF::Monitor::update(sf::Vector2f mousePositon, bool isMousePressed)
{
    if ((_monitorAnim == 0 || _monitorAnim == 6) && _timerStatus)
    {
        if (_monitorAnim == 6) { _isUp = true; }
        _timerStatus = false;
        _prevStatus = _isUp;
    }
    if (_timerStatus && _timer.getElapsedTime().asMilliseconds() >= monitorAnimMoveSpeed)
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
    if (_noiseTimer.getElapsedTime().asMilliseconds() >= monitorAnimMoveSpeed)
    {
        ++_curNoise %= 8;
        _noiseTimer.restart();
        _line.move(0, 10);
    }
    if (_line.getPosition().y >= 1097) { _line.setPosition(0, -16); }
    if (isMouseInRectangle(mousePositon, {633, 907}, {991, 971}) && isMousePressed && !_isAlarmFixing && _brokenCam == _curCam && _isUp)
    {
        _isAlarmFixing = true;
        WT.wait(cameraFixingTime);
    }
    if (_isAlarmFixing && !WT.status())
    {
        _cams[_brokenCam - 1].get().removeAlarm();
        _brokenCam = 0;
        _isAlarmFixing = false;
    }
}
bool FNAtF::Monitor::getStatus() const { return _isUp; }
void FNAtF::Monitor::breakCam(unsigned cam) { if (cam >= 2 && cam <= 5) { _brokenCam = cam; }}
bool FNAtF::Monitor::isAlarmFixing() const { return _isAlarmFixing; }
std::reference_wrapper<FNAtF::Camera> FNAtF::Monitor::getCam(unsigned num) const
{
    if (num >= 1 && num <= 6) { return _cams[num - 1]; }
    return _cams[0];
}
void FNAtF::Monitor::playSound() { _monitorSound.play(); }
void FNAtF::Monitor::reset()
{
    for (auto i : _cams)
    {
        i.get().reset();
    }
    _timerStatus = false;
    _isUp = false;
    _prevStatus = false;
    _isAlarmFixing = false;
    _fixingFrame = 0;
    _curCam = 1;
    _curNoise = 0;
    _monitorAnim = 0;
    _brokenCam = 0;
    WT.reset();
    _timer.restart();
    _noiseTimer.restart();
    _recTimer.restart();
    _fixTimer.restart();
}



FNAtF::BreakingCams::BreakingCams(Monitor& monitor) : _monitor(std::ref(monitor))
{
    if (!_buffer.loadFromFile("../data/sounds/siren.ogg")) { throw GameError("Failed to open sound file. File path: ../data/sounds/siren.ogg"); }
    _sound.setBuffer(_buffer);
    _sound.setVolume(35 * soundVolume);
    if (!_alertTexture.loadFromFile("../data/textures/alert.png")) { throw GameError("Failed to open sound file. File path: ../data/textures/alert.png"); }
    _sprite.setTexture(_alertTexture);
    _sprite.setPosition(1743, 917);
    _sprite.setColor(sf::Color{0, 0, 0, 0});
}
void FNAtF::BreakingCams::update()
{
    if (_brokenCam == 0 && !WT.status())
    {
        _brokenCam = (rand() % 4) + 2;
        WT.wait(alarmTime);
        _monitor.get().breakCam(_brokenCam);
        _sound.play();
        _isSirenSoundPlaying = true;
        _sirenTimer.wait(1000);
    }
    if (_brokenCam != 0 && WT.status() && _monitor.get().isAlarmFixing())
    {
        fixCam(_brokenCam);
        _sirenTimer.reset();
        _isSirenSoundPlaying = false;
        _sprite.setColor(sf::Color{0, 0, 0, 0});
    }
    if (_isSirenSoundPlaying && !_sirenTimer.status())
    {
        _sound.play();
        _sirenTimer.wait(1000);
        _showAlert = !_showAlert;
        if (_showAlert) { _sprite.setColor(sf::Color{255, 255, 255, 255}); }
        else { _sprite.setColor(sf::Color{0, 0, 0, 0}); }
    }
}
void FNAtF::BreakingCams::draw(sf::RenderTarget& target)
{
    target.draw(_sprite);
}
void FNAtF::BreakingCams::fixCam(unsigned cam)
{
    _brokenCam = 0;
    WT.reset();
    WT.wait(cameraFixingTime + (rand() % 48000) + 12000);
}
bool FNAtF::BreakingCams::isGameEnd()
{
    if (_brokenCam != 0 && !WT.status()) { return true; }
    return false;
}
void FNAtF::BreakingCams::reset()
{
    _brokenCam = 0;
    WT.reset();
    WT.wait((rand() % 48000) + 20000);
    _isSirenSoundPlaying = false;
    _sirenTimer.reset();
    _showAlert = false;
    _sprite.setColor(sf::Color{0, 0, 0, 0});
}



FNAtF::Jumpscare::Jumpscare(const std::string& imagesPath, const std::string& soundPath)
{
    for (unsigned i = 1; i < jumpscareFramesCount + 1; i++)
    {
        sf::Texture t;
        if (i < 10)
        {
            if (!t.loadFromFile(imagesPath + "/000" + std::to_string(i) + ".png"))
            {
                throw GameError("Failed to open image file. File path:" + imagesPath + "/000" + std::to_string(i) + ".png");
            }
        }
        else
        {
            if (!t.loadFromFile(imagesPath + "/00" + std::to_string(i) + ".png"))
            {
                throw GameError("Failed to open image file. File path:" + imagesPath + "/00" + std::to_string(i) + ".png");
            }
        }
        _data.push_back(t);
    }
    if (!_buffer.loadFromFile(soundPath)) { throw GameError("Failed to open sound file. File path:" + soundPath); }
    _sound.setBuffer(_buffer);
    _sound.setVolume(100 * soundVolume);
    _black.setScale(1920, 1080);
    _black.setFillColor(sf::Color::Black);
}
void FNAtF::Jumpscare::play()
{
    if (_status == FNAtF::CutsceneStatus::waiting)
    {
        _status = FNAtF::CutsceneStatus::playing;
        _timer.restart();
    }
}
void FNAtF::Jumpscare::reset()
{
    _timer.restart();
    _curFrame = 0;
    _isAttack = 0;
    _status = FNAtF::CutsceneStatus::waiting;
    _isSoundPlayed = false;
    _sound.stop();
}
void FNAtF::Jumpscare::update()
{
    if (_status == FNAtF::CutsceneStatus::playing)
    {
        _sprite.setTexture(_data[_curFrame]);
        if (_timer.getElapsedTime().asMilliseconds() > 3700 && !_isAttack)
        {
            _isAttack = true;
            _timer.restart();
        }
        if (_isAttack && (_timer.getElapsedTime().asMilliseconds() >= jumpscareAnimSpeed) && (_curFrame < jumpscareFramesCount))
        {
            if (_curFrame == 8 && !_isSoundPlayed)
            {
                _sound.play();
                _isSoundPlayed = true;
            }
            _curFrame++;
            _timer.restart();
            if (_curFrame == jumpscareFramesCount) { _status = FNAtF::CutsceneStatus::end; }
        }
    }
}
void FNAtF::Jumpscare::draw(sf::RenderTarget& target)
{
    if (_status == FNAtF::CutsceneStatus::playing)
    {
        if (_isAttack) { target.draw(_sprite); }
        else
        {
            if ((_timer.getElapsedTime().asMilliseconds() > 300 && _timer.getElapsedTime().asMilliseconds() <= 400) ||
            (_timer.getElapsedTime().asMilliseconds() > 600 && _timer.getElapsedTime().asMilliseconds() <= 750) ||
            (_timer.getElapsedTime().asMilliseconds() > 900 && _timer.getElapsedTime().asMilliseconds() <= 1000) ||
            (_timer.getElapsedTime().asMilliseconds() > 1500 && _timer.getElapsedTime().asMilliseconds() <= 1650) ||
            (_timer.getElapsedTime().asMilliseconds() > 2500 && _timer.getElapsedTime().asMilliseconds() <= 2600) ||
            (_timer.getElapsedTime().asMilliseconds() > 2700 && _timer.getElapsedTime().asMilliseconds() <= 3700))
            {
                target.draw(_black);
            }
        }
    }
}
FNAtF::CutsceneStatus FNAtF::Jumpscare::getStatus() const { return _status; }



FNAtF::MinigameLocation::MinigameLocation(MinigameEndCutscene& MGEnd) : _MGEnd(std::ref(MGEnd))
{
    for (const auto& path : _paths)
    {
        if (path.second == "room1")
        {
            if (!_room1.loadFromFile(path.first)) { throw GameError("Failed to open image file. File path:" + path.first); }
        }
        else if (path.second == "room2")
        {
            if (!_room2.loadFromFile(path.first)) { throw GameError("Failed to open image file. File path:" + path.first); }
        }
        else if (path.second == "room3")
        {
            if (!_room3.loadFromFile(path.first)) { throw GameError("Failed to open image file. File path:" + path.first); }
        }
        else if (path.second == "room4")
        {
            if (!_room4.loadFromFile(path.first)) { throw GameError("Failed to open image file. File path:" + path.first); }
        }
        else if (path.second == "room5")
        {
            if (!_room5.loadFromFile(path.first)) { throw GameError("Failed to open image file. File path:" + path.first); }
        }
        else if (path.second == "room6")
        {
            if (!_room6.loadFromFile(path.first)) { throw GameError("Failed to open image file. File path:" + path.first); }
        }
        else if (path.second == "hall1")
        {
            if (!_hall1.loadFromFile(path.first)) { throw GameError("Failed to open image file. File path:" + path.first); }
        }
        else if (path.second == "hall2")
        {
            if (!_hall2.loadFromFile(path.first)) { throw GameError("Failed to open image file. File path:" + path.first); }
        }
        else if (path.second == "office")
        {
            if (!_office.loadFromFile(path.first)) { throw GameError("Failed to open image file. File path:" + path.first); }
        }
        else if (path.second == "cat1")
        {
            if (!_cat1.loadFromFile(path.first)) { throw GameError("Failed to open image file. File path:" + path.first); }
        }
        else if (path.second == "cat2")
        {
            if (!_cat2.loadFromFile(path.first)) { throw GameError("Failed to open image file. File path:" + path.first); }
        }
        else if (path.second == "snowman")
        {
            if (!_snowman.loadFromFile(path.first)) { throw GameError("Failed to open image file. File path:" + path.first); }
        }
        else if (path.second == "bunny")
        {
            if (!_bunny.loadFromFile(path.first)) { throw GameError("Failed to open image file. File path:" + path.first); }
        }
        else if (path.second == "bear")
        {
            if (!_bear.loadFromFile(path.first)) { throw GameError("Failed to open image file. File path:" + path.first); }
        }
        else if (path.second == "key")
        {
            if (!_key.loadFromFile(path.first)) { throw GameError("Failed to open image file. File path:" + path.first); }
        }
        else if (path.second == "door")
        {
            if (!_door.loadFromFile(path.first)) { throw GameError("Failed to open image file. File path:" + path.first); }
        }
        else { throw GameError("Unknown name to open image file. File path:" + path.first); }
    }
    _catSprite.setPosition(962, 646);
    _snowmanSprite.setTexture(_snowman);
    _snowmanSprite.setPosition(110, 466);
    _bunnySprite.setTexture(_bunny);
    _bunnySprite.setPosition(1700, 141);
    _bearSprite.setTexture(_bear);
    _bearSprite.setPosition(1698, 465);
    _keySprite.setPosition(941, 116);
    _keySprite.setTexture(_key);
    _doorSprite.setPosition(1152, 0);
    _doorSprite.setTexture(_door);
}
void FNAtF::MinigameLocation::updateNight(unsigned night)
{
    _night = night;
    switch(_night)
    {
        case 1:
            _position = room2;
            _sprite.setTexture(_room2);
            _isKeyActive = true;
            _isDoorActive = true;
            _catSprite.setTexture(_cat1);
            break;
        case 2:
            _position = room2;
            _sprite.setTexture(_room2);
            _catSprite.setTexture(_cat1);
            break;
        case 3:
            _position = room2;
            _sprite.setTexture(_room2);
            _catSprite.setTexture(_cat1);
            break;
        case 4:
            _position = room2;
            _sprite.setTexture(_room2);
            _catSprite.setTexture(_cat1);
            break;
        case 5:
        case 6:
            _position = room2;
            _sprite.setTexture(_room2);
            _catSprite.setTexture(_cat2);
            break;
    }
}
void FNAtF::MinigameLocation::right()
{
    switch(_position)
    {
        case room3:
            _position = room4;
            _sprite.setTexture(_room4);
            break;
        case room5:
            _position = room6;
            _sprite.setTexture(_room6);
            break;
        case office:
            _position = hall2;
            _sprite.setTexture(_hall2);
            break;
        case hall1:
            _position = office;
            _sprite.setTexture(_office);
            break;
        default:
            break;
    }
}
void FNAtF::MinigameLocation::left()
{
    switch(_position)
    {
        case room4:
            _position = room3;
            _sprite.setTexture(_room3);
            break;
        case room6:
            _position = room5;
            _sprite.setTexture(_room5);
            break;
        case hall2:
            _position = office;
            _sprite.setTexture(_office);
            break;
        case office:
            _position = hall1;
            _sprite.setTexture(_hall1);
            break;
        default:
            break;
    }
}
void FNAtF::MinigameLocation::up()
{
    switch(_position)
    {
        case room3:
            _position = room1;
            _sprite.setTexture(_room1);
            break;
        case room4:
            _position = room2;
            _sprite.setTexture(_room2);
            break;
        case room5:
            _position = room3;
            _sprite.setTexture(_room3);
            break;
        case hall1:
            _position = room5;
            _sprite.setTexture(_room5);
            break;
        case hall2:
            _position = room6;
            _sprite.setTexture(_room6);
            break;
        default:
            break;
    }
}
void FNAtF::MinigameLocation::down()
{
    switch(_position)
    {
        case room1:
            _position = room3;
            _sprite.setTexture(_room3);
            break;
        case room2:
            _position = room4;
            _sprite.setTexture(_room4);
            break;
        case room3:
            _position = room5;
            _sprite.setTexture(_room5);
            break;
        case room5:
            _position = hall1;
            _sprite.setTexture(_hall1);
            break;
        case room6:
            _position = hall2;
            _sprite.setTexture(_hall2);
            break;
        default:
            break;
    }
}
void FNAtF::MinigameLocation::block() { _isBlocked = true; }
void FNAtF::MinigameLocation::unblock() { _isBlocked = false; }
void FNAtF::MinigameLocation::update(MinigameCharacter& character)
{
    if (character.getCharacterBounds().left >= 1920) { right(); }
    if (character.getCharacterBounds().top >= 1080) { down(); }
    if ((character.getCharacterBounds().top + character.getCharacterBounds().height) <= 0) { up(); }
    if ((character.getCharacterBounds().left + character.getCharacterBounds().width) <= 0) { left(); }

    // Проверка коллизий
    for (const auto& i : _collisionsData[_position])
    {
        character.stop(i.checkCollision(character.getCharacterBounds()));
    }
    if (_isBlocked)
    {
        for (const auto& i : _blockCollisions)
        {
            character.stop(i.checkCollision(character.getCharacterBounds()));
        }
    }
    if (_isKeyActive && _position == office)
    {
        if (_keyCollision.checkCollision(character.getCharacterBounds()) != FNAtF::Side::none)
        {
            _isKeyActive = false;
        }
    }
    if (_isDoorActive && _position == room3)
    {
        character.stop(_doorCollision.checkCollision(character.getCharacterBounds()));
        if (_doorOpenCollision.checkCollision(character.getCharacterBounds()) != FNAtF::Side::none && _isKeyActive == false)
        {
            _isDoorActive = false;
        }
    }
    if (_night == 1 && _position == room1 && !_MG1End)
    {
        block();
        WT1.wait(3000);
        _MG1End = true;
    }
    if (_MG1End && !WT1.status())
    {
        _MGEnd.get().play();
    }
}
void FNAtF::MinigameLocation::draw(sf::RenderTarget& target) const
{
    target.draw(_sprite);
    if (_position == room1)
    {
        target.draw(_catSprite);
    }
    if (_position == room2)
    {
        target.draw(_snowmanSprite);
    }
    if (_position == room3 && _isDoorActive)
    {
        target.draw(_doorSprite);
    }
    if (_position == room4)
    {
        target.draw(_bunnySprite);
        target.draw(_bearSprite);
    }
    if (_position == office && _isKeyActive)
    {
        target.draw(_keySprite);
    }
}
void FNAtF::MinigameLocation::reset()
{
    _isKeyActive = false;
    _isBlocked = false;
    _isDoorActive = false;
    WT1.reset();
    _MG1End = false;
}



FNAtF::MinigameCharacter::MinigameCharacter()
{
    for (const auto& path : _paths)
    {
        if (path.second == "up")
        {
            sf::Texture texture;
            if (!texture.loadFromFile(path.first)) { throw GameError("Failed to open image file. File path:" + path.first); }
            _upTexture.push_back(texture);
        }
        if (path.second == "down")
        {
            sf::Texture texture;
            if (!texture.loadFromFile(path.first)) { throw GameError("Failed to open image file. File path:" + path.first); }
            _downTexture.push_back(texture);
        }
        if (path.second == "left")
        {
            sf::Texture texture;
            if (!texture.loadFromFile(path.first)) { throw GameError("Failed to open image file. File path:" + path.first); }
            _leftTexture.push_back(texture);
        }
        if (path.second == "right")
        {
            sf::Texture texture;
            if (!texture.loadFromFile(path.first)) { throw GameError("Failed to open image file. File path:" + path.first); }
            _rightTexture.push_back(texture);
        }
    }
    _sprite.setPosition(960, 540);
    _sprite.setTexture(_downTexture[0]);
}
sf::FloatRect FNAtF::MinigameCharacter::getCharacterBounds() const { return _sprite.getGlobalBounds(); }
void FNAtF::MinigameCharacter::update(bool isWPressed, bool isSPressed, bool isAPressed, bool isDPressed)
{
    if (getCharacterBounds().left >= 1920) { _sprite.setPosition(0, _sprite.getPosition().y); }
    if (getCharacterBounds().top >= 1080) { _sprite.setPosition(_sprite.getPosition().x, 0); }
    if ((getCharacterBounds().top + getCharacterBounds().height) <= 0) { _sprite.setPosition(_sprite.getPosition().x, 1080 - getCharacterBounds().height); }
    if ((getCharacterBounds().left + getCharacterBounds().width) <= 0) { _sprite.setPosition(1920 - getCharacterBounds().width, _sprite.getPosition().y); }

    // Движение
    if (isWPressed && _timer.getElapsedTime().asMilliseconds() >= minigameCharacterMoveTime)
    {
        if (_curSprite == 0) { _curSprite = 1; }
        _sprite.move(0, -1 * static_cast<int>(minigameCharacterMovePixels));
        _curCharacterSide = up;
        if (_spriteTimer.getElapsedTime().asMilliseconds() >= minigameCharacterSpriteDelay)
        {
            if (_curSprite == 1) { _curSprite = 2; }
            else if (_curSprite == 2) { _curSprite = 1; }
            _spriteTimer.restart();
        }
    }
    if (isSPressed && _timer.getElapsedTime().asMilliseconds() >= minigameCharacterMoveTime)
    {
        if (_curSprite == 0) { _curSprite = 1; }
        _sprite.move(0, minigameCharacterMovePixels);
        _curCharacterSide = down;
        if (_spriteTimer.getElapsedTime().asMilliseconds() >= minigameCharacterSpriteDelay)
        {
            if (_curSprite == 1) { _curSprite = 2; }
            else if (_curSprite == 2) { _curSprite = 1; }
            _spriteTimer.restart();
        }
    }
    if (isAPressed && _timer.getElapsedTime().asMilliseconds() >= minigameCharacterMoveTime)
    {
        if (_curSprite == 0) { _curSprite = 1; }
        _sprite.move(-1 * static_cast<int>(minigameCharacterMovePixels), 0);
        _curCharacterSide = left;
        if (_spriteTimer.getElapsedTime().asMilliseconds() >= minigameCharacterSpriteDelay)
        {
            if (_curSprite == 1) { _curSprite = 2; }
            else if (_curSprite == 2) { _curSprite = 1; }
            _spriteTimer.restart();
        }
    }
    if (isDPressed && _timer.getElapsedTime().asMilliseconds() >= minigameCharacterMoveTime)
    {
        if (_curSprite == 0) { _curSprite = 1; }
        _sprite.move(minigameCharacterMovePixels, 0);
        _curCharacterSide = right;
        if (_spriteTimer.getElapsedTime().asMilliseconds() >= minigameCharacterSpriteDelay)
        {
            if (_curSprite == 1) { _curSprite = 2; }
            else if (_curSprite == 2) { _curSprite = 1; }
            _spriteTimer.restart();
        }
    }
    if (_timer.getElapsedTime().asMilliseconds() >= minigameCharacterMoveTime)
    {
        _timer.restart();
    }
    if (!isWPressed && !isSPressed && !isAPressed && !isDPressed)
    {
        _curSprite = 0;
    }
}
void FNAtF::MinigameCharacter::draw(sf::RenderTarget& target)
{
    if (_curCharacterSide == up) { _sprite.setTexture(_upTexture[_curSprite]); }
    if (_curCharacterSide == down) { _sprite.setTexture(_downTexture[_curSprite]); }
    if (_curCharacterSide == left) { _sprite.setTexture(_leftTexture[_curSprite]); }
    if (_curCharacterSide == right) { _sprite.setTexture(_rightTexture[_curSprite]); }
    target.draw(_sprite);
}
void FNAtF::MinigameCharacter::stop(FNAtF::Side stopSide)
{
    switch (stopSide)
    {
        case right:
            _sprite.move(static_cast<int>(minigameCharacterMovePixels), 0);
            break;
        case left:
            _sprite.move(-1 * static_cast<int>(minigameCharacterMovePixels), 0);
            break;
        case up:
            _sprite.move(0, static_cast<int>(minigameCharacterMovePixels));
            break;
        case down:
            _sprite.move(0, -1 * static_cast<int>(minigameCharacterMovePixels));
            break;
        default:
            break;
    }
}
void FNAtF::MinigameCharacter::reset()
{
    _sprite.setPosition(960, 540);
    _sprite.setTexture(_downTexture[0]);
    _curSprite = 0;
    _curCharacterSide = down;
}
