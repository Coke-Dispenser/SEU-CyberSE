#include <iostream>
#include <algorithm>
#include <ctime>
using namespace std;
struct Edge {
    int u, v, w;
};
bool compare(Edge a, Edge b) {
    return a.w < b.w;
}
int p[10];
int find(int i) {
    if (p[i] == i) return i;
    return p[i] = find(p[i]);
}
int main() {
    srand(time(0));
    Edge edges[45];
    int count = 0;
    for (int i = 0; i < 10; i++) p[i] = i;
    for (int i = 0; i < 10; i++) {
        for (int j = i + 1; j < 10; j++) {
            if (rand() % 100 < 25) {
                edges[count++] = { i, j, rand() % 99 + 1 };
            }
        }
    }
    sort(edges, edges + count, compare);
    int total = 0;
    for (int i = 0; i < count; i++) {
        int rootU = find(edges[i].u);
        int rootV = find(edges[i].v);
        if (rootU != rootV) {
            p[rootU] = rootV;
            cout << edges[i].u << " " << edges[i].v << " weight" << edges[i].w << endl;
            total += edges[i].w;
        }
    }
    cout << "зм" << total << endl;
    return 0;
}