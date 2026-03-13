// CardController.h
#pragma once
#include "managers/UndoManager.h"

class CardView;

class CardController {
public:
    CardController(UndoManager* undo);
    bool tryMatch(CardView* playCard, CardView* stackCard);
    void undo(CardView* playCard, CardView* stackCard);

private:
    UndoManager* _undoManager = nullptr; // 声明成员变量
};