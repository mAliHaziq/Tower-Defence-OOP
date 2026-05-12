#pragma once

#include "Constants.h"


class Economy {
private:
    int diamonds;

public:
    Economy() : diamonds(STARTING_DIAMONDS) {}

    int getDiamonds() const { return diamonds; }

    Economy& operator+=(int amount) {
        diamonds += amount;
        return *this;
    }


    Economy& operator-=(int amount) {
        diamonds -= amount;
        return *this;
    }

    bool operator>=(int cost) const {
        return diamonds >= cost;
    }

    void reset() { diamonds = STARTING_DIAMONDS; }
};