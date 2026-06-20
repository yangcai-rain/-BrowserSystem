#pragma once
#include <iostream>
using namespace std;
#define MAXSIZE 100
#include "Page.h"
typedef Page ElemType;

struct SeqStack
{
private:
	ElemType data[100];
	int top;
public:
	SeqStack()
	{
		top = -1;
	}
	bool Empty()
	{
		return top == -1;
	}
	bool Push(ElemType x)
	{
		if (top ==MAXSIZE - 1)
		{
			return false;
		}
		data[++top] = x;
		return true;
	}
	bool Pop(ElemType &x)
	{
		if (Empty())
		return false;
		x = data[top--];
		return true;
	}
	bool GetTop(ElemType& x)
	{
		if (Empty())
			return false;
		x = data[top];
		return true;
	}
	int Size()
	{
		return top + 1;
	}

	void RemoveByURL(string url) {
		for (int i = 0; i <= top; i++) {
			if (data[i].url == url) {
				// 后面的元素全部往前挪一格
				for (int j = i; j < top; j++) {
					data[j] = data[j + 1];
				}
				top--; // 栈高度减1
				i--;   // 当前位置换了新元素，后退一步防止漏检
			}
		}
	}

	// 挨个看数组里谁的网址对上了，直接改掉它的标题
	void UpdateTitle(string url, string newTitle) {
		for (int i = 0; i <= top; i++) {
			if (data[i].url == url) {
				data[i].title = newTitle;
			}
		}
	}


};