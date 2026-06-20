#pragma once

#include <string>
#include "Page.h"
#include<iostream>
using namespace std;

#define HASHSIZE 10

struct HashNode
{
    Page data;
    HashNode* next;
};

class HashTable
{
private:
    HashNode* table[HASHSIZE];

public:
    HashTable()
    {
        for (int i = 0; i < HASHSIZE; i++)
        {
            table[i] = NULL;
        }
    }
    int Hash(string key)
    {
        int sum = 0;

        for (int i = 0; i < key.length(); i++)
        {
            sum += key[i];
        }

        return sum % HASHSIZE;
    }
    void Insert(Page p)
    {
        int index = Hash(p.title);

        HashNode* s = new HashNode;

        s->data = p;

        s->next = table[index];

        table[index] = s;
    }
    bool Search(string title)
    {
        int index = Hash(title);

        HashNode* p = table[index];

        while (p != NULL)
        {
            if (p->data.title == title)
            {
                return true;
            }

            p = p->next;
        }

        return false;
    }
    void Display()
    {
        cout << "\n===== 收藏夹 =====" << endl;

        for (int i = 0; i < HASHSIZE; i++)
        {
            HashNode* p = table[i];

            if (p != NULL)
            {
                cout << " tong[" << i << "]: " << endl;
                ;
                while (p != NULL)
                {
                    cout << p->data.title
                        << "  "
                        << p->data.url
                        << endl;

                    p = p->next;
                }
            }
        }
    }
    HashNode** GetTable() { return table; }
};