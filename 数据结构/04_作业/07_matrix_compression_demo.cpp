#include <iostream>
#include<ctime>
#include<vector>
using namespace std;
struct T
{
	int i;
	int j;
	int data;
};
int get(int* b, int i, int j)
{
	if (j > i)
	{
		return b[j * (j + 1) / 2 + i];
	}
	return b[i * (i + 1) / 2 + j];
}
int main()
{
	vector<T> a;
	int b[6 * (6 + 1) / 2];
	srand(time(0));
	for (int i = 0; i < 10; i++)
		for (int j = 0; j < 10; j++)
		{
			if (rand() % 100 < 5)
			{
				T t;
				t.i = i;
				t.j = j;
				t.data = rand() % 100 + 1;
				a.push_back(t);
			}
		}
	for (int i = 0; i < a.size(); i++)
		cout << a[i].i << ' ' << a[i].j << ' ' << a[i].data << endl;
	for (int i = 0; i < 6 * (6 + 1) / 2; i++)
		b[i] = rand() % 100 + 1;
	for (int i = 0; i < 6 * (6 + 1) / 2; i++)
		cout << b[i] << ' ';
	cout << endl;
	for (int i = 0; i < 6; i++)
	{
		for (int j = 0; j < 6; j++)
		{
			cout << get(b, i, j) << ' ';
		}
		cout << endl;
	}
	return 0;
}