#include <iostream>
#include "BrowserSystem.h"
using namespace std;

int main()
{
   
    BrowserSystem bs;

    int choice;

    while (true)
    {
        cout << "\n====== 浏览器管理系统 ======\n";
        cout << "1.访问网页\n";
        cout << "2.后退\n";
        cout << "3.前进\n";
        cout << "4.查看历史记录\n";
        cout << "5.收藏当前网页\n";
        cout << "6.查看收藏夹\n";
        cout << "7.修改历史网页标题\n"; // 新加的提示
        cout << "8.同步删除特定历史\n"; // 新加的提示
        cout << "0.退出\n";

        cout << "请选择：";
        cin >> choice;

        switch (choice)
        {
        case 1:
            bs.VisitPage();
            break;

        case 2:
            bs.Back();
            break;

        case 3:
            bs.Forward();
            break;

        case 4:
            bs.ShowHistory();
            break;

        case 5:
            bs.AddToBookmark();
            break;

        case 6:
            bs.ShowBookmarks();
            break; 

        case 7:
            bs.UpdateHistoryTitle(); // 对应修改标题
            break;

        case 8:
            bs.DeleteHistory();      // 对应同步删除历史
            break;

        case 0:
            return 0;

        default:
            cout << "输入错误！" << endl;
        }
    }
}