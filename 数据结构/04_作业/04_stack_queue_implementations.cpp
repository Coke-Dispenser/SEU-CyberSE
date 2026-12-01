#include<iostream>
#include<ctime>
using namespace std;
class SqListStack
{
	int* top;
	int* base;
	int size = 30;
public:
	SqListStack()
	{
		base = new int[size];
		if (!base) return;
		top = base;
	}
	void push(int i)
	{
		if (top - base >= size)
		{
			base = (int*)realloc(base, (size + 10)*sizeof(int));
			if (!base) return;
			top = base + size;
			size += 10;
		}
		*top = i;
		top++;
	}
	int pop()
	{
		if (top == base) return 0;
		top--;
		int i = *top;
		return i;
	}
};
struct node
{
	int data;
	node* next;
};
class LinkListStack
{
	node* top;
public:
	LinkListStack()
	{
		top = new node;
		if (!top) return;
		top->next = nullptr;
	}
	void push(int i)
	{
		node* p = new node;
		p->data = i;
		p->next = top->next;
		top->next = p;
	}
	int pop()
	{
		if (top->next == nullptr) return 0;
		node* p = top->next;
		int i = p->data;
		top->next = top->next->next;
		delete p;
		return i;
	}
};
class SqQueue
{
	int* base;
	int front;
	int rear;
	const int size = 31;
public:
	SqQueue()
	{
		base = new int[size];
		if (!base) return;
		front = rear = 0;
	}
	void EnQueue(int i)
	{
		if ((rear + 1) % size == front) return;
		base[rear] = i;
		rear = (rear + 1) % size;
	}
	int DeQueue()
	{
		if (rear == front) return 0;
		int i = base[front];
		front = (front + 1) % size;
		return i;
	}

};
class LinkListQueue
{
	node* rear;
	node* front;
public:
	LinkListQueue()
	{
		rear = new node;
		if (!rear) return;
		front = rear;
		front->next = nullptr;
	}
	void EnQueue(int i)
	{
		node* p = new node;
		p->data = i;
		p->next = nullptr;
		rear->next = p;
		rear = p;
	}
	int DeQueue()
	{
		if (rear == front) return 0;
		node* p = front->next;
		int i =p->data;
		front->next = p->next;
		if (rear == p) rear = front;
		delete p;
		return i;
	}
};
int main()
{
	srand(time(0));
	SqListStack A;
	LinkListStack B;
	SqQueue C;
	LinkListQueue D;
	int arr[200];
	for (int i = 0; i < 200; i++)
	{
		arr[i] = rand() % 100 + 1;
	}
	for (int i = 0; i < 200; i++)
	{
		if (arr[i] > 40)
		{
			A.push(arr[i]);
			B.push(arr[i]); 
			C.EnQueue(arr[i]); 
			D.EnQueue(arr[i]);
		}
		else
		{
			int temp;
			if ((temp = A.pop(), temp))
				cout << temp << "出栈" << '\t';
			if ((temp = B.pop(), temp))
				cout << temp << "出栈" << '\t';
			if ((temp = C.DeQueue(), temp))
				cout << temp << "出队" << '\t';
			if ((temp = D.DeQueue(), temp))
				cout << temp << "出队" << '\t';
			cout << endl;
		}
	}
	return 0;
}