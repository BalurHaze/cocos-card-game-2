#pragma once
#include "cocos2d.h"
#include "views/CardView.h"
#include <string>  // 修复：string未定义

USING_NS_CC;

/**
 * @class DebugUtils
 * @brief 调试工具类（无状态、纯工具），提供场景/卡牌层级调试打印功能
 * @职责 统一管理游戏调试日志，不侵入业务/视图代码
 */
class DebugUtils
{
public:
    /**
     * @brief 打印卡牌层级结构调试信息
     * @param scene 游戏主场景
     * @param rightCard 当前右侧选中卡牌
     * @param leftCards 左侧卡牌列表
     * @param isSwapping 交换状态标记
     */
    static void printCardHierarchy(Node* scene, CardView* rightCard, const Vector<CardView*>& leftCards, bool isSwapping);
};