//UndoRecord.h
#pragma once
#include "cocos2d.h"
#include "views/CardView.h"

USING_NS_CC;

// 撤销记录数据类
class UndoRecord : public Ref
{
public:
    static UndoRecord* create();
    bool init();

    // 撤销需要的所有数据
    RefPtr<CardView> card;                // 卡牌对象
    RefPtr<Node> originalParent;          // 原始父节点
    Vec2 originalPos;                     // 原始位置
    int originalZOrder;                  // 原始层级
    bool originalIsPlayFieldCard;        // 原始是否为游戏区卡牌
    float animDuration;                  // 动画时长
    std::function<void()> restoreCallback; // 恢复回调

private:
    UndoRecord() = default;
};