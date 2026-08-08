#include <windows.h>
#include <iostream>
#include <ctime>
using namespace std;

#define MAX_ITEMS 50
#define BUFFER_SIZE 5
#define PRODUCER_COUNT 3
#define CONSUMER_COUNT 3

HANDLE Mutex;
HANDLE Empty;
HANDLE Full;
int in = 0;
int out = 0;
int buffer[BUFFER_SIZE];

DWORD WINAPI Producer(LPVOID param)
{
    int item;
    for (int i = 0; i < MAX_ITEMS / PRODUCER_COUNT; i++)
    {
        item = (rand() * GetCurrentThreadId()) % 100;
        WaitForSingleObject(Empty, INFINITE);
        WaitForSingleObject(Mutex, INFINITE);
        buffer[in] = item;
        cout << "producer " << item << ' '<< in << endl;
        in = (in + 1) % BUFFER_SIZE;
        ReleaseMutex(Mutex);
        ReleaseSemaphore(Full, 1, NULL);
    }
    return 0;
}
DWORD WINAPI Consumer(LPVOID param)
{
    int item;
    for (int i = 0; i < MAX_ITEMS / CONSUMER_COUNT; i++)
    {
        WaitForSingleObject(Full, INFINITE);
        WaitForSingleObject(Mutex, INFINITE);
        item = buffer[out];
        cout << "consumer " << item << ' ' << out << endl;
        out = (out + 1) % BUFFER_SIZE;
        ReleaseMutex(Mutex);
        ReleaseSemaphore(Empty, 1, NULL);
    }
    return 0;
}

int main()
{
    srand(time(0));
    Mutex = CreateMutex(NULL, FALSE, NULL);
    Empty = CreateSemaphore(NULL, BUFFER_SIZE, BUFFER_SIZE, NULL);
    Full = CreateSemaphore(NULL, 0, BUFFER_SIZE, NULL);
    HANDLE P[PRODUCER_COUNT];
    HANDLE C[CONSUMER_COUNT];
    for (int i = 0; i < PRODUCER_COUNT; i++)
    {
        P[i] = CreateThread(NULL, 0, Producer, NULL, 0, NULL);
    }
    for (int i = 0; i < CONSUMER_COUNT; i++)
    {
        C[i] = CreateThread(NULL, 0, Consumer, NULL, 0, NULL);
    }
    WaitForMultipleObjects(PRODUCER_COUNT, P, TRUE, INFINITE);
    WaitForMultipleObjects(CONSUMER_COUNT, C, TRUE, INFINITE);
    for (int i = 0; i < PRODUCER_COUNT; i++) 
        CloseHandle(P[i]);
    for (int i = 0; i < CONSUMER_COUNT; i++) 
        CloseHandle(C[i]);
    CloseHandle(Mutex);
    CloseHandle(Empty);
    CloseHandle(Full);
    return 0;
}