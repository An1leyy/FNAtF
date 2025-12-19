#include "Animatronics.hpp"

FNAtF::Animatronic::Animatronic(FNAtF::Monitor& monitor, Office& office) : _monitor(std::ref(monitor)), _office(std::ref(office)) {}
void FNAtF::Animatronic::setDifficulty(FNAtF::BotDifficulty diff) { _diff = diff; }
void FNAtF::Animatronic::reset()
{
    WT.reset();
    _isBotActive = false;
}
void FNAtF::Animatronic::wait()
{
    switch (_diff)
    {
        case easy:
            WT.wait(((rand() % (botEasyMoveDelay.second - botEasyMoveDelay.first + 1)) + botEasyMoveDelay.first + 6) * 1000);
            break;
        case normal:
            WT.wait(((rand() % (botNormalMoveDelay.second - botNormalMoveDelay.first + 1)) + botNormalMoveDelay.first + 5) * 1000);
            break;
        case hard:
            WT.wait(((rand() % (botHardMoveDelay.second - botHardMoveDelay.first + 1)) + botHardMoveDelay.first + 4) * 1000);
            break;
    }
    _i--;
}



FNAtF::Snowman::Snowman(FNAtF::Monitor& monitor, Office& office) : Animatronic(monitor, office) {}
void FNAtF::Snowman::update()
{
    if (!WT.status() && !_isBotActive)
    {
        switch (_diff)
        {
            case easy:
                WT.wait(((rand() % (botEasyBreakTime.second - botEasyBreakTime.first + 1)) + botEasyBreakTime.first) * 1000);
                break;
            case normal:
                WT.wait(((rand() % (botNormalBreakTime.second - botNormalBreakTime.first + 1)) + botNormalBreakTime.first) * 1000);
                break;
            case hard:
                WT.wait(((rand() % (botHardBreakTime.second - botHardBreakTime.first + 1)) + botHardBreakTime.first) * 1000);
                break;
        }
        _isBotActive = true;
        _i = 0;
        _curPath = rand() % _paths[_diff].size();
    }
    if (!WT.status() && _isBotActive)
    {
        if (_i >= _paths[_diff][_curPath].length())
        {
            if (static_cast<unsigned>(_paths[_diff][_curPath][_paths[_diff][_curPath].length() - 1] - '0') == 7)
            {
                _office.get().removeSnowman();
                _office.get().breakWindow();
            }
            else
            {
                _monitor.get().getCam(_paths[_diff][_curPath][_paths[_diff][_curPath].length() - 1] - '0').get().removeSnowman();
                _monitor.get().getCam(_paths[_diff][_curPath][_paths[_diff][_curPath].length() - 1] - '0').get().breakCam();
            }
            // Атака
            switch (static_cast<unsigned>(_paths[_diff][_curPath][_paths[_diff][_curPath].length() - 1] - '0'))
            {
                case 7:
                    if (!_office.get().snowmanAttack(1))
                    {
                        wait();
                        _office.get().addSnowman();
                    }
                    else { _isBotActive = false; }
                    break;
                case 5:
                    if (!_office.get().snowmanAttack(2))
                    {
                        wait();
                        _monitor.get().getCam(_paths[_diff][_curPath][_i] - '0').get().addSnowman();
                    }
                    else { _isBotActive = false; }
                    break;
                case 3:
                    if (!_office.get().snowmanAttack(3))
                    {
                        wait();
                        _monitor.get().getCam(_paths[_diff][_curPath][_i] - '0').get().addSnowman();
                    }
                    else { _isBotActive = false; }
                    break;
            }
        }
        else
        {
            if (static_cast<unsigned>(_paths[_diff][_curPath][_i] - '0') == 7)
            {
                _office.get().breakWindow();
                if (!_office.get().addSnowman())
                {
                    switch (_diff)
                    {
                        case easy:
                            WT.wait(((rand() % (botEasyMoveDelay.second - botEasyMoveDelay.first + 1)) + botEasyMoveDelay.first + 6) * 1000);
                            break;
                        case normal:
                            WT.wait(((rand() % (botNormalMoveDelay.second - botNormalMoveDelay.first + 1)) + botNormalMoveDelay.first + 5) * 1000);
                            break;
                        case hard:
                            WT.wait(((rand() % (botHardMoveDelay.second - botHardMoveDelay.first + 1)) + botHardMoveDelay.first + 4) * 1000);
                            break;
                    }
                }
            }
            else
            {
                _monitor.get().getCam(_paths[_diff][_curPath][_i] - '0').get().addSnowman();
                _monitor.get().getCam(_paths[_diff][_curPath][_i] - '0').get().breakCam();
            }
            if (_i > 0)
            {
                _monitor.get().getCam(_paths[_diff][_curPath][_i - 1] - '0').get().removeSnowman();
                _monitor.get().getCam(_paths[_diff][_curPath][_i - 1] - '0').get().breakCam();
            }
            _i++;
            switch (_diff)
            {
                case easy:
                    WT.wait(((rand() % (botEasyMoveDelay.second - botEasyMoveDelay.first + 1)) + botEasyMoveDelay.first) * 1000);
                    break;
                case normal:
                    WT.wait(((rand() % (botNormalMoveDelay.second - botNormalMoveDelay.first + 1)) + botNormalMoveDelay.first) * 1000);
                    break;
                case hard:
                    WT.wait(((rand() % (botHardMoveDelay.second - botHardMoveDelay.first + 1)) + botHardMoveDelay.first) * 1000);
                    break;
            }
        } 
    }
}


FNAtF::Bear::Bear(FNAtF::Monitor& monitor, Office& office) : Animatronic(monitor, office) {}
void FNAtF::Bear::update()
{
    if (!WT.status() && !_isBotActive)
    {
        switch (_diff)
        {
            case easy:
                WT.wait(((rand() % (botEasyBreakTime.second - botEasyBreakTime.first + 1)) + botEasyBreakTime.first) * 1000);
                break;
            case normal:
                WT.wait(((rand() % (botNormalBreakTime.second - botNormalBreakTime.first + 1)) + botNormalBreakTime.first) * 1000);
                break;
            case hard:
                WT.wait(((rand() % (botHardBreakTime.second - botHardBreakTime.first + 1)) + botHardBreakTime.first) * 1000);
                break;
        }
        _isBotActive = true;
        _i = 0;
        _curPath = rand() % _paths[_diff].size();
    }
    if (!WT.status() && _isBotActive)
    {
        if (_i >= _paths[_diff][_curPath].length())
        {
            if (static_cast<unsigned>(_paths[_diff][_curPath][_paths[_diff][_curPath].length() - 1] - '0') == 7)
            {
                _office.get().removeBear();
                _office.get().breakWindow();
            }
            else
            {
                _monitor.get().getCam(_paths[_diff][_curPath][_paths[_diff][_curPath].length() - 1] - '0').get().removeBear();
                _monitor.get().getCam(_paths[_diff][_curPath][_paths[_diff][_curPath].length() - 1] - '0').get().breakCam();
            }
            // Атака
            switch (static_cast<unsigned>(_paths[_diff][_curPath][_paths[_diff][_curPath].length() - 1] - '0'))
            {
                case 7:
                    if (!_office.get().bearAttack(1))
                    {
                        wait();
                        _office.get().addBear();
                    }
                    else { _isBotActive = false; }
                    break;
                case 5:
                    if (!_office.get().bearAttack(2))
                    {
                        wait();
                        _monitor.get().getCam(_paths[_diff][_curPath][_i] - '0').get().addBear();
                    }
                    else { _isBotActive = false; }
                    break;
                case 3:
                    if (!_office.get().bearAttack(3))
                    {
                        wait();
                        _monitor.get().getCam(_paths[_diff][_curPath][_i] - '0').get().addBear();
                    }
                    else { _isBotActive = false; }
                    break;
            }
        }
        else
        {
            if (static_cast<unsigned>(_paths[_diff][_curPath][_i] - '0') == 7)
            {
                _office.get().breakWindow();
                if (!_office.get().addBear())
                {
                    switch (_diff)
                    {
                        case easy:
                            WT.wait(((rand() % (botEasyMoveDelay.second - botEasyMoveDelay.first + 1)) + botEasyMoveDelay.first + 6) * 1000);
                            break;
                        case normal:
                            WT.wait(((rand() % (botNormalMoveDelay.second - botNormalMoveDelay.first + 1)) + botNormalMoveDelay.first + 5) * 1000);
                            break;
                        case hard:
                            WT.wait(((rand() % (botHardMoveDelay.second - botHardMoveDelay.first + 1)) + botHardMoveDelay.first + 4) * 1000);
                            break;
                    }
                }
            }
            else
            {
                _monitor.get().getCam(_paths[_diff][_curPath][_i] - '0').get().addBear();
                _monitor.get().getCam(_paths[_diff][_curPath][_i] - '0').get().breakCam();
            }
            if (_i > 0)
            {
                _monitor.get().getCam(_paths[_diff][_curPath][_i - 1] - '0').get().removeBear();
                _monitor.get().getCam(_paths[_diff][_curPath][_i - 1] - '0').get().breakCam();
            }
            _i++;
            switch (_diff)
            {
                case easy:
                    WT.wait(((rand() % (botEasyMoveDelay.second - botEasyMoveDelay.first + 1)) + botEasyMoveDelay.first) * 1000);
                    break;
                case normal:
                    WT.wait(((rand() % (botNormalMoveDelay.second - botNormalMoveDelay.first + 1)) + botNormalMoveDelay.first) * 1000);
                    break;
                case hard:
                    WT.wait(((rand() % (botHardMoveDelay.second - botHardMoveDelay.first + 1)) + botHardMoveDelay.first) * 1000);
                    break;
            }
        } 
    }
}

FNAtF::Cat::Cat(FNAtF::Monitor& monitor, Office& office) : Animatronic(monitor, office) {}
void FNAtF::Cat::update()
{
    if (!WT.status() && !_isBotActive)
    {
        switch (_diff)
        {
            case easy:
                WT.wait(((rand() % (botEasyBreakTime.second - botEasyBreakTime.first + 1)) + botEasyBreakTime.first) * 1000);
                break;
            case normal:
                WT.wait(((rand() % (botNormalBreakTime.second - botNormalBreakTime.first + 1)) + botNormalBreakTime.first) * 1000);
                break;
            case hard:
                WT.wait(((rand() % (botHardBreakTime.second - botHardBreakTime.first + 1)) + botHardBreakTime.first) * 1000);
                break;
        }
        _isBotActive = true;
        _i = 0;
        _curPath = rand() % _paths[_diff].size();
    }
    if (!WT.status() && _isBotActive)
    {
        if (_i >= _paths[_diff][_curPath].length())
        {
            if (static_cast<unsigned>(_paths[_diff][_curPath][_paths[_diff][_curPath].length() - 1] - '0') == 7)
            {
                _office.get().removeCat();
                _office.get().breakWindow();
            }
            else
            {
                _monitor.get().getCam(_paths[_diff][_curPath][_paths[_diff][_curPath].length() - 1] - '0').get().removeCat();
                _monitor.get().getCam(_paths[_diff][_curPath][_paths[_diff][_curPath].length() - 1] - '0').get().breakCam();
            }
            // Атака
            switch (static_cast<unsigned>(_paths[_diff][_curPath][_paths[_diff][_curPath].length() - 1] - '0'))
            {
                case 7:
                    if (!_office.get().catAttack(1))
                    {
                        wait();
                        _office.get().addCat();
                    }
                    else { _isBotActive = false; }
                    break;
                case 5:
                    if (!_office.get().catAttack(2))
                    {
                        wait();
                        _monitor.get().getCam(_paths[_diff][_curPath][_i] - '0').get().addCat();
                    }
                    else { _isBotActive = false; }
                    break;
                case 3:
                    if (!_office.get().catAttack(3))
                    {
                        wait();
                        _monitor.get().getCam(_paths[_diff][_curPath][_i] - '0').get().addCat();
                    }
                    else { _isBotActive = false; }
                    break;
            }
        }
        else
        {
            if (static_cast<unsigned>(_paths[_diff][_curPath][_i] - '0') == 7)
            {
                _office.get().breakWindow();
                if (!_office.get().addCat())
                {
                    switch (_diff)
                    {
                        case easy:
                            WT.wait(((rand() % (botEasyMoveDelay.second - botEasyMoveDelay.first + 1)) + botEasyMoveDelay.first + 6) * 1000);
                            break;
                        case normal:
                            WT.wait(((rand() % (botNormalMoveDelay.second - botNormalMoveDelay.first + 1)) + botNormalMoveDelay.first + 5) * 1000);
                            break;
                        case hard:
                            WT.wait(((rand() % (botHardMoveDelay.second - botHardMoveDelay.first + 1)) + botHardMoveDelay.first + 4) * 1000);
                            break;
                    }
                }
            }
            else
            {
                _monitor.get().getCam(_paths[_diff][_curPath][_i] - '0').get().addCat();
                _monitor.get().getCam(_paths[_diff][_curPath][_i] - '0').get().breakCam();
            }
            if (_i > 0)
            {
                _monitor.get().getCam(_paths[_diff][_curPath][_i - 1] - '0').get().removeCat();
                _monitor.get().getCam(_paths[_diff][_curPath][_i - 1] - '0').get().breakCam();
            }
            _i++;
            switch (_diff)
            {
                case easy:
                    WT.wait(((rand() % (botEasyMoveDelay.second - botEasyMoveDelay.first + 1)) + botEasyMoveDelay.first) * 1000);
                    break;
                case normal:
                    WT.wait(((rand() % (botNormalMoveDelay.second - botNormalMoveDelay.first + 1)) + botNormalMoveDelay.first) * 1000);
                    break;
                case hard:
                    WT.wait(((rand() % (botHardMoveDelay.second - botHardMoveDelay.first + 1)) + botHardMoveDelay.first) * 1000);
                    break;
            }
        } 
    }
}