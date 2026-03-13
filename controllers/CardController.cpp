//CardController.cpp
#include "CardController.h"
#include "views/CardView.h"
#include "models/CardModel.h"
#include "managers/UndoManager.h"

USING_NS_CC;
//初始化关联撤销管理器
CardController::CardController(UndoManager* undo) {
    _undoManager = undo;
}
//匹配逻辑校验
bool CardController::tryMatch(CardView* playCard, CardView* stackCard) {
    if (!playCard || !stackCard) {
        log("tryMatch failed: playCard/stackCard is null!");
        return false;
    }

    auto playModel = playCard->getModel();
    auto stackModel = stackCard->getModel();
    if (!playModel || !stackModel) {
        log("tryMatch failed: playModel/stackModel is null!");
        return false;
    }

    int playRank = playModel->getRank();
    int stackRank = stackModel->getRank();
    log("tryMatch: playRank=%d, stackRank=%d, diff=%d", playRank, stackRank, abs(playRank - stackRank));

    if (abs(playRank - stackRank) != 1) {
        log("tryMatch failed: rank diff is not 1!");
        return false;
    }

    return true;
}
//撤销控制
void CardController::undo(CardView* playCard, CardView* stackCard) {
    if (!_undoManager || !_undoManager->hasUndoRecords() || _undoManager->isPlayingUndo()) {
        log("CardController undo failed: no undo records or undo is playing");
        return;
    }

    bool undoSuccess = _undoManager->undo();
    if (undoSuccess) {
        if (playCard) playCard->showCard();
        if (stackCard) stackCard->showCard();
    }
}