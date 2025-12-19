#pragma once
#include "System.hpp"
#include "GameLogic.hpp"
#include "Constants.hpp"
#include <optional>

namespace FNAtF
{
    class Animatronic
    {
        protected:
            WaitTimer WT;
            std::reference_wrapper<Monitor> _monitor;
            std::reference_wrapper<Office> _office;
            BotDifficulty _diff;
            unsigned _curPath;
            unsigned _i;
            bool _isBotActive = false;
            Animatronic(Monitor& monitor, Office& office);
        public:
            virtual ~Animatronic() = default;
            virtual void update() = 0;
            void setDifficulty(BotDifficulty diff);
            void reset();
            void wait();
    };

    class Snowman : public Animatronic
    {
        private:
            std::unordered_map<BotDifficulty, std::vector<std::string>> _paths =
            {
                {easy, {
                    "543",
                    "543217",
                    "5417",
                    "123",
                    "12345",
                    "45"
                }},
                {normal, {
                    "543",
                    "543217",
                    "5417",
                    "123",
                    "12345",
                    "2345",
                    "1234123",
                    "23417",
                    "5412345"
                }},
                {hard, {
                    "543",
                    "543217",
                    "5417",
                    "123",
                    "12345",
                    "2345",
                    "1234123",
                    "23417",
                    "5412345",
                    "417",
                    "54345",
                    "54123"
                }}
            };
        public:
            Snowman(Monitor& monitor, Office& office);
            void update() override;
    };

    class Bear : public Animatronic
    {
        private:
            std::unordered_map<BotDifficulty, std::vector<std::string>> _paths =
            {
                {easy, {
                    "65",
                    "45",
                    "123",
                    "6543",
                    "6543217",
                    "6417"
                }},
                {normal, {
                    "65",
                    "45",
                    "123",
                    "6543",
                    "6543217",
                    "6417",
                    "612345",
                    "6123",
                    "643217"
                }},
                {hard, {
                    "65",
                    "45",
                    "123",
                    "6543",
                    "6543217",
                    "6417",
                    "612345",
                    "6123",
                    "643217",
                    "6123417",
                    "123412345",
                    "65432143"
                }}
            };
        public:
            Bear(Monitor& monitor, Office& office);
            void update() override;
    };

    class Cat : public Animatronic
    {
        private:
            std::unordered_map<BotDifficulty, std::vector<std::string>> _paths =
            {
                {easy, {
                    "65",
                    "45",
                    "123",
                    "6543",
                    "6543217",
                    "6417"
                }},
                {normal, {
                    "65",
                    "45",
                    "123",
                    "6543",
                    "6543217",
                    "6417",
                    "612345",
                    "6123",
                    "643217"
                }},
                {hard, {
                    "65",
                    "1465",
                    "1234565",
                    "6541234561465",
                    "43",
                    "6543",
                    "641234123",
                    "146414654123",
                    "17",
                    "3217",
                    "654341417",
                    "61212345617"
                }}
            };
        public:
            Cat(Monitor& monitor, Office& office);
            void update() override;
    };
}
