// CardView.h
#pragma once
#include "cocos2d.h"

class CardModel;
using namespace cocos2d;

// 修复：明确继承 Node（而非直接 Ref），Node 已继承 Ref，无需重复处理
class CardView : public cocos2d::Node {
public:
    static CardView* create(CardModel* model, const std::string& bigNum, const std::string& smallNum, const std::string& suit);
    bool init(CardModel* model, const std::string& bigNum, const std::string& smallNum, const std::string& suit);
    CardModel* getModel();
    void hideCard();
    void showCard();
    void setIsPlayFieldCard(bool val);
    bool isPlayFieldCard() const;

    // 修复：删除错误的 override release 方法（Node/Ref 已实现，无需重写）
    // 如需自定义释放逻辑，改用析构函数或自定义方法

protected:
    CardView() = default;
    ~CardView() override; // Node 的析构是虚函数，可加 override

private:
    CardModel* _model = nullptr;
    bool _isPlayFieldCard = false;
};