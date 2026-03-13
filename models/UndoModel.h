//UndoModel.h
#pragma once
#include "cocos2d.h"
#include "views/CardView.h"
#include <functional>

// 完全移除 weak_ptr，改用裸指针适配 Cocos2d-x 内存模型
struct UndoRecord {
    // 裸指针（Cocos2d-x 节点由 autorelease 管理）
    CardView* card = nullptr;
    cocos2d::Node* originalParent = nullptr;

    cocos2d::Vec2 originalPos;       // 卡牌原始位置
    cocos2d::Vec2 targetPos;         // 卡牌目标位置
    float animDuration = 0.2f;       // 动画时长
    int originalZOrder = 0;          // 原始Z轴层级
    bool originalIsPlayFieldCard = false; // 是否为绿区卡牌

    // 回退完成后的回调函数
    std::function<void()> restoreCallback;

    // 空构造/析构，避免野指针
    UndoRecord() = default;
    ~UndoRecord() {
        // 仅置空，不释放（交给 Cocos2d-x 管理）
        card = nullptr;
        originalParent = nullptr;
    }
};