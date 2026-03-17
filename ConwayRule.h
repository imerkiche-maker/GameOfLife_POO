//
// Created by imerk on 03/12/2025.
//

#ifndef GAMEOFLIFE_V7_CONWAYRULE_H
#define GAMEOFLIFE_V7_CONWAYRULE_H


#pragma once
#include "RuleStrategy.h"

class ConwayRule : public RuleStrategy {
public:
    void calculateNextGeneration(const Grid& current, Grid& next) const override;
};


#endif //GAMEOFLIFE_V7_CONWAYRULE_H