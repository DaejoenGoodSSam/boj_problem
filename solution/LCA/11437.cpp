#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

#define MAX 50001
int N;
int M;
const int LOG = 16;
vector<int>adj[MAX];
int Depth[MAX];
int parent[MAX];
vector<int>q;
int ancestor[LOG][MAX];

void makingdepth(int root) {
    Depth[root] = 0;
    parent[root] = root;
    q.push_back(root);
    for (int i = 0; i < q.size(); i++) {
        int cur = q[i];
        for (auto nxt : adj[cur]) {
            if (nxt == parent[cur]) {
                continue;
            }
            parent[nxt] = cur;
            Depth[nxt] = Depth[cur] + 1;
            q.push_back(nxt);
        }
    }
}
int findLCA(int a, int b) {
    if (Depth[a] < Depth[b]) {
        swap(a,b);
    }
    int diff = Depth[a] - Depth[b];
    for (int k = 0; k < LOG; k++) {
        if (diff >> k & 1) {
            a = ancestor[k][a];
        }
    }
    if (a == b) {
        return a;
    }
    for (int i = LOG - 1; i >= 0; i--) {
        if (ancestor[i][a] == ancestor[i][b]) {
            continue;
        }
        else if (ancestor[i][a] != ancestor[i][b]) {
            a = ancestor[i][a];
            b = ancestor[i][b];
        }
    }
    return parent[a]; 
}

int main () {ios_base :: sync_with_stdio(0); cin.tie(0);
    cin >> N;
    for (int i = 1; i < N; i++) {
        int tmp,ttmp;
        cin >> tmp >> ttmp;
        adj[tmp].push_back(ttmp);
        adj[ttmp].push_back(tmp);
    }
    makingdepth(1);
    for (int i = 1; i <= N; i++) {
        ancestor[0][i] = parent[i];
    }
    for (int i = 1; i < LOG; i++) {
        for (int j = 1; j <= N; j++) {
            ancestor[i][j] = ancestor[i - 1][ancestor[i - 1][j]];
        }
    }
    cin >> M;
    for (int i = 1; i <= M; i++) {
        int a,b;
        cin >> a >> b;
        cout << findLCA(a,b) << "\n";
    }
}