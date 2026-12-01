#include<stdlib.h>
#include<ctime>
#include<iostream>
#define LIST_INIT_SIZE 50
#define LISTINCREMENT 10
using namespace std;
class InitList
{
public:
	int* elem;
	int length;
	int listsize;
	InitList():length(0), listsize(LIST_INIT_SIZE)
	{
		elem = new int [LIST_INIT_SIZE];
		if (!elem) throw"ERROR";
	}
	void ListInsert( int e)
	{
		if (length >= listsize)
		{
			int* newbase;
			newbase = (int*)realloc(elem, (listsize + LISTINCREMENT) * sizeof(int));
			if (!newbase) throw"EEROR";
			elem = newbase;
			listsize += LISTINCREMENT;
		}
		int* p = &elem[length- 1];
		for (; p >=elem; --p)
		{
			*(p + 1) = *p;
		}
		*elem = e;
		++length;
	}
	void ListDelete(int i)
	{
		if (i<1 || i>length + 1) throw"ERROR";
		int* q = &(elem[i]);
		int* p = elem + length - 1;
		for (;q<p;q++)
		{
			*(q - 1) = *q;
		}
		--length;
	}
	int LocatedElem(int e)
	{
		int* p = elem; int i = 1;
		for (;p<elem+length-1;p++,i++)
		{
			if (*p == e)
				return i;
		}
		return 0;
	}
	void output()
	{
		int* p;
		p = elem;
		cout << '[' << *p++;
		while (p < elem + length)
		{
			cout << ',' << *p++ ;
		}
		cout << ']' << endl;
	}
};
int main()
{
	srand(time(0));
	int randlist[100];
	InitList List;
	for (int i = 0; i <100; i++)
	{
		randlist[i]= rand() % 50+1;
	}
	for (int i = 0; i <100; i++)
	{
		int j = List.LocatedElem(randlist[i]);
		if (j)
			List.ListDelete(j);
		else
			List.ListInsert(randlist[i]);
		cout << randlist[i] << endl;
		List.output();
	}
	return 0;
}