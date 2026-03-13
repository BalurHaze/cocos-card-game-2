//CardView.cpp
#include "CardView.h"
#include "models/CardModel.h" // 确保引入CardModel头文件

USING_NS_CC;

// ========== 原有create实现（保留） ==========
CardView* CardView::create(CardModel* model,
    const std::string& bigNum,
    const std::string& smallNum,
    const std::string& suit)
{
    CardView* ret = new CardView();
    if (ret && ret->init(model, bigNum, smallNum, suit))
    {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

// ========== 原有init实现（保留） ==========
bool CardView::init(CardModel* model,
    const std::string& bigNum,
    const std::string& smallNum,
    const std::string& suit)
{
    if (!Node::init())
        return false;

    _model = model;

    auto cardFace = Sprite::create("card_general.png");
    if (!cardFace) {
        delete _model;
        return false;
    }

    Size cardSize = cardFace->getContentSize();
    this->setContentSize(cardSize);
    this->setAnchorPoint(Vec2(0.5, 0.5));
    this->ignoreAnchorPointForPosition(false);

    Vec2 center(cardSize.width / 2, cardSize.height / 2);
    cardFace->setPosition(center);
    addChild(cardFace);

    auto bigSprite = Sprite::create(bigNum);
    if (bigSprite) {
        bigSprite->setPosition(center + Vec2(0, -20));
        addChild(bigSprite);
    }

    auto smallSprite = Sprite::create(smallNum);
    if (smallSprite) {
        smallSprite->setPosition(center + Vec2(-60, 100));
        addChild(smallSprite);
    }

    auto suitSprite = Sprite::create(suit);
    if (suitSprite) {
        suitSprite->setPosition(center + Vec2(60, 100));
        addChild(suitSprite);
    }

    return true;
}

// ========== 原有getModel实现（保留） ==========
CardModel* CardView::getModel()
{
    return _model;
}

// ========== 原有hideCard实现（保留） ==========
void CardView::hideCard()
{
    this->setVisible(false);
    if (_model) {
        _model->visible = false; // 确保CardModel有visible成员
    }
}

// ========== 原有showCard实现（保留） ==========
void CardView::showCard()
{
    this->setVisible(true);
    if (_model) {
        _model->visible = true;
    }
}

// ========== 原有析构函数（保留） ==========
CardView::~CardView() {
    if (_model) {
        delete _model;
        _model = nullptr;
    }
}

// ========== 补充来源标记的实现 ==========
void CardView::setIsPlayFieldCard(bool val) {
    _isPlayFieldCard = val;
}

bool CardView::isPlayFieldCard() const {
    return _isPlayFieldCard;
}