#pragma once
#include "cocos2d.h"
#include "controllers/CardController.h"
#include "managers/UndoManager.h"
#include "utils/DebugUtils.h"

USING_NS_CC;

class HelloWorld : public cocos2d::Scene
{
public:
    static cocos2d::Scene* createScene();
    virtual bool init() override;
    void menuCloseCallback(cocos2d::Ref* pSender);
    CREATE_FUNC(HelloWorld);

private:
    // 声明所有新增的成员函数
    ActionInterval* createCardMoveAction(Vec2 targetPos, float duration);
    ActionInterval* createCardClickFeedback();
    int generateCardId();
    int parseCardRank(const std::string& path);
    int parseCardSuitType(const std::string& suit);
    CardView* addCard(Node* parent, const std::string& bigPath, const std::string& smallPath, const std::string& suit, Vec2 pos, bool isPlayFieldCard);
    void addPlayFieldCardTouch(CardView* card);
    void addTouch(CardView* card);
    void setAsRightCard(CardView* card);
    Node* createUndoButtonUI();
    void bindUndoTouchEvents(Node* btnContainer);
    void createUndoButton();
    void updateUndoButtonState(Node* undoButton);
    bool initManagers();
    void initGameAreas();
    void initCardPositions();
    void initAllCards();
    void createUndoRecordForPlayCard(CardView* playCard, CardView* prevRightCard);
    void executeCardMoveAnimation(CardView* playCard, CardView* prevRightCard);
    void onPlayFieldCardClicked(CardView* playCard);
    void onLeftCardClicked(CardView* card);

private:
    CardController* _cardController;
    UndoManager* _undoManager;
    Node* stackArea;
    CardView* rightCard;
    int _zCounter;
    bool _isSwapping;
    Vec2 _leftPosArray[3];
    Vec2 rightPos;
    cocos2d::Vector<CardView*> leftCards;
};