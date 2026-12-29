#pragma once

#include "Item/Inventory.hpp"
#include "Menu/MultiMenu.hpp"
#include "Network/Network.hpp"
#include "Skill/cSkillDatabase.hpp"

namespace MultiMenu {
    // Countdown in milliseconds. 400 means the host has not started the countdown yet.
    enum ExchangeDelay {
        START_DELAY = 300,
        WAITING     = 400
    };

    template <class T> inline void ResetExchange(T &menu) {
        menu.mReceived = 0;
        menu.mReady    = 0;
        menu.mDelay    = WAITING;
    }

    template <class T> void ExchangeAppearance(T &menu);
    template <class T> void ExchangeStats(T &menu);
    template <class T> void ExchangeAbilities(T &menu);
    template <class T, int FirstSlot> void ExchangeEquipment(T &menu);
} // namespace MultiMenu
