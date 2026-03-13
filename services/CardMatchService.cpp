// CardMatchService.cpp
#include "CardMatchService.h"
#include "models/CardModel.h"
#include <cstdlib>

// 实现CardMatchService的静态函数
bool CardMatchService::canMatch(CardModel* playModel, CardModel* stackModel)
{
    if (!playModel || !stackModel) return false;

    // 核心规则：点数差的绝对值为1即可匹配，无视花色
    int rankDiff = abs(playModel->rank - stackModel->rank);
    return rankDiff == 1;
}