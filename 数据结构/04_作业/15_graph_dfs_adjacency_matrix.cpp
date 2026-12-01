#include <iostream>
#include <ctime>
using namespace std;
int adj[10][10];
bool visited[10];
void dfs(int i)
{
    visited[i] = true;
    cout << i << " ";
    for (int j = 0; j < 10; j++) {
        if (adj[i][j] && !visited[j]) {
            dfs(j);
        }
    }
}
int main()
{
    srand(time(0));
    for (int i = 0; i < 10; i++) {
        for (int j = i + 1; j < 10; j++) {
            if (rand() % 100 < 25) {
                adj[i][j] = adj[j][i] = 1;
            }
        }
    }
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) cout << adj[i][j] << " ";
        cout << endl;
    }
    cout << endl;
    dfs(0);
    return 0;
}