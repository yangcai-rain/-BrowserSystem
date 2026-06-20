#pragma once
#include"Page.h"
#pragma once
#include <iostream>


using namespace std;
typedef Page ElemType;
struct QNode
{
	ElemType data;
	QNode* next;
};


class LinkQueue
{
private:
    QNode* front;
    QNode* rear;

public:

    QNode* GetFirstNode() { return front->next; }
    LinkQueue()
    {
        front = rear = new QNode;
        front->next = NULL;
    }

    bool Empty()
    {
        return front == rear;
    }
    void EnQueue(ElemType x)
    {
        QNode* s = new QNode;

        s->data = x;
        s->next = NULL;

        rear->next = s;
        rear = s;
    }
    bool DeQueue(ElemType& x)
    {
        if (Empty())
            return false;

        QNode* p = front->next;

        x = p->data;

        front->next = p->next;

        if (rear == p)
            rear = front;

        delete p;

        return true;
    }


    void Display()
    {
        QNode* p = front->next;

        if (p == NULL)
        {
            cout << "暂无历史记录！" << endl;
            return;
        }

        cout << "\n===== 历史记录 =====" << endl;

        while (p != NULL)
        {
            cout << p->data.title
                << "  "
                << p->data.url
                << endl;

            p = p->next;
        }
    }

    void RemoveByURL(string url) {

        QNode* pre = front;

        QNode* p = front->next;

        while (p != NULL) {

            if (p->data.url == url) {
                pre->next = p->next;

            if (rear == p) {
                rear = pre;
            }

                QNode* temp = p;
                p = p->next;
                delete temp;
               
            }
            else {
                pre = p;
                p = p->next;
            }
        }
    }

    // 链表指针 p 一路往后走，对上网址就改标题
    void UpdateTitle(string url, string newTitle) {

        QNode* p = front->next;

        while (p != NULL) {

            if (p->data.url == url) {
                p->data.title = newTitle;

            }

            p = p->next; // 指针往后挪
        }
    }


};