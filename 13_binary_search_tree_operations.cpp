#include<iostream>
using namespace std;
#define EQ(a, b) ((a) == (b))
#define LT(a, b) ((a) < (b))
struct node
{
	int data;
	node* lchild = nullptr;
	node* rchild = nullptr;
};
class BST
{
public:
	node* root = nullptr;
	node* parent = nullptr;
	void BSTInsert(int key) {
		if (!root) {
			root = new node;
			root->data = key;
			return;
		}
		parent = nullptr;
		if (BSTSearch(key, root) == nullptr) {
			node* p = new node;
			p->data = key;
			if (LT(key, parent->data)) parent->lchild = p;
			else parent->rchild = p;
		}
	}
	node* BSTSearch(int key, node* n)
	{
		if (!n || EQ(n->data, key))
			return n;
		parent = n;
		if (LT(n->data, key))
		{
			return BSTSearch(key, n->rchild);
		}
		else
		{
			return BSTSearch(key, n->lchild);
		}
	}
	void BSTDelete(int key) {
		parent = nullptr;
		node* p = BSTSearch(key, root);
		if (!p) return;

		node* q = nullptr;

		if (!p->rchild) {
			q = p->lchild;
		}
		else if (!p->lchild) {
			q = p->rchild;
		}
		else {
			node* r = p;
			q = p->rchild;
			while (q->lchild) {
				r = q;
				q = q->lchild;
			}
			if (r != p) {
				r->lchild = q->rchild;
				q->rchild = p->rchild;
			}
			q->lchild = p->lchild;
		}

		if (!parent) {
			root = q;
		}
		else if (parent->lchild == p) {
			parent->lchild = q;
		}
		else {
			parent->rchild = q;
		}

		delete p;
	}
	void InOrder(node* n) {
		if (n) {
			InOrder(n->lchild);
			cout << n->data << " ";
			InOrder(n->rchild);
		}
	}

};
int main() {
	BST tree;
	int data[] = { 45, 24, 53, 12, 37, 93, 30 };
	for (int i : data) tree.BSTInsert(i);
	cout << "ÖÐÐò: ";
	tree.InOrder(tree.root); cout << endl;
	cout << "É¾³ý 24" << endl;
	tree.BSTDelete(24);
	tree.InOrder(tree.root); cout << endl;
	cout << "É¾³ý 45²âÊÔroot" << endl;
	tree.BSTDelete(45);
	tree.InOrder(tree.root); cout << endl;
	return 0;
}