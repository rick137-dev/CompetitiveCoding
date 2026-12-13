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

// Problem : https://cses.fi/problemset/task/1668/
// DFS version of the standard algorithm to find a possible solution if it exists to a bipartite partition of a graph

bool explore(int curr, vector<vector<int>> &AList, int color, vector<int> &coloring)
{
    if (coloring[curr] != -1)
    {
        if (coloring[curr] == color)
        {
            return true;
        }
        else
        {
            return false;
        }
    }

    coloring[curr] = color;

    for (int next : AList[curr])
    {
        if (!explore(next, AList, 1 - color, coloring))
        {
            return false;
        }
    }

    return true;
}

int main()
{

    int n, m;
    cin >> n >> m;
    vector<vector<int>> AList(n);

    int a, b;

    for (int i = 0; i < m; i++)
    {
        cin >> a >> b;
        a--;
        b--;
        AList[a].push_back(b);
        AList[b].push_back(a);
    }

    vector<int> coloring(n, -1);

    for (int i = 0; i < n; i++)
    {
        if (coloring[i] == -1)
        {
            if (!explore(i, AList, 0, coloring))
            {
                cout << "IMPOSSIBLE";
                return 0;
            }
        }
    }

    for (int c : coloring)
    {
        cout << c + 1 << " ";
    }

    return 0;
}
