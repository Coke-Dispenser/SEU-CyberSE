#include <iostream>
#include<ctime>
using namespace std;
struct node
{
	int data;
	node* lchild = nullptr;
	node* rchild = nullptr;
	bool ltag;
	bool rtag;
};
class threadtree
{
public:
	node* thrt;
	node* pre;
	node* root;
	threadtree(int depth)
	{
		root = new node;
		construct(depth, 1, root);
		inorderthreading();
		pre->rchild = nullptr;
		pre->rtag = 1;

	}
	void inthreading(node* p)
	{
		if (p)
		{
			inthreading(p->lchild);
			if (!p->lchild) { p->lchild = pre; p->ltag = 1; }
			if (!pre->rchild) { pre->rchild = p; pre->rtag = 1; }
			pre = p;
			inthreading(p->rchild);
		}
	}
	void inorderthreading()
	{
		thrt = new node;
		pre = thrt;
		thrt->ltag = 1;
		thrt->ltag = 0;
		inthreading(root);

	}
	void construct(int depth, int d, node* n)
	{
		n->data = rand() % 100 + 1;
		n->ltag = 0;
		n->rtag = 0;
		if (d < depth)
		{
			if (rand() % 2 == 0)
			{
				n->lchild = new node;
				construct(depth, d + 1, n->lchild);
			}
			if (rand() % 2 == 0)
			{
				n->rchild = new node;
				construct(depth, d + 1, n->rchild);
			}
		}
	}
	void inorderoutput(node* n)
	{
		if (n->lchild && n->ltag == 0) inorderoutput(n->lchild);
		cout << n->data << ' ';
		if (n->rchild && n->rtag == 0) inorderoutput(n->rchild);
	}
	node* first(node* n)
	{
		while (n->ltag == 0)
			n = n->lchild;
		return n;
	}
	void inorderthreadoutput()
	{
		node* p = thrt->rchild;
		while (p)
		{
			cout << p->data << ' ';
			if (p->rtag == 1)
			{
				p = p->rchild;
			}
			else
			{
				p = first(p->rchild);
			}
		}

	}
};
int main()
{
	srand(time(0));
	threadtree T(20);
	cout << "中序遍历" << endl;;
	T.inorderoutput(T.root);
	cout << endl;
	cout << "线索中序遍历" << endl;
	T.inorderthreadoutput();
	return 0;
}