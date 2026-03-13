//UndoManager.cpp
#include "UndoManager.h"
#include "controllers/UndoRecord.h" 
#include "views/CardView.h"
#include "cocos2d.h"
#include <mutex>

USING_NS_CC;

UndoManager* UndoManager::create() {
    auto manager = new (std::nothrow) UndoManager();
    if (manager) {
        manager->autorelease();
        return manager;
    }
    delete manager;
    return nullptr;
}

// ============================================
bool UndoRecord::init() {
    animDuration = 0.2f;// 默认动画时长0.2秒
	originalZOrder = 0;//渲染0层级
    originalIsPlayFieldCard = false;
    card = nullptr;
    originalParent = nullptr;
    originalPos = Vec2::ZERO;
    restoreCallback = nullptr;
    return true;
}

// ====================== create 静态方法实现 ======================
UndoRecord* UndoRecord::create() {
    auto record = new (std::nothrow) UndoRecord();
    if (record && record->init()) {
        record->autorelease();
        return record;
    }
    CC_SAFE_DELETE(record);
    return nullptr;
}
//存入一条撤销记录
void UndoManager::recordUndo(UndoRecord* record) {
    if (!record) {
        log("UndoManager::recordUndo failed: record is null!");// // 判断空指针
        return;
    }

    if (!record->card || !record->originalParent) {
        log("UndoManager::recordUndo failed: invalid card/parent pointer!");//判断是否合法
        return;
    }

    if (record->animDuration <= 0 || record->animDuration > 5.0f) {
        record->animDuration = 0.2f;//判断时长
    }

    std::lock_guard<std::mutex> lock(_mutex);//线程锁
    _undoVector.pushBack(record);//撤销栈
    log("UndoManager::recordUndo success, stack size: %d", (int)_undoVector.size());
}

bool UndoManager::undo() {
	std::lock_guard<std::mutex> lock(_mutex);//线程锁保护撤销操作
    if (_undoVector.empty() || _isPlayingUndo) {
        log("UndoManager::undo failed: stack empty or undo is playing");
        return false;
    }

    _isPlayingUndo = true;
	UndoRecord* record = _undoVector.back();//获取栈顶记录
    if (!record) {
        _isPlayingUndo = false;
        return false;
    }
	//获取卡牌对象，检查有效性
    CardView* card = record->card.get();
    if (!card || card->getReferenceCount() <= 0) {
        log("UndoManager::undo failed: card is released!");
        _undoVector.popBack();
        _isPlayingUndo = false;
        return false;
    }
	//停止所有动作，移除当前父节点（如果有），准备还原
    card->stopAllActions();
    if (card->getParent()) {
        card->removeFromParentAndCleanup(false);
    }
	//获取原始父节点，检查有效性
    Node* originalParent = record->originalParent.get();
    if (!originalParent || originalParent->getReferenceCount() <= 0) {
        log("UndoManager::undo failed: originalParent is released!");
        _undoVector.popBack();
        _isPlayingUndo = false;
        return false;
    }
	//渲染层级安全检查，添加到原始父节点
    int safeZOrder = clampf(record->originalZOrder, 0, 10000);
    originalParent->addChild(card, safeZOrder);
	//创建移动动画，动画完成后执行还原逻辑
    auto moveAction = MoveTo::create(record->animDuration, record->originalPos);
    auto completeAction = CallFunc::create([this, record, card]() {
        if (!card || card->getReferenceCount() <= 0) {
            _isPlayingUndo = false;
            return;
        }
		//恢复卡牌状态
        card->setIsPlayFieldCard(record->originalIsPlayFieldCard);
        card->setLocalZOrder(record->originalZOrder);

        if (record->restoreCallback) {
            record->restoreCallback();
        }
		//弹出撤销记录，避免并发问题
        if (!_undoVector.empty() && _undoVector.back() == record) {
            _undoVector.popBack();
            log("UndoManager::undo pop success, current size: %d", (int)_undoVector.size());
        }
		//完成撤销，重置状态
        _isPlayingUndo = false;
        log("UndoManager::undo completed successfully");
        });

    auto seq = Sequence::create(moveAction, completeAction, nullptr);
    if (seq) {
        card->runAction(seq);
    }
	else {//如果动画创建失败，直接还原状态
        card->setPosition(record->originalPos);
        _undoVector.popBack();
        _isPlayingUndo = false;
    }

    return true;
}

bool UndoManager::hasUndoRecords() {
    std::lock_guard<std::mutex> lock(_mutex);
    return !_undoVector.empty();
}

int UndoManager::getStackSize() {
    std::lock_guard<std::mutex> lock(_mutex);
	return (int)_undoVector.size();//获取当前撤销栈大小，记录数量
}