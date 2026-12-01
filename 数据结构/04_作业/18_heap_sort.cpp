#include <iostream>
#include <ctime>
using namespace std;
void HeadAdjust(int A[], int k, int len)
{
    A[0] = A[k];
    for (int i = 2 * k; i <= len; i *= 2) {
        if (i < len&& A[i] < A[i + 1]) i++;
        if (A[0] >= A[i]) break;
        else {
            A[k] = A[i];
            k = i;
        }
    }
    A[k] = A[0];
}
void BuildMaxHeap(int A[], int len)
{
    for (int i = len / 2; i > 0; i--) {
        HeadAdjust(A, i, len);
    }
}
void HeapSort(int A[], int len)
{
    BuildMaxHeap(A, len);
    for (int i = len; i > 1; i--) {
        int temp = A[i];
        A[i] = A[1];
        A[1] = temp;
        HeadAdjust(A, 1, i - 1);
    }
}
int main() {
    srand(time(0));
    const int N = 10;
    int A[N + 1];
    for (int i = 1; i <= N; i++)
    {
        A[i] = rand() % 100;
        cout << A[i] << " ";
    }
    cout << endl;
    HeapSort(A, N);
    for (int i = 1; i <= N; i++) cout << A[i] << " ";
    return 0;
}