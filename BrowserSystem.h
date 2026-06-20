#pragma once
#include <fstream> // 新增：用于大一课设的文件读写，用于自动保存
#include "SeqStack.h"
#include "LinkQueue.h"
#include "Page.h"
#include "HashTable.h"
class BrowserSystem
{
private:

    SeqStack backStack;      // 后退栈

    SeqStack forwardStack;   // 前进栈

    LinkQueue historyQueue;  // 历史记录队列

    Page currentPage;        // 当前页面

    HashTable bookmarkTable; // 收藏夹
public:

    void VisitPage();

    void Back();

    void Forward();

    void ShowHistory();

    void AddToBookmark();   // 收藏当前网页

    void ShowBookmarks();   // 查看收藏夹

    void DeleteHistory();       // 对应删除历史

    void UpdateHistoryTitle();  // 对应修改标题

    void SaveToFile();   // 保存数据到文件

    void LoadFromFile(); // 从文件读取数据

    BrowserSystem()
    {
        // 你的原有初始化...
        LoadFromFile(); // 启动时，自动把上次保存的网址读出来
    }

    ~BrowserSystem()
    {
        SaveToFile(); // 只要按 0 退出系统，自动把现在的数据存进硬盘
    }
};