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

// Problem : https://cses.fi/problemset/task/1675/
// This is a clear case of Minimum Spanning Tree. Since the list of explicit edges is given, the best algorithm for this is Kruskal's algorithm
// There must be a final check at the end to ensure the given edges can actually connect every node

struct DisjointSet
{
    vector<int> parent;
    vector<int> size;
    int number_distinct_sets;
    int largest_set_size;

    DisjointSet(int n)
    {
        parent.resize(n);
        size.resize(n);
        number_distinct_sets = n;
        largest_set_size = 1;

        for (int i = 0; i < n; i++)
        {
            parent[i] = i;
            size[i] = 1;
        }
    }

    int find(int x)
    {
        if (parent[x] != x)
            return parent[x] = find(parent[x]);
        return x;
    }

    void join(int x, int y)
    {
        x = find(x);
        y = find(y);
        if (x == y)
            return;
        number_distinct_sets--;

        if (size[x] < size[y])
        {
            parent[x] = y;
            size[y] += size[x];
            largest_set_size = max(largest_set_size, size[y]);
        }
        else
        {
            parent[y] = x;
            size[x] += size[y];
            largest_set_size = max(largest_set_size, size[x]);
        }
    }

    int getNumberSets()
    {
        return number_distinct_sets;
    }
    int getLargestSize()
    {
        return largest_set_size;
    }
};

int main()
{

    int n, m;
    cin >> n >> m;
    vector<vector<int>> edges(m);

    int a, b, c;

    for (int i = 0; i < m; i++)
    {
        cin >> a >> b >> c;
        a--;
        b--;
        edges[i] = {a, b, c};
    }

    sort(edges.begin(), edges.end(), [](auto &a, auto &b)
         { return a[2] < b[2]; });

    int index = 0;

    DisjointSet myDisjointSet = DisjointSet(n);

    long long totalCost = 0;

    while (!(index >= m || myDisjointSet.getNumberSets() == 1))
    {
        if (myDisjointSet.find(edges[index][0]) != myDisjointSet.find(edges[index][1]))
        {
            totalCost += (long long)edges[index][2];
            myDisjointSet.join(edges[index][0], edges[index][1]);
        }
        index++;
    }

    if (myDisjointSet.getNumberSets() != 1)
    {
        cout << "IMPOSSIBLE";
        return 0;
    }

    cout << totalCost;
    return 0;
}
