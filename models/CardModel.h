//CardModel.h
#pragma once
#include "cocos2d.h"

/**
 * CardModel
 * 卡牌运行时数据模型
 * 只保存数据，不包含UI逻辑
 */
class CardModel
{
public:

    int cardId;
    int rank;     // 1-13
    int suit;     // 0-3

    bool visible;

    cocos2d::Vec2 position;

    CardModel(int id, int r, int s)
    {
        cardId = id;
        rank = r;
        suit = s;
        visible = true;
    }
    // 补充getRank方法（供HelloWorld调用）
    int getRank() const {
        return rank;
    }
};