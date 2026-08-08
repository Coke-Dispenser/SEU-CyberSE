#include <iostream>
#include<ctime>
#include<vector>
using namespace std;
class heap
{
public:
	vector<int>h;
	heap()
	{
		srand(time(0));
		int num = rand() % 50 + 1;
		for (int i = 0; i < num; i++)
		{
			h.push_back(rand() % 100);
		}
		cout << "调整前" << endl;
		for (int i = 0; i < num; i++)
		{
			cout << h[i] << ' ';
		}
		adjust();
		cout << "调整后" << endl;
		for (int i = 0; i < num; i++)
		{
			cout << h[i] << ' ';
		}
	}
	void insert(int n)
	{
		h.push_back(n);
		cout << "插入" << n << endl;
		int pos = h.size() - 1;
		while (pos > 0)
		{
			if (n < h[(pos - 1) / 2])
			{
				int temp = h[(pos - 1) / 2];
				h[(pos - 1) / 2] = n;
				h[pos] = temp;
				pos = (pos - 1) / 2;
			}
			else break;
		}
	}
	void output()
	{
		for (int i = 0; i < h.size(); i++)
		{
			cout << h[i] << ' ';
		}
		cout << endl;
	}
	int compare(int pos)
	{
		if (pos * 2 + 1 <= h.size() - 1 && pos * 2 + 2 <= h.size() - 1)
		{
			int min = h[pos * 2 + 1] < h[pos * 2 + 2] ? pos * 2 + 1 : pos * 2 + 2;
			if (h[pos] > h[min])
			{
				int temp = h[pos];
				h[pos] = h[min];
				h[min] = temp;
				return min;
			}
		}
		else
		{
			if (pos * 2 + 1 <= h.size() - 1)
			{
				if (h[pos] > h[pos * 2 + 1])
				{
					int temp = h[pos];
					h[pos] = h[pos * 2 + 1];
					h[pos * 2 + 1] = temp;
					return pos * 2 + 1;
				}
			}
		}
		return 0;
	}
	void adjust()
	{
		int pos = 1;
		while (pos < h.size())
		{
			pos = pos * 2;
		}
		pos = pos / 2 - 2;
		while (pos >= 0)
		{
			if (int p = compare(pos))
			{
				while (p = compare(p))
				{
					continue;
				}
			}
			pos = pos - 1;
		}
	}
};
int main()
{
	heap H;
}