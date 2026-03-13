// CardMatchService.h（修改后）
#pragma once
#include "models/CardModel.h"
#include <cstdlib> // 确保abs函数可用

class CardMatchService
{
public:
    // 仅声明函数，不写实现（无{}）
    static bool canMatch(CardModel* a, CardModel* b);
};