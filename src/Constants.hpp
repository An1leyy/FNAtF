#pragma once
#include <utility>

namespace FNAtF
{
    constexpr float soundVolume = 0.1;
    constexpr unsigned menuBGMoveSpeed = 10;
    constexpr unsigned hourLength = 86; //86
    constexpr unsigned ventClosingTime = 40;
    constexpr unsigned recTickTime = 500;
    constexpr unsigned monitorAnimMoveSpeed = 25;
    constexpr unsigned jumpscareFramesCount = 40;
    constexpr unsigned jumpscareAnimSpeed = 35;
    constexpr unsigned minigameCharacterMovePixels = 12;
    constexpr unsigned minigameCharacterMoveTime = 25;
    constexpr unsigned minigameCharacterSpriteDelay = 200;
    constexpr unsigned NightStartCutsceneDarkeningSpeed = 10;
    constexpr unsigned NightStartCutsceneNewspaperTime = 3000;
    constexpr unsigned NightScreenOnScreenTime = 3000;
    constexpr unsigned alarmClockTickTime = 200;
    constexpr unsigned alarmFixTickTime = 350;
    constexpr unsigned cameraFixingTime = 10000;
    constexpr unsigned alarmTime = 20000;
    constexpr unsigned gameoverDarkeningTickTime = 20;
    constexpr unsigned minigameEndCutsceneTickTime = 2;
    constexpr unsigned minigameEndCutscenePixels = 2;
    constexpr std::pair<unsigned, unsigned> botEasyMoveDelay = {12, 18};
    constexpr std::pair<unsigned, unsigned> botNormalMoveDelay = {7, 12};
    constexpr std::pair<unsigned, unsigned> botHardMoveDelay = {4, 8};
    constexpr std::pair<unsigned, unsigned> botEasyBreakTime = {22, 35};
    constexpr std::pair<unsigned, unsigned> botNormalBreakTime = {18, 25};
    constexpr std::pair<unsigned, unsigned> botHardBreakTime = {14, 18};
}