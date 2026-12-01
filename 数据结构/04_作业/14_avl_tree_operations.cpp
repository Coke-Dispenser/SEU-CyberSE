#include <iostream>
#include <algorithm>
using namespace std;

struct node {
    int data;
    int height = 1;
    node* lchild = nullptr, * rchild = nullptr, * parent = nullptr;
};

class AVL {
public:
    node* root = nullptr;

    int GetHeight(node* n) { return n ? n->height : 0; }

    void UpdateHeight(node* n) {
        if (n) n->height = max(GetHeight(n->lchild), GetHeight(n->rchild)) + 1;
    }

    int GetBalance(node* n) {
        return n ? GetHeight(n->lchild) - GetHeight(n->rchild) : 0;
    }

    void LeftRotate(node* a) {
        node* b = a->rchild;
        a->rchild = b->lchild;
        if (b->lchild) b->lchild->parent = a;
        b->parent = a->parent;
        if (!a->parent) root = b;
        else if (a == a->parent->lchild) a->parent->lchild = b;
        else a->parent->rchild = b;
        b->lchild = a;
        a->parent = b;
        UpdateHeight(a);
        UpdateHeight(b);
    }

    void RightRotate(node* a) {
        node* b = a->lchild;
        a->lchild = b->rchild;
        if (b->rchild) b->rchild->parent = a;
        b->parent = a->parent;
        if (!a->parent) root = b;
        else if (a == a->parent->lchild) a->parent->lchild = b;
        else a->parent->rchild = b;
        b->rchild = a;
        a->parent = b;
        UpdateHeight(a);
        UpdateHeight(b);
    }

    void Rebalance(node* n) {
        while (n) {
            UpdateHeight(n);
            int balance = GetBalance(n);
            if (balance > 1) {
                if (GetBalance(n->lchild) < 0) LeftRotate(n->lchild);
                RightRotate(n);
            }
            else if (balance < -1) {
                if (GetBalance(n->rchild) > 0) RightRotate(n->rchild);
                LeftRotate(n);
            }
            n = n->parent;
        }
    }

    void BSTInsert(int key) {
        node* p = new node; p->data = key;
        if (!root) { root = p; return; }
        node* curr = root, * pre = nullptr;
        while (curr) {
            pre = curr;
            if (key < curr->data) curr = curr->lchild;
            else if (key > curr->data) curr = curr->rchild;
            else return;
        }
        p->parent = pre;
        if (key < pre->data) pre->lchild = p;
        else pre->rchild = p;
        Rebalance(pre);
    }

    void BSTDelete(int key) {
        node* p = root;
        while (p && p->data != key)
            p = (key < p->data) ? p->lchild : p->rchild;
        if (!p) return;

        node* startNode = nullptr;
        node* q = nullptr;

        if (!p->lchild || !p->rchild) {
            q = p->lchild ? p->lchild : p->rchild;
            startNode = p->parent;
            if (!p->parent) root = q;
            else if (p == p->parent->lchild) p->parent->lchild = q;
            else p->parent->rchild = q;
            if (q) q->parent = p->parent;
        }
        else {
            node* s = p->rchild;
            while (s->lchild) s = s->lchild;
            p->data = s->data;
            q = s->rchild;
            startNode = s->parent;
            if (s == s->parent->lchild) s->parent->lchild = q;
            else s->parent->rchild = q;
            if (q) q->parent = s->parent;
            p = s;
        }
        delete p;
        Rebalance(startNode);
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
    AVL tree;
    int data[] = { 45, 24, 53, 12, 37, 93, 30 };
    for (int i : data) tree.BSTInsert(i);
    tree.InOrder(tree.root); cout << endl;
    tree.BSTDelete(24);
    tree.InOrder(tree.root); cout << endl;
    tree.BSTDelete(45);
    tree.InOrder(tree.root); cout << endl;
    return 0;
}