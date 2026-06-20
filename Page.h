#pragma once
#include <string>
using namespace std;
struct Page
{
	string url;
	string title;
	string vistTime;
	int time;
	Page()
	{

		time = 1;
	}
};