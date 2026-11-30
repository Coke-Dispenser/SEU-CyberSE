#include<iostream>
#include<ctime>
using namespace std;
#define LIST_INIT_SIZE 50
#define LISTINCREMENT 10
class InitList      //顺序表
{
public:
	int* elem; 
	int length;
	int listsize;
	InitList() :length(0), listsize(LIST_INIT_SIZE)
	{
		elem = new int[LIST_INIT_SIZE];
		if (!elem) throw"ERROR";
	}
	void ListInsert(int e)   //插入
	{
		if (length >= listsize)
		{
			int* newbase;
			newbase = (int*)realloc(elem, (listsize + LISTINCREMENT) * sizeof(int));
			if (!newbase) throw"EEROR";
			elem = newbase;
			listsize += LISTINCREMENT;
		}
		int* p = &elem[length - 1];
		for (; p >= elem; --p)
		{
			*(p + 1) = *p;
		}
		*elem = e;
		++length;
	}
	void ListDelete(int i)  //删除
	{
		if (i<1 || i>length + 1) throw"ERROR";
		int* q = &(elem[i]);
		int* p = elem + length - 1;
		for (; q < p; q++)
		{
			*(q - 1) = *q;
		}
		--length;
	}
	int LocatedElem(int e)    
	{
		int* p = elem; int i = 1;
		for (; p < elem + length - 1; p++, i++)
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
			cout << ',' << *p++;
		}
		cout << ']' << endl;
	}
	void Merge(int* n,int len)  //合并
	{

		int* newbase; int deleteN = 0; int flag = 0;
		newbase = (int*)realloc(elem, (listsize + len) * sizeof(int));
		if (!newbase) throw"EEROR";
		elem = newbase;
		listsize += len;
		int* r = elem + length - 1;
		length += len;
		int* p = elem + length - 1; int* q = nullptr;
		if (n != nullptr)
		{
			q = n + len - 1;
		}
		else
			throw"EEROR";
		while (p >elem)
		{
			if (*r >= *q)
			{
				*p = *r;
				if (r == elem)
				{
					p--;
					while (q >= n)
					{
						*p = *q;
						q--; p--;
					}
					return;
				}
				r--; p--;
			}
			if (*r < *q)
			{
				if (q == n)
				{
					p--;
					while (r >= elem)
					{
						*p = *r;
						r--; p--;
					}
					return;
				}
				*p = *q;
				q--; p--;
			}
		}
	}
};
struct node
{
	int data;
	node* next;
};
class LinkList   //链表
{
	node* head;
public:
	LinkList()
	{
		head = new node;
		head->next = nullptr;
	}
	void Insert(int n)  //插入
	{
		node* p = head;
		p->data = n;
		head = new node;
		head->next = p;
	}
	bool LocateAndDelete(int n)
	{
		node* p = head;
		while (p->next != nullptr)
		{
			if (p->next->data == n)
			{
				node* q = p->next;
				p->next = q->next;
				delete q;
				return false;
			}
			p = p->next;
		}
		return true;
	}
	void output()
	{
		node* p = head;
		while (p->next != nullptr)
		{
			cout << p->next->data<<'-';
			p = p->next;
		}
	}
};
int main()
{
	srand(time(0));
	cout << "有序顺序表合并" << endl;
	InitList a; int suma = 1000;
	InitList b; int sumb = 1000;
	for (int i = 0; i < 50; i++)
	{
		suma -= rand() % 50 + 1;
		a.ListInsert ( suma);
	}
	for (int i = 0; i < 100; i++)
	{
		sumb -= rand() % 50 + 1;
		b.ListInsert(sumb);
	}
	cout << "表一" << endl;
	a.output();
	cout << "表二" << endl;
	b.output();
	cout << "合并后" << endl;
	a.Merge(b.elem,b.length);
	a.output();
	cout << "链表实现"<<endl;
	int randlist[100];
	for (int i = 0; i < 100; i++)
	{
		randlist[i] = rand() % 50 + 1;
	}
	LinkList List;
	for (int i = 0; i < 100; i++)
	{
		if (!List.LocateAndDelete(randlist[i]))
		{
			List.output();
			cout << endl;
			continue;
		}
		else
		{
			List.Insert(randlist[i]);
		}
		List.output();
		cout << endl;
	}
	return 0;
}