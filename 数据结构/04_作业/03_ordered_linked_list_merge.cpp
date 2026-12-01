#include<iostream>
#include<ctime>
using namespace std;

struct node
{
	int data;
	node* next;
};
class LinkList
{
	node* head;
public:
	LinkList()
	{
		head = new node;
		head->next = nullptr;
	}
	void Insert(int n)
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
			cout << p->next->data << '-';
			p = p->next;
		}
		cout << endl;
	}
	node* gethead()
	{
		return head;
	}
	void sethead(node* p)
	{
		if (p != nullptr) head = p;
	}
	node* Merge(node* other)
	{
		if (head->next == nullptr) return other;
		if (other->next == nullptr) return head;
		node* p = head->next;
		node* q = other->next;
		node* newHead = new node;
		node* r = newHead;
		while (p != nullptr && q != nullptr)
		{
			if (p->data >= q->data)
			{
				r->next = p;
				p = p->next;
			}
			else
			{
				r->next = q;
				q = q->next;
			}
			r = r->next;
		}
		if (p != nullptr) r->next = p;
		else r->next = q;
		return newHead;
	}
};
int main()
{
	srand(time(0));
	cout << "有序链表合并" << endl;
	LinkList a; int suma = 0;
	LinkList b; int sumb = 0;
	for (int i = 0; i < 20; i++)
	{
		suma += rand() % 50 + 1;
		a.Insert(suma);
	}
	for (int i = 0; i < 20; i++)
	{
		sumb += rand() % 50 + 1;
		b.Insert(sumb);
	}
	cout << "表一" << endl;
	a.output();
	cout << "表二" << endl;
	b.output();
	cout << "合并后" << endl;
	LinkList c;
	c.sethead(a.Merge(b.gethead()));
	c.output();
	return 0;
}