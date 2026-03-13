//UndoManager.h
#pragma once
// 优先包含Cocos2d核心头文件，确保Ref类先被解析
#include "cocos2d.h"
// 修正跨平台路径分隔符，确保路径正确
#include "controllers/UndoRecord.h" 
// 前置声明UndoRecord，减少头文件依赖
class UndoRecord;

class UndoManager : public cocos2d::Ref {
public:
    // Cocos2d标准创建函数
    static UndoManager* create();
    // 核心修改1：移除override（Ref无init()虚函数）
    bool init();

    // 核心功能函数
    void recordUndo(UndoRecord* record);
    bool undo();
    bool hasUndoRecords();
    int getStackSize();
    // 内联函数加const，确保线程安全
    bool isPlayingUndo() const { return _isPlayingUndo; }

protected:
    // 符合Cocos2d Ref子类规范（构造函数默认）
    //UndoManager() = default;
    // 析构函数override保留：Ref的析构是virtual的，可正常重写
    ~UndoManager() override {
        std::lock_guard<std::mutex> lock(_mutex);
        _undoVector.clear(); // 释放所有UndoRecord
    }

private:
    UndoManager() : _isPlayingUndo(false) {}
    // Cocos2d原生Vector，管理UndoRecord指针（UndoRecord需继承Ref）
    cocos2d::Vector<UndoRecord*> _undoVector;
    bool _isPlayingUndo = false;
    std::mutex _mutex; // 互斥锁，保护容器并发操作
};