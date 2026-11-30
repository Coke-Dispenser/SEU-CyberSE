#include <iostream>
#include<ctime>
#include<cmath>
using namespace std;
class BinaryTree
{
public:
	int* T;
	int length;
	BinaryTree(int depth)
	{
		length = (1 << depth - 1) - 1 + rand() % (1 << depth - 1) + 1;
		T = new int[length];
		for (int i = 0; i < length; i++)
		{
			T[i] = rand() % 100 + 1;
		}
		cout << length << endl;
	}
	int parent(int e)
	{
		if (e == 0) return 0;
		return (e - 1) / 2;
	}
	int LeftChild(int e)
	{
		if ((e + 1) * 2 - 1 > length) return 0;
		return (e + 1) * 2 - 1;
	}
	int RightChild(int e)
	{
		if ((e + 1) * 2 > length) return 0;
		return (e + 1) * 2;
	}
	int LeftSibling(int e)
	{
		return e - 1;
	}
	int RightSibling(int e)
	{
		if (e + 1 > length) return 0;
		return e + 1;
	}
};
struct node
{
	int data;
	node* parent = nullptr;
	node* LC = nullptr;
	node* RC = nullptr;
};
class BinaryTreeRAND
{
public:
	node* root;
	BinaryTreeRAND(int depth)
	{
		root = new node;
		root->data = rand() % 100 + 1;
		construct(depth, 1, root);
	}
	void construct(int depth, int d, node* n)
	{
		n->data = rand() % 100 + 1;
		if (d < depth)
		{
			if (rand() % 2 == 0)
			{
				n->LC = new node;
				n->LC->parent = n;
				construct(depth, d + 1, n->LC);
			}
			if (rand() % 2 == 0)
			{
				n->RC = new node;
				n->RC->parent = n;
				construct(depth, d + 1, n->RC);
			}
		}
	}
};
int main()
{
	srand(time(0));
	int depth;
	cin >> depth;
	BinaryTree T(depth);
	int e = rand() % T.length;
	cout << T.parent(e) << ' ' << T.LeftChild(e) << ' ' << T.RightChild(e) << ' '
		<< T.LeftSibling(e) << ' ' << T.RightSibling(e) << endl;
	BinaryTreeRAND t(depth);
	return 0;
}
