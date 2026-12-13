#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <set>
#include <algorithm>
#include <unordered_set>
#include <unordered_map>
#include <queue>
#include <climits>
#include <stack>
#include <map>
#include <cmath>
#include <bit>

using namespace std;
int mod = 1e9 + 7;

// Problem : https://cses.fi/problemset/task/1197/
// Used Bellman Ford algorithm with a modified dist<> vector initialization to find any negative cycle in the graph, even for disconnected components
// The logic is to keep track of what node, if any, is updated on the nth iteration of the algorithm
// Once this is done, since we also keep track of the previous node, we go back up and recreate the cycle

struct Edge
{
    int startNode;
    int endNode;
    long long weight;
    Edge(int a, int b, long long c)
    {
        startNode = a;
        endNode = b;
        weight = c;
    }
};

int main()
{
    int n, m;
    cin >> n >> m;

    vector<Edge> edges;
    vector<long long> dist(n, 0); // Initiated this way so we can find negative cycles anywhere, not just connected to the first node
    vector<int> prev(n, -1);

    int a, b;
    long long c;

    for (int i = 0; i < m; i++)
    {
        cin >> a >> b >> c;
        a--;
        b--;
        struct Edge edge(a, b, c);
        edges.push_back(edge);
    }

    int lastUpdated = -1; // Trick to keep track of updates on the nth iteration

    for (int i = 0; i < n; i++)
    {
        lastUpdated = -1;
        for (Edge edge : edges)
        {
            if (edge.weight + (long long)dist[edge.startNode] < dist[edge.endNode])
            {
                dist[edge.endNode] = edge.weight + (long long)dist[edge.startNode];
                prev[edge.endNode] = edge.startNode;
                lastUpdated = edge.endNode;
            }
        }
    }

    if (lastUpdated == -1)
    {
        cout << "NO";
        return 0;
    }

    cout << "YES\n";

    vector<int> cycle;

    for (int i = 0; i < n; i++)
    {
        lastUpdated = prev[lastUpdated];
    }

    cycle.push_back(lastUpdated);
    int curr = prev[lastUpdated];

    while (curr != lastUpdated)
    {
        cycle.push_back(curr);
        curr = prev[curr];
    }
    cycle.push_back(lastUpdated);

    reverse(cycle.begin(), cycle.end());

    for (int node : cycle)
    {
        cout << node + 1 << " ";
    }

    return 0;
}
