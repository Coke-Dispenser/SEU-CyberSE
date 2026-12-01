#include <iostream>
#include <ctime>
using namespace std;
void quickSort(int arr[], int low, int high)
{
    if (low >= high) return;
    int i = low, j = high, pivot = arr[low];
    while (i < j)
    {
        while (i < j && arr[j] >= pivot) j--;
        if (i < j) arr[i] = arr[j];
        while (i < j && arr[i] <= pivot) i++;
        if (i < j) arr[j] = arr[i];
    }
    arr[i] = pivot;
    quickSort(arr, low, i - 1);
    quickSort(arr, i + 1, high);
}
int main()
{
    srand(time(0));
    const int N = 10;
    int data[N];
    for (int i = 0; i < N; i++) {
        data[i] = rand() % 100;
        cout << data[i] << " ";
    }
    quickSort(data, 0, N - 1);
    cout << "\nÅÅÐòºó: ";
    for (int i = 0; i < N; i++) cout << data[i] << " ";
    return 0;
}