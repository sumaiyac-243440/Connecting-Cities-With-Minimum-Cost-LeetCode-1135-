#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

vector<int> parent;

int Find(int x) {

    if(parent[x] == x)
        return x;

    return parent[x] = Find(parent[x]);
}

bool Union(int a, int b) {

    a = Find(a);
    b = Find(b);

    if(a == b)
        return false;

    parent[b] = a;

    return true;
}

int main() {

    int n, m;
    cin >> n >> m;

    vector<vector<int>> edges(m, vector<int>(3));

    for(int i = 0; i < m; i++) {

        cin >> edges[i][0]
            >> edges[i][1]
            >> edges[i][2];
    }

    sort(edges.begin(),
         edges.end(),
         [](vector<int>& a, vector<int>& b) {

        return a[2] < b[2];
    });

    parent.resize(n + 1);

    for(int i = 1; i <= n; i++)
        parent[i] = i;

    int cost = 0;
    int usedEdges = 0;

    for(auto e : edges) {

        if(Union(e[0], e[1])) {

            cost += e[2];
            usedEdges++;
        }
    }

    if(usedEdges == n - 1)
        cout << cost << endl;
    else
        cout << -1 << endl;

    return 0;
}
