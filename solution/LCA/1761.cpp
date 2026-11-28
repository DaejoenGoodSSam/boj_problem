#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
#define MAX 40001
#define LOG 16

int N;
int M;
vector<pair<int,int>> adj[MAX];
int depth[MAX];
int dist[MAX];
int parent[MAX];
vector<int> q;
int ancestor[LOG][MAX];

void makeDepth(int root) {
    parent[root] = root;
    q.push_back(root);
    for (int i = 0; i < q.size(); i++) {
        int cur = q[i];
        for (auto nxt : adj[cur]) {
            int nxt_node = nxt.first;
            if (parent[cur] == nxt_node) {
                continue;
            }
            depth[nxt_node] = 1 + depth[cur];
            dist[nxt_node] = nxt.second + dist[cur];
            parent[nxt_node] = cur;
            q.push_back(nxt_node);
        }
    }
}

int findLCA(int a, int b) {
    if (depth[a] < depth[b]) {
        swap(a,b);
    }
    int diff = a - b;
    for (int i = 0; i < LOG; i++) {
        if (diff >> 1 & 1) {
            a = ancestor[i][a];
        }
    }
    if (a == b) {
        return a;
    }
    for (int i = LOG; i >= 0; i--) {
        if (ancestor[i][a] != ancestor[i][b]) {
            a = ancestor[i][a];
            b = ancestor[i][b];
        }
    }
    return parent[a];


}

int main () {ios_base :: sync_with_stdio(0); cin.tie(0);
    cin >> N;
    for (int i = 1; i < N; i++) {
        int tmp,ttmp,dis;
        cin >> tmp >> ttmp >> dis;
        adj[tmp].push_back(make_pair(ttmp,dis));
        adj[ttmp].push_back(make_pair(tmp,dis));
    }
    makeDepth(1);
    for (int i = 1; i <= N; i++) {
        ancestor[0][i] = parent[i];
    }
    for (int i = 1; i <= LOG; i++) {
        for (int j = 1; j <= N; j++) {
            ancestor[i][j] = ancestor[i - 1][ancestor[i - 1][j]];
        }
    }
    cin >> M;
    for (int i = 1; i <= M; i++) {
        int Tmp,TTmp;
        cin >> Tmp >> TTmp;
        int LCA = findLCA(Tmp, TTmp);
        cout << dist[Tmp] + dist[TTmp] - 2*dist[LCA];
    }
    
}