#include <semaphore.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <iostream>
using namespace std;
#define MAX_ITEMS 50
#define BUFFER_SIZE 5
#define PRODUCER_COUNT 3
#define CONSUMER_COUNT 3
pthread_mutex_t Mutex;
sem_t Empty;
sem_t Full;
int in = 0;
int out = 0;
int buffer[BUFFER_SIZE];

void* Producer(void* param)
{
int item;
for (int i = 0; i < MAX_ITEMS / PRODUCER_COUNT; i++)
{
item = (rand() * (unsigned long)pthread_self()) % 100;
sem_wait(&Empty);
pthread_mutex_lock(&Mutex);
buffer[in] = item;
cout << "producer " << item << " " << in << endl;
in = (in + 1) % BUFFER_SIZE;
pthread_mutex_unlock(&Mutex);
sem_post(&Full);
}
return NULL;
}

void* Consumer(void* param)
{
int item;
for (int i = 0; i < MAX_ITEMS / CONSUMER_COUNT; i++)
{
sem_wait(&Full);
pthread_mutex_lock(&Mutex);
item = buffer[out];
cout << "consumer " << item << " " << out << endl;
out = (out + 1) % BUFFER_SIZE;
pthread_mutex_unlock(&Mutex);
sem_post(&Empty);
}
return NULL;
}

int main()
{
srand(time(0));
pthread_mutex_init(&Mutex, NULL);
sem_init(&Empty, 0, BUFFER_SIZE);
sem_init(&Full, 0, 0);
pthread_t P[PRODUCER_COUNT];
pthread_t C[CONSUMER_COUNT];
for (int i = 0; i < PRODUCER_COUNT; i++)
{
pthread_create(&P[i], NULL, Producer, NULL);
}
for (int i = 0; i < CONSUMER_COUNT; i++)
{
pthread_create(&C[i], NULL, Consumer, NULL);
}
for (int i = 0; i < PRODUCER_COUNT; i++)
{
pthread_join(P[i], NULL);
}
for (int i = 0; i < CONSUMER_COUNT; i++)
{
pthread_join(C[i], NULL);
}
pthread_mutex_destroy(&Mutex);
sem_destroy(&Empty);
sem_destroy(&Full);
return 0;
}
