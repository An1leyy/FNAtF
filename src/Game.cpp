#include "Game.hpp"

void Game::start()
{
    bool isWindowed = true;
    std::srand(static_cast<unsigned int>(std::time(0)));
    sf::RenderWindow window(sf::VideoMode(1920, 1080), "FNAtF", sf::Style::Default);
    sf::Image icon;
    if (icon.loadFromFile("../assets/icon.png")) { window.setIcon(icon.getSize().x, icon.getSize().y, icon.getPixelsPtr()); }
    window.clear(sf::Color::Black);
    window.display(); 
    window.setKeyRepeatEnabled(false);
    sf::Music menuMusic;
    sf::Music officeAmbient;
    if (!menuMusic.openFromFile("../data/sounds/menuloop.ogg")) { throw FNAtF::GameError("Failed to open music file. File path: ../data/sounds/menuloop.ogg"); }
    if (!officeAmbient.openFromFile("../data/sounds/officeambient.ogg")) { throw FNAtF::GameError("Failed to open music file. File path: ../data/sounds/officeambient.ogg"); }
    menuMusic.setLoop(true);
    menuMusic.setVolume(100 * FNAtF::soundVolume);
    officeAmbient.setLoop(true);
    officeAmbient.setVolume(15 * FNAtF::soundVolume);
    unsigned currentNight = FNAtF::readSave("../data/saves/savefile.txt");
    unsigned currentNightTime = 0;
    bool isMousePressed = false;
    FNAtF::Position inGamePosition = FNAtF::Position::menu;

    // Подсказка
    sf::Sprite tipSprite;
    tipSprite.setPosition({532, 26});
    sf::Texture tip;
    if (!tip.loadFromFile("../data/textures/tip.png")) { throw FNAtF::GameError("Failed to open music file. File path: ../data/sounds/tip.png"); }
    tipSprite.setTexture(tip);
    FNAtF::WaitTimer tipWT;

    // Экран загрузки
    sf::Sprite loading;
    sf::Texture loadingScreen;
    if (!loadingScreen.loadFromFile("../data/textures/loading.png"))
    {
        throw FNAtF::GameError("Failed to open image file. File path: ../data/textures/loading.png");
    }
    loading.setTexture(loadingScreen);
    window.draw(loading);
    window.display(); 
    FNAtF::TexturesContainer textures;
    sf::Sprite menuLogo(textures.getTexture("menuLogo"));
    menuLogo.setPosition(20, 25);
    sf::Sprite menuCredits(textures.getTexture("menuCredits"));
    menuCredits.setPosition(1599, 1002);
    sf::Sprite menuArrow(textures.getTexture("menuArrow"));
    sf::Sprite menuc;
    menuc.setPosition(651, 779);
    sf::Sprite menuWindow(textures.getTexture("windowMode"));
    menuWindow.setPosition(1287, 0);
    sf::Sprite menuStar(textures.getTexture("menuStar"));
    menuStar.setPosition(716, 445);

    // Заполнение для миниигры
    sf::Texture _MGEffect;
    _MGEffect.loadFromFile("../data/textures/minigameeffect.png");
    sf::Sprite MGEffect(_MGEffect);
    FNAtF::MinigameCharacter MGCharacter;
    FNAtF::MinigameEndCutscene MGEndCutscene;
    FNAtF::MinigameLocation MGLocation(MGEndCutscene);

    // Создание фона для меню
    FNAtF::MenuBG bg(textures.getTexture("menuBg1"), textures.getTexture("menuBg2"), textures.getTexture("menuBg1"));
    FNAtF::NightStartCutscene nightCutscene;
    FNAtF::GameoverCutscene gameoverCutscene;

    // Создание кнопок
    FNAtF::Button newGameButton(textures.getTexture("newGame"), textures.getTexture("newGame"), textures.getTexture("newGame"), {220, 674});
    FNAtF::Button continueButton(textures.getTexture("continue"), textures.getTexture("continue"), textures.getTexture("continue"), {220, 760});
    FNAtF::Button quitButton(textures.getTexture("quit"), textures.getTexture("quit"), textures.getTexture("quit"), {220, 846});
    FNAtF::Button cam1(textures.getTexture("camsign1"), textures.getTexture("camsign1un"), textures.getTexture("camsign1act"), {1676, 606});
    FNAtF::Button cam2(textures.getTexture("camsign2"), textures.getTexture("camsign2un"), textures.getTexture("camsign2act"), {1634, 674});
    FNAtF::Button cam3(textures.getTexture("camsign3"), textures.getTexture("camsign3un"), textures.getTexture("camsign3act"), {1674, 796});
    FNAtF::Button cam4(textures.getTexture("camsign4"), textures.getTexture("camsign4un"), textures.getTexture("camsign4act"), {1677, 904});
    FNAtF::Button cam5(textures.getTexture("camsign5"), textures.getTexture("camsign5un"), textures.getTexture("camsign5act"), {1503, 904});
    FNAtF::Button cam6(textures.getTexture("camsign6"), textures.getTexture("camsign6un"), textures.getTexture("camsign6act"), {1548, 973});
    if (currentNight == 0)
    {
        continueButton.setPosition({1921, 1081});
        quitButton.setPosition({220, 760});
    }

    // Создание часов ночи
    FNAtF::NightClock nightClock(textures.getTexture("12am"), textures.getTexture("1am"), textures.getTexture("2am"),
    textures.getTexture("3am"), textures.getTexture("4am"), textures.getTexture("5am"));
    FNAtF::NightEndCutscene nightEnd;

    // Создание монитора и камер
    FNAtF::Monitor monitor;
    FNAtF::Camera camera1(textures.getTexture("cam1"), textures.getTexture("cam1"), textures.getTexture("cam1snowman"), textures.getTexture("cam1bear"),
    textures.getTexture("cam1snowman"), textures.getTexture("cam1bear"), textures.getTexture("cam1snowmanbear"), textures.getTexture("cam1snowmanbear"),
    textures.getTexture("cam1bear"), textures.getTexture("cam1bear"));
    monitor.addCam(camera1);
    FNAtF::Camera camera2(textures.getTexture("cam2"), textures.getTexture("cam2alert"), textures.getTexture("cam2snowman"), textures.getTexture("cam2bear"),
    textures.getTexture("cam2alertsnowman"), textures.getTexture("cam2alertbear"), textures.getTexture("cam2snowmanbear"), textures.getTexture("cam2alertsnowmanbear"),
    textures.getTexture("cam2bear"), textures.getTexture("cam2alertbear"));
    monitor.addCam(camera2);
    FNAtF::Camera camera3(textures.getTexture("cam3"), textures.getTexture("cam3alert"), textures.getTexture("cam3snowman"), textures.getTexture("cam3bear"),
    textures.getTexture("cam3alertsnowman"), textures.getTexture("cam3alertbear"), textures.getTexture("cam3snowmanbear"), textures.getTexture("cam3alertsnowmanbear"),
    textures.getTexture("cam3bear"), textures.getTexture("cam3alertbear"));
    monitor.addCam(camera3);
    FNAtF::Camera camera4(textures.getTexture("cam4"), textures.getTexture("cam4alert"), textures.getTexture("cam4snowman"), textures.getTexture("cam4bear"),
    textures.getTexture("cam4alertsnowman"), textures.getTexture("cam4alertbear"), textures.getTexture("cam4snowmanbear"), textures.getTexture("cam4alertsnowmanbear"),
    textures.getTexture("cam4bear"), textures.getTexture("cam4alertbear"));
    monitor.addCam(camera4);
    FNAtF::Camera camera5(textures.getTexture("cam5"), textures.getTexture("cam5alert"), textures.getTexture("cam5snowman"), textures.getTexture("cam5bear"),
    textures.getTexture("cam5alertsnowman"), textures.getTexture("cam5alertbear"), textures.getTexture("cam5snowmanbear"), textures.getTexture("cam5alertsnowmanbear"),
    textures.getTexture("cam5bear"), textures.getTexture("cam5alertbear"));
    monitor.addCam(camera5);
    FNAtF::Camera camera6(textures.getTexture("cam6"), textures.getTexture("cam6"), textures.getTexture("cam6"), textures.getTexture("cam6bear"),
    textures.getTexture("cam6"), textures.getTexture("cam6bear"), textures.getTexture("cam6bear"), textures.getTexture("cam6bear"),
    textures.getTexture("cam6bear"), textures.getTexture("cam6bear"));
    monitor.addCam(camera6);
    FNAtF::BreakingCams breakingCams(monitor);

    // Создание офиса со скримерами
    FNAtF::Jumpscare snowmanJS("../data/jumpscares/snowman", "../data/sounds/jumpscaresound.ogg");
    FNAtF::Jumpscare bearJS("../data/jumpscares/bear", "../data/sounds/jumpscaresound.ogg");
    FNAtF::Jumpscare catJS("../data/jumpscares/bear", "../data/sounds/jumpscaresound.ogg");
    FNAtF::Office office(snowmanJS, bearJS, catJS, monitor);

    // Создание аниматроников
    FNAtF::Snowman snowman(monitor, office);
    FNAtF::Bear bear(monitor, office);
    FNAtF::Cat cat(monitor, office);

    while (window.isOpen())
    {
        // Получение информации о мыши
        sf::Vector2f mousePositon = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        sf::Event event;
        while (window.pollEvent(event))
        {
            // Обработка кнопок в меню
            if (quitButton.getStatus() == FNAtF::Status::press && event.type == sf::Event::MouseButtonReleased && inGamePosition == FNAtF::Position::menu) { window.close(); }
            if (newGameButton.getStatus() == FNAtF::Status::press && event.type == sf::Event::MouseButtonReleased && inGamePosition == FNAtF::Position::menu)
            {
                currentNight = 1;
                tipWT.wait(50000);
                continueButton.setPosition({220, 760});
                quitButton.setPosition({220, 846});
                snowman.setDifficulty(FNAtF::BotDifficulty::easy);
                FNAtF::save("../data/saves/savefile.txt", 1);
                inGamePosition = FNAtF::Position::cutscene;
                nightCutscene.play(0);
                menuMusic.stop();
            }
            if (continueButton.getStatus() == FNAtF::Status::press && event.type == sf::Event::MouseButtonReleased && inGamePosition == FNAtF::Position::menu)
            {
                inGamePosition = FNAtF::Position::cutscene;
                nightCutscene.play(currentNight);
                switch (currentNight)
                {
                    case 1:
                        snowman.setDifficulty(FNAtF::BotDifficulty::easy);
                        break;
                    case 2:
                        snowman.setDifficulty(FNAtF::BotDifficulty::normal);
                        break;
                    case 3:
                        bear.setDifficulty(FNAtF::BotDifficulty::easy);
                        snowman.setDifficulty(FNAtF::BotDifficulty::normal);
                        break;
                    case 4:
                        bear.setDifficulty(FNAtF::BotDifficulty::normal);
                        snowman.setDifficulty(FNAtF::BotDifficulty::hard);
                        break;
                    case 5:
                    case 6:
                        cat.setDifficulty(FNAtF::BotDifficulty::hard);
                }
                menuMusic.stop();
            }
            // Обработка кнопок на мониторе
            if (cam1.getStatus() == FNAtF::Status::press && event.type == sf::Event::MouseButtonReleased) { monitor.switchCam(1); }
            if (cam2.getStatus() == FNAtF::Status::press && event.type == sf::Event::MouseButtonReleased) { monitor.switchCam(2); }
            if (cam3.getStatus() == FNAtF::Status::press && event.type == sf::Event::MouseButtonReleased) { monitor.switchCam(3); }
            if (cam4.getStatus() == FNAtF::Status::press && event.type == sf::Event::MouseButtonReleased) { monitor.switchCam(4); }
            if (cam5.getStatus() == FNAtF::Status::press && event.type == sf::Event::MouseButtonReleased) { monitor.switchCam(5); }
            if (cam6.getStatus() == FNAtF::Status::press && event.type == sf::Event::MouseButtonReleased) { monitor.switchCam(6); }
            
            // Обработка остального
            switch (event.type)
            {
                case sf::Event::MouseButtonPressed:
                    isMousePressed = true;
                    break;
                case sf::Event::MouseButtonReleased:
                    isMousePressed = false;
                    break;
                case sf::Event::Closed:
                    window.close();
                    break;
                case sf::Event::KeyPressed:
                    switch (event.key.code)
                    {
                        case sf::Keyboard::Escape:
                            window.close();
                            break;
                        case sf::Keyboard::J:
                            if (inGamePosition == FNAtF::Position::minigame)
                            {
                                MGEndCutscene.play();
                                inGamePosition = FNAtF::Position::cutscene;
                            }
                            break;
                        case sf::Keyboard::Space:
                            if (inGamePosition == FNAtF::Position::night && snowmanJS.getStatus() != FNAtF::CutsceneStatus::playing
                            && bearJS.getStatus() != FNAtF::CutsceneStatus::playing && catJS.getStatus() != FNAtF::CutsceneStatus::playing)
                            {
                                monitor.use();
                                monitor.playSound();
                                isMousePressed = false;
                            }
                            break;
                        case sf::Keyboard::F11:
                            if (inGamePosition == FNAtF::Position::menu)
                            {
                                window.close();
                                // Смена режима окна
                                if (isWindowed) { window.create(sf::VideoMode(1920, 1080), "FNAtF", sf::Style::Fullscreen); }
                                else { window.create(sf::VideoMode(1920, 1080), "FNAtF", sf::Style::Default); }
                                // Настройки
                                window.setIcon(icon.getSize().x, icon.getSize().y, icon.getPixelsPtr());
                                window.setKeyRepeatEnabled(false);
                                isWindowed = !isWindowed;
                            }
                            break;
                    }
                    break;
            }
        }

        // Обработка зажатий клавиш
        bool APressed = sf::Keyboard::isKeyPressed(sf::Keyboard::A);
        bool DPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::D);
        bool WPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::W);
        bool SPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::S);
        bool RightPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Right);
        bool LeftPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Left);

        window.clear(sf::Color::Black);

        switch (inGamePosition)
        {
            case FNAtF::Position::menu:
                // Меню
                {
                    bg.update();
                    bg.draw(window);
                    window.draw(menuLogo);
                    window.draw(menuCredits);
                    window.draw(menuWindow);
                    if (currentNight == 6) { window.draw(menuStar); }
                    newGameButton.update(mousePositon, isMousePressed);
                    continueButton.update(mousePositon, isMousePressed);
                    quitButton.update(mousePositon, isMousePressed);
                    if (newGameButton.cursorStatus(mousePositon))
                    {
                        menuArrow.setPosition(105, 685);
                        window.draw(menuArrow);
                    }
                    if (continueButton.cursorStatus(mousePositon) && currentNight != 0)
                    {
                        menuArrow.setPosition(105, 771);
                        switch (currentNight)
                        {
                            case 1:
                                menuc.setTexture(textures.getTexture("menuc1"));
                                break;
                            case 2:
                                menuc.setTexture(textures.getTexture("menuc2"));
                                break;
                            case 3:
                                menuc.setTexture(textures.getTexture("menuc3"));
                                break;
                            case 4:
                                menuc.setTexture(textures.getTexture("menuc4"));
                                break;
                            case 5:
                            case 6:
                                menuc.setTexture(textures.getTexture("menuc5"));
                                break;
                        }
                        window.draw(menuArrow);
                        window.draw(menuc);
                    }
                    if (quitButton.cursorStatus(mousePositon))
                    {
                        if (currentNight == 0) { menuArrow.setPosition(105, 771); }
                        else { menuArrow.setPosition(105, 857); }
                        window.draw(menuArrow);
                    }
                    newGameButton.draw(window);
                    continueButton.draw(window);
                    quitButton.draw(window);
                    if (menuMusic.getStatus() != sf::Music::Playing) { menuMusic.play(); }
                }
                break;
            case FNAtF::Position::night:
                // Ночь
                {
                    if (officeAmbient.getStatus() != sf::Music::Playing) { officeAmbient.play(); }
                    nightClock.start();
                    if (snowmanJS.getStatus() == FNAtF::CutsceneStatus::playing || bearJS.getStatus() == FNAtF::CutsceneStatus::playing
                    || catJS.getStatus() == FNAtF::CutsceneStatus::playing) { isMousePressed = false; }
                    office.update(LeftPressed, RightPressed, APressed, DPressed, mousePositon, isMousePressed, monitor.getStatus());
                    office.draw(window);
                    if (!monitor.getStatus() && tipWT.status()) { window.draw(tipSprite); }
                    snowmanJS.update();
                    snowmanJS.draw(window);
                    bearJS.update();
                    bearJS.draw(window);
                    catJS.update();
                    catJS.draw(window);
                    breakingCams.update();
                    breakingCams.draw(window);
                    monitor.update(mousePositon, isMousePressed);
                    monitor.draw(window, currentNight);
                    switch (currentNight)
                    {
                        case 1:
                            snowman.update();
                            break;
                        case 2:
                            snowman.update();
                            break;
                        case 3:
                            snowman.update();
                            bear.update();
                            break;
                        case 4:
                            snowman.update();
                            bear.update();
                            break;
                        case 5:
                        case 6:
                            cat.update();
                            break;
                    }
                    if (monitor.getStatus())
                    {
                        // Кнопки камер на мониторе
                        cam1.update(mousePositon, isMousePressed);
                        cam1.draw(window);
                        cam2.update(mousePositon, isMousePressed);
                        cam2.draw(window);
                        cam3.update(mousePositon, isMousePressed);
                        cam3.draw(window);
                        cam4.update(mousePositon, isMousePressed);
                        cam4.draw(window);
                        cam5.update(mousePositon, isMousePressed);
                        cam5.draw(window);
                        cam6.update(mousePositon, isMousePressed);
                        cam6.draw(window);

                    }
                    nightClock.draw(monitor.getStatus(), window);
                    if (nightClock.getHour() >= 6)
                    {
                        isMousePressed = false;
                        officeAmbient.stop();
                        if (currentNight < 6) { currentNight++; }
                        FNAtF::save("../data/saves/savefile.txt", currentNight);
                        nightEnd.play();
                        inGamePosition = FNAtF::Position::cutscene;
                    }
                    if (catJS.getStatus() == FNAtF::CutsceneStatus::end || bearJS.getStatus() == FNAtF::CutsceneStatus::end
                    || snowmanJS.getStatus() == FNAtF::CutsceneStatus::end || breakingCams.isGameEnd())
                    {
                        officeAmbient.stop();
                        gameoverCutscene.play();
                        inGamePosition = FNAtF::Position::cutscene;
                    }
                }
                break;
            case FNAtF::Position::minigame:
                // Миниигра
                {
                    MGCharacter.update(WPressed, SPressed, APressed, DPressed);
                    MGLocation.update(MGCharacter);
                    MGLocation.draw(window);
                    MGCharacter.draw(window);
                    window.draw(MGEffect);
                    if (MGEndCutscene.getStatus() == FNAtF::CutsceneStatus::playing)
                    {
                        inGamePosition = FNAtF::Position::cutscene;
                    }
                }
                break;
            case FNAtF::Position::cutscene:
                // Катсцены
                {
                    nightCutscene.update();
                    nightCutscene.draw(window);
                    if (nightCutscene.getStatus() == FNAtF::CutsceneStatus::end)
                    {
                        inGamePosition = FNAtF::Position::night;
                        nightCutscene.reset();
                    }
                    nightEnd.update();
                    nightEnd.draw(window);
                    if (nightEnd.getStatus() == FNAtF::CutsceneStatus::end)
                    {
                        inGamePosition = FNAtF::Position::minigame;
                        window.setMouseCursorVisible(false);
                        nightEnd.reset();
                        MGLocation.updateNight(currentNight - 1);
                    }
                    gameoverCutscene.update();
                    gameoverCutscene.draw(window);
                    if (gameoverCutscene.getStatus() == FNAtF::CutsceneStatus::end)
                    {
                        newGameButton.update(mousePositon, isMousePressed);
                        continueButton.update(mousePositon, isMousePressed);
                        inGamePosition = FNAtF::Position::menu;
                        gameoverCutscene.reset();
                    }
                    MGEndCutscene.update();
                    MGEndCutscene.draw(window);
                    if (MGEndCutscene.getStatus() == FNAtF::CutsceneStatus::end)
                    {
                        newGameButton.update(mousePositon, isMousePressed);
                        continueButton.update(mousePositon, isMousePressed);
                        inGamePosition = FNAtF::Position::menu;
                        window.setMouseCursorVisible(true);
                        MGEndCutscene.reset();
                        MGLocation.reset();
                        MGCharacter.reset();
                    }
                    breakingCams.reset();
                    snowmanJS.reset();
                    bearJS.reset();
                    catJS.reset();
                    nightClock.restart();
                    snowman.reset();
                    bear.reset();
                    cat.reset();
                    monitor.reset();
                    office.reset();
                    bg.reset();
                }
                break;
        }
        window.display();
    }
}
