//DebugUtils.cpp
#include "DebugUtils.h"
#include "cocos2d.h"
#include <string>
// 修复：添加CardModel头文件，解决未定义类型错误
#include "models/CardModel.h"

void DebugUtils::printCardHierarchy(Node* scene, CardView* rightCard, const Vector<CardView*>& leftCards, bool isSwapping)
{
    if (!scene) return;

    log("================== [CARD HIERARCHY DEBUG] START ==================");
    log("Global State: _isSwapping = %d, rightCardPtr = %p", isSwapping, rightCard);// 打印全局状态：是否交换中、右侧卡牌指针地址
    // 根据标签获取游戏区（绿色）和堆叠区（蓝色）容器节点
    auto playField = scene->getChildByTag(100);
    auto stackArea = scene->getChildByTag(200);

    auto checkContainer = [&](Node* container, const std::string& name) {
        if (!container) {
            log("Container [%s] NOT FOUND!", name.c_str());
            return;
        }
        log("Container [%s]: Pos(%.1f, %.1f), Z(%d), Scale(%.1f)",
            name.c_str(), container->getPositionX(), container->getPositionY(),
            container->getLocalZOrder(), container->getScale());// 打印容器基础信息：位置、层级、缩放

        auto& children = container->getChildren();// 获取容器所有子节点
        int cardCount = 0;
        for (auto& child : children) {
            auto card = dynamic_cast<CardView*>(child);
            if (card) {
                cardCount++;
                Vec2 worldPos = card->getParent()->convertToWorldSpace(card->getPosition());
                auto model = card->getModel();

                std::string identity = (card == rightCard) ? "[RIGHT_CARD]" : "[NORMAL]";
                // Cocos Vector 用 .at(i) 替代 []
                for (int i = 0; i < leftCards.size(); ++i) {
                    if (card == leftCards.at(i)) {
                        identity = "[LEFT_CARD_" + std::to_string(i) + "]";
                    }
                }
                // 打印卡牌详细信息
                log("  -> Card %d %s: Rank(%d), LocalPos(%.1f, %.1f), WorldPos(%.1f, %.1f), Z(%d), Visible(%d), Opacity(%d)",
                    cardCount, identity.c_str(),
                    model ? model->getRank() : -1,
                    card->getPositionX(), card->getPositionY(),
                    worldPos.x, worldPos.y,
                    card->getLocalZOrder(), card->isVisible(), card->getOpacity());
            }
        }// 容器内无卡牌，打印提示
        if (cardCount == 0) log("  -> No CardView found in this container.");
        };

    checkContainer(playField, "PLAY_FIELD (Green)");
    checkContainer(stackArea, "STACK_AREA (Blue)");

    log("Checking Scene Direct Children...");
    for (auto& child : scene->getChildren()) {
        if (dynamic_cast<CardView*>(child)) {
            log("  [WARNING] CardView found directly on HelloWorld Scene! Pos: %.1f, %.1f",
                child->getPositionX(), child->getPositionY());
        }
    }

    log("================== [CARD HIERARCHY DEBUG] END ====================");
}