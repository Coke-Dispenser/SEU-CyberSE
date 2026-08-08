#include <iostream>
#include<string>
#include<ctime>
using namespace std;
struct node
{
	int weight;
	int parent;
	int lchild;
	int rchild;
};
class HuffmanTree
{
public:
	node* HT;
	HuffmanTree(int n, int* w, int max)
	{
		if (n <= 1)
			return;
		int m = 2 * n - 1;
		HT = new node[m + 1];
		for (int i = 1; i <= n; i++, w++)
		{
			HT[i] = { *w,0,0,0 };
		}
		for (int i = n + 1; i < m + 1; i++)
		{
			HT[i] = { 0,0,0,0 };
		}
		int s1;
		int s2;
		for (int i = n + 1; i < m + 1; i++)
		{
			select(i - 1, s1, s2, max);
			HT[s1].parent = i;
			HT[s2].parent = i;
			HT[i].lchild = s1;
			HT[i].rchild = s2;
			HT[i].weight = HT[s1].weight + HT[s2].weight;
		}
	}
	void select(int I, int& s1, int& s2, int max)
	{
		int min1 = max;
		int min2 = max;
		for (int i = 1; i <= I; i++)
		{
			if (HT[i].parent == 0 && HT[i].weight < min1)
			{
				s1 = i;
				min1 = HT[i].weight;
			}
		}
		for (int i = 1; i <= I; i++)
		{
			if (i == s1)
				continue;
			if (HT[i].parent == 0 && HT[i].weight < min2)
			{
				s2 = i;
				min2 = HT[i].weight;
			}
		}
	}
	void output(int n)
	{
		for (int i = 1; i <= n; i++)
		{
			string s;
			int I = i;
			while (HT[I].parent != 0)
			{
				int J = I;
				I = HT[I].parent;
				if (HT[I].lchild == J)
					s = s + '1';
				else
					s = s + '0';
			}
			cout << HT[i].weight << ' ';
			for (auto it = s.rbegin(); it != s.rend(); ++it)
			{
				cout << *it;
			}
			cout << endl;
		}
	}
};
int main()
{
	srand(time(0));
	int arr[20];
	for (int i = 0; i < 20; i++)
		arr[i] = rand() % 100 + 1;
	HuffmanTree ht(20, arr, INT_MAX);
	ht.output(20);

}