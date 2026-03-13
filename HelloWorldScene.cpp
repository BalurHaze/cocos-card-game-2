//HelloWorldScene.cpp
#include "HelloWorldScene.h"
#include "views/CardView.h"
#include "models/CardModel.h"
#include "utils/IdGenerator.h"
#include "utils/DebugUtils.h"
#include "controllers/UndoRecord.h"
#include <string>

USING_NS_CC;
using namespace ui;

Scene* HelloWorld::createScene() {
    return HelloWorld::create();
}

// ====================== 动画函数 ======================
ActionInterval* HelloWorld::createCardMoveAction(Vec2 targetPos, float duration) {
    float safeDuration = duration <= 0 ? 0.2f : duration;
    auto move = MoveTo::create(safeDuration, targetPos);
    return move ? move : MoveTo::create(0.2f, targetPos);
}

ActionInterval* HelloWorld::createCardClickFeedback() {
    auto scaleUp = ScaleTo::create(0.05f, 1.1f);
    auto scaleDown = ScaleTo::create(0.05f, 1.0f);
    return Sequence::create(scaleUp, scaleDown, nullptr);
}

// ====================== 卡牌函数 ======================
int HelloWorld::generateCardId() {
    int id = IdGenerator::next();
    return id <= 0 ? rand() % 1000 + 1 : id;
}
// @brief 从图片路径解析卡牌点数（A~K）
// @param path 图片路径
// @return 点数 1~13
int HelloWorld::parseCardRank(const std::string& path) {
    if (path.find("_A") != std::string::npos) return 1;
    if (path.find("_2") != std::string::npos) return 2;
    if (path.find("_3") != std::string::npos) return 3;
    if (path.find("_4") != std::string::npos) return 4;
    if (path.find("_5") != std::string::npos) return 5;
    if (path.find("_6") != std::string::npos) return 6;
    if (path.find("_7") != std::string::npos) return 7;
    if (path.find("_8") != std::string::npos) return 8;
    if (path.find("_9") != std::string::npos) return 9;
    if (path.find("_10") != std::string::npos) return 10;
    if (path.find("_J") != std::string::npos) return 11;
    if (path.find("_Q") != std::string::npos) return 12;
    if (path.find("_K") != std::string::npos) return 13;
    return 1;
}

int HelloWorld::parseCardSuitType(const std::string& suit) {
    if (suit.find("spade") != std::string::npos) return 0;
    if (suit.find("heart") != std::string::npos) return 1;
    if (suit.find("club") != std::string::npos) return 2;
    if (suit.find("diamond") != std::string::npos) return 3;
    return 0;
}

// ====================== 卡牌创建======================
// @brief 创建并添加一张卡牌到场景
// @param parent 父节点
// @param bigPath 大图路径
// @param smallPath 小图路径
// @param suit 花色路径
// @param pos 位置
// @param isPlayFieldCard 是否为游戏区卡牌
// @return 创建好的卡牌视图
CardView* HelloWorld::addCard(Node* parent, const std::string& bigPath, const std::string& smallPath, const std::string& suit, Vec2 pos, bool isPlayFieldCard) {
    if (!parent) return nullptr;

    int id = generateCardId();
    int rank = parseCardRank(bigPath);
    int suitType = parseCardSuitType(suit);
    CardModel* model = new (std::nothrow) CardModel(id, rank, suitType);

    if (!model) return nullptr;
    auto card = CardView::create(model, bigPath, smallPath, suit);
    if (!card) { delete model; return nullptr; }

    card->setAnchorPoint(Vec2(0.5, 0.5));
    card->setPosition(pos);
    parent->addChild(card);
    card->setIsPlayFieldCard(isPlayFieldCard);
    isPlayFieldCard ? addPlayFieldCardTouch(card) : addTouch(card);

    return card;
}

// ====================== 触摸事件 ======================
void HelloWorld::addPlayFieldCardTouch(CardView* card) {
    if (!card) return;
    auto dispatcher = Director::getInstance()->getEventDispatcher();
    dispatcher->removeEventListenersForTarget(card);

    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);
    listener->onTouchBegan = [=](Touch* touch, Event* event) {
        auto target = static_cast<CardView*>(event->getCurrentTarget());
        if (!target) return false;
        Vec2 loc = target->convertToNodeSpace(touch->getLocation());
        Rect rect = Rect(0, 0, target->getContentSize().width, target->getContentSize().height);
        if (rect.containsPoint(loc)) { onPlayFieldCardClicked(target); return true; }
        return false;
        };
    dispatcher->addEventListenerWithSceneGraphPriority(listener, card);
}

void HelloWorld::addTouch(CardView* card) {
    if (!card) return;
    auto dispatcher = Director::getInstance()->getEventDispatcher();
    dispatcher->removeEventListenersForTarget(card);

    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);
    listener->onTouchBegan = [=](Touch* touch, Event* event) {
        auto target = static_cast<CardView*>(event->getCurrentTarget());
        if (!target) return false;
        Vec2 loc = target->convertToNodeSpace(touch->getLocation());
        Rect rect = Rect(0, 0, target->getContentSize().width, target->getContentSize().height);
        if (rect.containsPoint(loc)) { onLeftCardClicked(target); return true; }
        return false;
        };
    dispatcher->addEventListenerWithSceneGraphPriority(listener, card);
}

// ====================== 右侧卡牌设置 ======================
void HelloWorld::setAsRightCard(CardView* card) {
    if (!card) return;
    // 先降级旧的 rightCard,在 rightCard != card 之前
    if (rightCard && rightCard != card) {
        rightCard->setLocalZOrder(0);   // 降到普通层级
        rightCard->setOpacity(255);
    }
    _zCounter = std::min(++_zCounter, 10000);
    card->setLocalZOrder(_zCounter);
    card->setPosition(rightPos);
    card->setOpacity(255);
    rightCard = card;
}

// ====================== 撤销按钮======================
Node* HelloWorld::createUndoButtonUI() {
    auto visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();

    auto btn = LayerColor::create(Color4B(255, 255, 255, 255), 100, 50);
    btn->setTag(999);
    btn->setAnchorPoint(Vec2(0.5, 0.5));
    float x = origin.x + visibleSize.width - 120;
    float y = origin.y + visibleSize.height / 2;
    btn->setPosition(x, y);
    btn->setLocalZOrder(9999);
    this->addChild(btn);

    auto text = Label::createWithSystemFont("Undo", "Arial", 24);
    text->setTextColor(Color4B(0, 0, 0, 255));
    text->setPosition(btn->getContentSize() / 2);
    text->setTag(100);
    btn->addChild(text);
    return btn;
}
// @brief 绑定撤销按钮触摸事件（按下、抬起、取消）
// @param btnContainer 按钮容器
void HelloWorld::bindUndoTouchEvents(Node* btnContainer) {
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);

    listener->onTouchBegan = [=](Touch* touch, Event* event) {
        auto target = static_cast<LayerColor*>(event->getCurrentTarget());
        Vec2 pos = target->convertToNodeSpace(touch->getLocation());
        Rect rect = Rect(0, 0, target->getContentSize().width, target->getContentSize().height);
        if (rect.containsPoint(pos)) { target->setColor(Color3B(230, 230, 230)); return true; }
        return false;
        };

    listener->onTouchEnded = [this, btnContainer](Touch* touch, Event* event) {
        btnContainer->setColor(Color3B(255, 255, 255));
        if (!_undoManager) return;
        _undoManager->undo();
        updateUndoButtonState(btnContainer);
        };

    listener->onTouchCancelled = [=](Touch* touch, Event* event) {
        btnContainer->setColor(Color3B(255, 255, 255));
        };

    auto dispatcher = Director::getInstance()->getEventDispatcher();
    dispatcher->addEventListenerWithSceneGraphPriority(listener, btnContainer);
}
//创建按钮并绑定事件，更新按钮状态
void HelloWorld::createUndoButton() {
    auto btn = createUndoButtonUI();
    bindUndoTouchEvents(btn);
    updateUndoButtonState(btn);
}
//更新按钮
void HelloWorld::updateUndoButtonState(Node* undoButton) {
    if (!undoButton || !_undoManager) return;
    bool canUndo = _undoManager->hasUndoRecords() && !_undoManager->isPlayingUndo();

    if (canUndo) {
        undoButton->setColor(Color3B(255, 255, 255));
        undoButton->setOpacity(255);
    }
    else {
        undoButton->setColor(Color3B(200, 200, 200));
        undoButton->setOpacity(128);
    }
}

// ====================== 初始化======================
bool HelloWorld::initManagers() {
    _undoManager = UndoManager::create();
    if (!_undoManager) return false;
    _undoManager->retain();//防野指针崩溃
    _cardController = new (std::nothrow) CardController(_undoManager);
    return true;
}
// @brief 初始化游戏区和堆叠区
void HelloWorld::initGameAreas() {
    auto size = Director::getInstance()->getVisibleSize();
    auto playField = LayerColor::create(Color4B(0, 120, 0, 255), size.width, size.height * 0.7);
    playField->setPosition(0, size.height * 0.3);
    playField->setTag(100);
    playField->setLocalZOrder(10);
    this->addChild(playField);

    stackArea = LayerColor::create(Color4B(0, 0, 120, 255), size.width, size.height * 0.3);
    stackArea->setPosition(0, 0);
    stackArea->setTag(200);
    stackArea->setLocalZOrder(20);
    this->addChild(stackArea);
}
//初始化卡牌固定位置（下）
void HelloWorld::initCardPositions() {
    _leftPosArray[0] = Vec2(200, 150);
    _leftPosArray[1] = Vec2(350, 150);
    _leftPosArray[2] = Vec2(500, 150);
    rightPos = Vec2(800, 150);
}
//初始化所有卡牌，添加到对应区域，并设置触摸事件
void HelloWorld::initAllCards() {
    auto size = Director::getInstance()->getVisibleSize();
    auto playField = this->getChildByTag(100);
    auto stackArea = this->getChildByTag(200);

    addCard(playField, "number/big_black_K.png", "number/small_black_K.png", "suits/club.png", Vec2(300, size.height * 0.5), true);
    addCard(playField, "number/big_black_3.png", "number/small_black_3.png", "suits/club.png", Vec2(350, size.height * 0.4), true);
    addCard(playField, "number/big_black_3.png", "number/small_black_3.png", "suits/club.png", Vec2(900, size.height * 0.5), true);
    addCard(playField, "number/big_black_3.png", "number/small_black_3.png", "suits/club.png", Vec2(850, size.height * 0.4), true);
    addCard(playField, "number/big_black_2.png", "number/small_black_2.png", "suits/spade.png", Vec2(800, size.height * 0.3), true);
    addCard(playField, "number/big_red_3.png", "number/small_red_3.png", "suits/diamond.png", Vec2(400, size.height * 0.3), true);

    // Cocos Vector 用 pushBack() 替代 push_back()
    leftCards.pushBack(addCard(stackArea, "number/big_black_3.png", "number/small_black_3.png", "suits/spade.png", _leftPosArray[0], false));
    leftCards.pushBack(addCard(stackArea, "number/big_red_A.png", "number/small_red_A.png", "suits/heart.png", _leftPosArray[1], false));
    rightCard = addCard(stackArea, "number/big_black_4.png", "number/small_black_4.png", "suits/club.png", rightPos, false);
}

bool HelloWorld::init() {
    if (!Scene::init()) return false;

    _undoManager = nullptr;
    _cardController = nullptr;
    stackArea = nullptr;
    rightCard = nullptr;
    _zCounter = 100;
    _isSwapping = false;
    leftCards.clear();

    initManagers();
    initGameAreas();
    createUndoButton();
    initCardPositions();
    initAllCards();

    return true;
}

// ====================== 卡牌点击逻辑======================
void HelloWorld::createUndoRecordForPlayCard(CardView* playCard, CardView* prevRightCard) {
    if (!_undoManager) return;
    UndoRecord* record = UndoRecord::create();
    record->card = playCard;
    record->originalParent = playCard->getParent();
    record->originalPos = playCard->getPosition();
    record->originalZOrder = playCard->getLocalZOrder();
    record->originalIsPlayFieldCard = true;

    record->restoreCallback = [=]() {
        this->_isSwapping = false;
        this->rightCard = prevRightCard;
        playCard->setIsPlayFieldCard(true);
        this->addPlayFieldCardTouch(playCard);
        if (prevRightCard) prevRightCard->setOpacity(255);
        };
    _undoManager->recordUndo(record);
}
//执行动画：将 playCard 从游戏区移到堆叠区
void HelloWorld::executeCardMoveAnimation(CardView* playCard, CardView* prevRightCard) {
    Vec2 worldPos = playCard->getParent()->convertToWorldSpace(playCard->getPosition());
    Vec2 target = stackArea->convertToNodeSpace(rightPos);

    playCard->retain();
    playCard->removeFromParentAndCleanup(false);
    stackArea->addChild(playCard);
    playCard->setPosition(stackArea->convertToNodeSpace(worldPos));
    playCard->release();

    auto move = MoveTo::create(0.2f, target);
    auto finish = CallFunc::create([=]() {
        playCard->setIsPlayFieldCard(false);
        this->addTouch(playCard);
        if (prevRightCard) prevRightCard->setOpacity(100);
        this->setAsRightCard(playCard);
        this->_isSwapping = false;
        this->updateUndoButtonState(this->getChildByTag(999));
        });
    playCard->runAction(Sequence::create(move, finish, nullptr));
}
//点击游戏区卡牌，尝试匹配并移动到堆叠区（下）
void HelloWorld::onPlayFieldCardClicked(CardView* playCard) {
    if (!playCard || !rightCard || _isSwapping || !stackArea) return;
    if (!_cardController->tryMatch(playCard, rightCard)) return;

    _isSwapping = true;
    CardView* prevRight = rightCard;
    createUndoRecordForPlayCard(playCard, prevRight);
    executeCardMoveAnimation(playCard, prevRight);
}
//左侧堆叠卡牌点击与右侧卡牌交换位置
void HelloWorld::onLeftCardClicked(CardView* card) {
    if (!card || _isSwapping || card == rightCard) return;
    int index = -1;
    for (int i = 0; i < (int)leftCards.size(); i++) {
        if (leftCards.at(i) == card) { index = i; break; }
    }
    if (index == -1) return;

    _isSwapping = true;
    Vec2 oldPos = card->getPosition();
    CardView* oldRight = rightCard;
    Vec2 oldRightPos = oldRight ? oldRight->getPosition() : rightPos;
    int  oldRightZ = oldRight ? oldRight->getLocalZOrder() : 0;

    // 补全所有 UndoRecord 字段
    if (_undoManager) {
        UndoRecord* r = UndoRecord::create();
        r->card = card;
        r->originalParent = card->getParent();       
        r->originalPos = oldPos;
        r->originalZOrder = card->getLocalZOrder();  
        r->originalIsPlayFieldCard = false;               
        r->restoreCallback = [this, index, card, oldRight, oldPos, oldRightZ]() {
            // 还原 leftCards
            leftCards.replace(index, card);
            card->setPosition(oldPos);
            card->setLocalZOrder(0);
            // 还原 rightCard
            if (oldRight) {
                oldRight->setPosition(rightPos);
                oldRight->setLocalZOrder(oldRightZ);
                oldRight->setOpacity(255);
            }
            rightCard = oldRight;
            _isSwapping = false;
            };
        _undoManager->recordUndo(r);
    }

    // 不提前改 rightCard，等动画结束再改
    leftCards.replace(index, oldRight);
    // rightCard = card;  移到 finish 里

    if (oldRight) {
        // 降低 oldRight Z-order，避免遮挡
        oldRight->setLocalZOrder(0);
        oldRight->runAction(MoveTo::create(0.2f, oldPos));
    }

    auto move = MoveTo::create(0.2f, rightPos);
    auto finish = CallFunc::create([this, card]() {
        this->setAsRightCard(card);   // 这里设置 rightCard
        _isSwapping = false;
        updateUndoButtonState(this->getChildByTag(999));
        DebugUtils::printCardHierarchy(this, rightCard, leftCards, _isSwapping);
        });
    card->runAction(Sequence::create(move, finish, nullptr));
}


// ====================== 退出函数 ======================
void HelloWorld::menuCloseCallback(Ref* pSender) {
    Director::getInstance()->end();
    CC_SAFE_DELETE(_cardController);
    //退出时成对释放内存
    CC_SAFE_RELEASE_NULL(_undoManager);
}