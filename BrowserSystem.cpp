#include <iostream>
#include "BrowserSystem.h"

using namespace std;

void BrowserSystem::VisitPage()
{
    Page p;

    cout << "请输入网页标题：";
    cin >> p.title;

    cout << "请输入网址：";
    cin >> p.url;

    currentPage = p;

    backStack.Push(p);

    historyQueue.EnQueue(p);

    cout << "访问成功：" << p.title << endl;
}

void BrowserSystem::Back()
{
    Page p;

    if (backStack.Size() <= 1)
    {
        cout << "无法后退！" << endl;
        return;
    }

    backStack.Pop(p);

    forwardStack.Push(p);

    backStack.GetTop(currentPage);

    cout << "当前页面：" << currentPage.title << endl;
}

void BrowserSystem::Forward()
{
    Page p;

    if (forwardStack.Empty())
    {
        cout << "无法前进！" << endl;
        return;
    }

    forwardStack.Pop(p);

    backStack.Push(p);

    currentPage = p;

    cout << "当前页面：" << currentPage.title << endl;
}

void BrowserSystem::ShowHistory()
{
    historyQueue.Display();
}

// 功能：把当前正在看的网页加进收藏夹
void BrowserSystem::AddToBookmark()
{
    // 你的 Page 结构体默认构造里给 title 赋空或者你可以直接判断它是否有网址
    if (currentPage.url == "")
    {
        cout << "当前没有正在浏览的网页，无法收藏！" << endl;
        return;
    }

    // 题目要求：用 title 作为 Key 查找是否已经收藏过
    if (bookmarkTable.Search(currentPage.title))
    {
        cout << "提示：该网页已经存在于收藏夹中！" << endl;
        return;
    }

    // 如果没收藏过，就调你写好的 Insert 函数塞进哈希表
    bookmarkTable.Insert(currentPage);
    cout << "网页 [" << currentPage.title << "] 已成功加入收藏夹！" << endl;
}

// 功能：展示收藏夹里所有的内容
void BrowserSystem::ShowBookmarks()
{
    // 直接调用你已经在 HashTable.h 里写好的 Display()
    bookmarkTable.Display();
}

void BrowserSystem::UpdateHistoryTitle() {
    string url, newTitle;
    cout << "请输入要修改的网址(URL)：";
    cin >> url;
    cout << "请输入新的标题：";
    cin >> newTitle;

    // 让后退栈、前进栈、队列各自在内部用 for/while 循环去改，简单明了
    backStack.UpdateTitle(url, newTitle);
    forwardStack.UpdateTitle(url, newTitle);
    historyQueue.UpdateTitle(url, newTitle);

    cout << "修改成功！" << endl;
}
void BrowserSystem::DeleteHistory() {
    string url;
    cout << "请输入要删除的历史网址(URL)：";
    cin >> url;

    // 分别呼叫三个地方，让它们自己在内部用最基础的方法删掉
    backStack.RemoveByURL(url);
    forwardStack.RemoveByURL(url);
    historyQueue.RemoveByURL(url);

    cout << "同步删除历史成功！" << endl;
}

// 核心功能：把数据写进 txt 文本
void BrowserSystem::SaveToFile()
{
    // 1. 保存历史队列到 history.txt
    ofstream hOut("history.txt");
    if (hOut.is_open())
    {
        QNode* p = historyQueue.GetFirstNode();
        while (p != NULL)
        {
            // 标题和网址中间用空格隔开，一行一条，像 cout 一样简单
            hOut << p->data.title << " " << p->data.url << endl;
            p = p->next;
        }
        hOut.close();
    }

    // 2. 保存收藏夹哈希表到 bookmarks.txt
    ofstream bOut("bookmarks.txt");
    if (bOut.is_open())
    {
        HashNode** table = bookmarkTable.GetTable();
        for (int i = 0; i < HASHSIZE; i++)
        {
            HashNode* p = table[i];
            while (p != NULL)
            {
                bOut << p->data.title << " " << p->data.url << endl;
                p = p->next;
            }
        }
        bOut.close();
    }
}

// 核心功能：从 txt 文本把数据读出来
void BrowserSystem::LoadFromFile()
{
    // 1. 从 history.txt 读取历史
    ifstream hIn("history.txt");
    if (hIn.is_open())
    {
        Page p;
        // 像 cin 一样，只要能读到标题和网址，就不断塞进队列和后退栈
        while (hIn >> p.title >> p.url)
        {
            historyQueue.EnQueue(p);
            backStack.Push(p);
            currentPage = p; // 让最后一条记录变成当前页面
        }
        hIn.close();
    }

    // 2. 从 bookmarks.txt 读取收藏夹
    ifstream bIn("bookmarks.txt");
    if (bIn.is_open())
    {
        Page p;
        while (bIn >> p.title >> p.url)
        {
            bookmarkTable.Insert(p);
        }
        bIn.close();
    }
}