#include<iostream>
using namespace std;
#define MaxLen 100
class SString {
    char S[MaxLen + 1];
public:
    SString(char* s, int len) {
        S[0] = len <= MaxLen ? len : MaxLen;
        for (int i = 1; i <= S[0]; i++) {
            S[i] = s[i - 1];
        }
    }
    char* get() { return S; }

    void getnext(char* T, int next[]) {
        int i = 1, j = 0;
        next[1] = 0;
        while (i < T[0]) {
            if (j == 0 || T[i] == T[j]) {
                ++i; ++j;
                next[i] = j;
            }
            else j = next[j];
        }
    }
    void getnextval(char* T, int nextval[]) {
        int i = 1, j = 0;
        nextval[1] = 0;
        while (i < T[0]) {
            if (j == 0 || T[i] == T[j]) {
                ++i; ++j;
                if (T[i] != T[j])
                    nextval[i] = j;
                else
                    nextval[i] = nextval[j];
            }
            else j = nextval[j];
        }
    }
    int KMP(char* T, int pos, int a) {
        int next[MaxLen + 1];
        if (a) getnextval(T, next);
        else getnext(T, next);

        int i = pos;
        int j = 1;
        while (i <= S[0] && j <= T[0]) {
            if (j == 0 || S[i] == T[j]) {
                i++; j++;
            }
            else j = next[j];
        }
        if (j > T[0]) return i - T[0];
        else return 0;
    }
};
int main() {
    char a[] = "ababcabcacbab";
    char b[] = "abcac";
    SString sa(a, 13);
    SString sb(b, 5);
    cout << sa.KMP(sb.get(), 1, 0) << endl;
    cout << sa.KMP(sb.get(), 1, 1) << endl;
    return 0;
}