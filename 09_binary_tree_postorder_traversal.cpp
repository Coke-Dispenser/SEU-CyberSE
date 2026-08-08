#include <iostream>
#include<ctime>
#include<cmath>
#include<stack>
using namespace std;

struct node
{
	int data;
	node* parent = nullptr;
	node* LC = nullptr;
	node* RC = nullptr;
};
stack<pair<node*, int> > s;
class BinaryTree
{
	node* root;
public:
	BinaryTree(int depth)
	{
		int Max = 0;
		while (Max != depth)
		{
			root = new node;
			root->data = rand() % 100 + 1;
			construct(depth, 1, root, Max);
			cout << "尝试生成二叉树" << endl;
		}
	}
	node* getroot()
	{
		return root;
	}
	void construct(int depth, int d, node* n, int& Max)
	{
		Max = max(d, Max);
		n->data = rand() % 100 + 1;
		if (d < depth)
		{
			if (rand() % 2 == 0)
			{
				n->LC = new node;
				n->LC->parent = n;
				construct(depth, d + 1, n->LC, Max);
			}
			if (rand() % 2 == 0)
			{
				n->RC = new node;
				n->RC->parent = n;
				construct(depth, d + 1, n->RC, Max);
			}
		}
	}
	void DFS(node* root, int depth)
	{
		if (root)
		{
			if (root->LC != nullptr)
				DFS(root->LC, depth + 1);
			if (root->RC != nullptr)
				DFS(root->RC, depth + 1);
			cout << "数据为" << root->data << endl;
		}
	}
	void DFSstack()
	{
		node* p = root;
		while (!s.empty() || p != nullptr)
		{
			while (p != nullptr)
			{
				s.push(make_pair(p, 1));
				p = p->LC;
			}
			if (s.top().second == 1 && s.top().first->RC != nullptr)
			{
				p = s.top().first;
				s.top().second = 0;
				p = p->RC;
			}
			else
			{
				cout << "数据为" << s.top().first->data << endl;
				s.pop();
				p = nullptr;
			}
		}
	}
};
int main()
{
	srand(350234);
	int depth;
	cin >> depth;
	BinaryTree T(depth);
	T.DFS(T.getroot(), 1);
	cout << endl;
	T.DFSstack();
	return 0;
}
