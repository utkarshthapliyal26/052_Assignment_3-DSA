#include <bits/stdc++.h>
using namespace std;

class Graph {
public:
    int n;
    vector<string> names;
    vector<vector<int>> adjMatrix;
    vector<vector<int>> adjList;

    Graph(int n) {
        this->n = n;
        names.resize(n);
        adjMatrix.assign(n, vector<int>(n, 0));
        adjList.resize(n);
    }

    void setName(int idx, string name) {
        names[idx] = name;
    }

    void addEdge(int u, int v) {
        adjMatrix[u][v] = 1;
        adjMatrix[v][u] = 1;
        adjList[u].push_back(v);
        adjList[v].push_back(u);
    }

    void bfs(int start) {
        vector<int> vis(n, 0);
        queue<int> q;
        vis[start] = 1;
        q.push(start);

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            cout << names[u] << " ";

            for (int v : adjList[u]) {
                if (!vis[v]) {
                    vis[v] = 1;
                    q.push(v);
                }
            }
        }
    }

    void dfsUtil(int u, vector<int>& vis) {
        vis[u] = 1;
        cout << names[u] << " ";
        for (int v : adjList[u]) {
            if (!vis[v]) dfsUtil(v, vis);
        }
    }

    void dfs(int start) {
        vector<int> vis(n, 0);
        dfsUtil(start, vis);
    }

    void printAdjMatrix() {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++)
                cout << adjMatrix[i][j] << " ";
            cout << "\n";
        }
    }

    void printAdjList() {
        for (int i = 0; i < n; i++) {
            cout << names[i] << ": ";
            for (int v : adjList[i]) cout << names[v] << " ";
            cout << "\n";
        }
    }
};

int main() {
    Graph g(5);

    g.setName(0, "Admin");
    g.setName(1, "Library");
    g.setName(2, "CSE");
    g.setName(3, "ECE");
    g.setName(4, "Mechanical");

    g.addEdge(0, 1);
    g.addEdge(1, 2);
    g.addEdge(2, 3);
    g.addEdge(3, 4);
    g.addEdge(0, 4);

    cout << "Adjacency Matrix:\n";
    g.printAdjMatrix();

    cout << "\nAdjacency List:\n";
    g.printAdjList();

    cout << "\nBFS starting from Admin:\n";
    g.bfs(0);

    cout << "\nDFS starting from Admin:\n";
    g.dfs(0);
}
