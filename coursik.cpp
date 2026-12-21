#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <iomanip>
#include <chrono>

using namespace std;
using namespace chrono;

bool dfs(const vector<vector<int>>& g, int v, int t, vector<int>& parent)
{
    if (v == t) return true;
    for (int u : g[v])
    {
        if (parent[u] == -1)
        {
            parent[u] = v;
            if (dfs(g, u, t, parent)) return true;
        }
    }
    return false;
}

bool bfs(const vector<vector<int>>& g, int s, int t,
    vector<int>& parent, vector<int>& q)
{
    if (s == t) return true;
    int first = 0, last = 0;
    q[last++] = s;
    while (first < last)
    {
        int v = q[first++];
        for (int u : g[v])
        {
            if (parent[u] == -1)
            {
                parent[u] = v;
                if (u == t) return true;
                q[last++] = u;
            }
        }
    }
    return false;
}

vector<int> path(const vector<int>& parent, int t)
{
    vector<int> p;
    if (parent[t] == -1) return p;
    while (parent[t] != t)
    {
        p.push_back(t);
        t = parent[t];
    }
    p.push_back(t);
    reverse(p.begin(), p.end());
    return p;
}

vector<vector<int>> generate(int n, vector<vector<int>>& used, int mode)
{
    while (true)
    {
        vector<vector<int>> g(n);
        vector<int> edges;
        for (int i = 1; i < n; i++)
        {
            int j = rand() % i;
            g[i].push_back(j);
            g[j].push_back(i);
            edges.push_back(j * n + i);
        }
        while (mode == 1 && int(edges.size()) < 3 * n)
        {
            int a = rand() % n, b = rand() % n;
            if (a == b || find(g[a].begin(), g[a].end(), b) != g[a].end())
                continue;
            g[a].push_back(b);
            g[b].push_back(a);
            edges.push_back(min(a, b) * n + max(a, b));
        }
        sort(edges.begin(), edges.end());
        if (find(used.begin(), used.end(), edges) == used.end())
        {
            used.push_back(edges);
            return g;
        }
    }
}

int main()
{
    int mode;
    cout << "1. Graphs (3n edges)\n2. Trees (n - 1 edges)\nMode: ";
    if (!(cin >> mode) || (mode != 1 && mode != 2)) return 1;

    srand(2026);
    int sizes[] = { 100, 200, 500, 1000, 2000, 5000 };
    const int tests = 100;

    ofstream csv(mode == 1 ? "results.csv" : "results_trees.csv", ios::app | ios::ate);
    if (csv.tellp() == 0)
        csv << "vertices;dfs_us;bfs_us\n";
    csv << fixed << setprecision(3);

    cout << fixed << setprecision(3);
    cout << left << setw(12) << "Vertices"
        << setw(15) << "DFS (us)"
        << setw(15) << "BFS (us)" << '\n';
    for (int n : sizes)
    {
        vector<vector<int>> used;
        double sumDFS = 0, sumBFS = 0;
        for (int k = 0; k < tests; k++)
        {
            vector<vector<int>> g = generate(n, used, mode);
            int s = rand() % n, t = rand() % n;
            while (s == t) t = rand() % n;
            vector<int> pDFS(n, -1), pBFS(n, -1), q(n);
            pDFS[s] = pBFS[s] = s;

            auto start = steady_clock::now();
            bool foundDFS = dfs(g, s, t, pDFS);
            auto end = steady_clock::now();
            sumDFS += duration<double, micro>(end - start).count();

            start = steady_clock::now();
            bool foundBFS = bfs(g, s, t, pBFS, q);
            end = steady_clock::now();
            sumBFS += duration<double, micro>(end - start).count();

            if (!foundDFS || !foundBFS || path(pDFS, t).empty() || path(pBFS, t).empty())
            {
                cout << "Path not found\n";
                return 1;
            }
        }
        csv << n << ';' << sumDFS / tests << ';'
            << sumBFS / tests << '\n';
        cout << setw(12) << n
            << setw(15) << sumDFS / tests
            << setw(15) << sumBFS / tests << '\n';
    }
    return 0;
}
