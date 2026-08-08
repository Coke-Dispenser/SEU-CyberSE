#include<iostream>
using namespace std;
#define MaxLen 100
class SString
{
	char S[MaxLen + 1];
public:
	void out()
	{
		for (int i = 1; i <= S[0]; i++)
			cout << S[i];
		cout << endl;
	}
	char* get()
	{
		return S;
	}
	SString(char* s)
	{
		for (int i = 0; i <= s[0] + 1; i++)
		{
			S[i] = s[i];
		}
	}
	SString(char* s, int len)
	{
		S[0] = len <= MaxLen ? len : MaxLen;
		for (int i = 1; i <= S[0]; i++)
		{
			S[i] = s[i - 1];
		}
	}
	int index(char* T, int pos)
	{
		int i = pos; int j = 1;
		while (i <= S[0] && j <= T[0])
		{
			if (S[i] == T[j])
			{
				i++; j++;
			}
			else { i = i - j + 2; j = 1; }
		}
		if (j > T[0]) return i - T[0];
		else return 0;
	}
	char* insert(char* T, int pos)
	{
		char* p = new char[MaxLen + 1];
		for (int i = 1; i <= pos - 1; i++)
		{
			p[i] = S[i];
		}
		if (pos - 1 + T[0] <= MaxLen)
		{
			for (int i = pos; i <= T[0] + pos - 1; i++)
			{
				p[i] = T[i - pos + 1];
			}
		}
		else
		{
			for (int i = pos; i <= MaxLen; i++)
			{
				p[i] = T[i - pos + 1];
			}
			p[0] = MaxLen;
			return p;
		}
		if (S[0] + T[0] <= MaxLen)
		{
			for (int i = pos + T[0]; i <= S[0] + T[0]; i++)
			{
				p[i] = S[i - T[0]];
			}
			p[0] = S[0] + T[0];
			return p;
		}
		else
		{
			for (int i = pos + T[0]; i <= MaxLen; i++)
			{
				p[i] = S[i - T[0]];
			}
			p[0] = MaxLen;
			return p;
		}
	}
};
int main()
{
	char a[] = "asdfghjkl";
	char b[] = "zxcvbnm";
	char c[] = "dfgh";
	SString sa(a, 9);
	SString sb(b, 7);
	SString sc(c, 4);
	sa.out(); sb.out(); sc.out();
	cout << "第一次出现位置:";
	cout << sa.index(sc.get(), 2);
	cout << endl << "拼接后:";
	SString d(sa.insert(sb.get(), 4));
	d.out();
	return 0;
}