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

// Problem : https://cses.fi/problemset/task/1682/
// This is essentially asking to find out if the current graph is a Strongly Connected Component
// We could try to find all SCCs in the graph and check if it's equal to 1, but we can use a simpler idea, using the concept of reversing the edges to find out the result

void explore(int currNode, vector<vector<int>> &AList, vector<bool> &seen, int &totalSeen)
{
    totalSeen++;
    seen[currNode] = true;
    for (int next : AList[currNode])
    {
        if (!seen[next])
        {
            explore(next, AList, seen, totalSeen);
        }
    }
}

int main()
{
    int n, m;
    cin >> n >> m;
    vector<vector<int>> AList(n);
    vector<vector<int>> AListReversed(n);

    int a, b;

    for (int i = 0; i < m; i++)
    {
        cin >> a >> b;
        a--;
        b--;
        AList[a].push_back(b);
        AListReversed[b].push_back(a);
    }

    int totalNodesSeen = 0;
    vector<bool> seen(n, false);
    explore(0, AList, seen, totalNodesSeen);
    if (totalNodesSeen != n)
    {
        cout << "NO\n";
        for (int i = 0; i < n; i++)
        {
            if (!seen[i])
            {
                cout << 1 << " " << i + 1 << " ";
                break;
            }
        }

        return 0;
    }

    fill(seen.begin(), seen.end(), false);
    totalNodesSeen = 0;
    explore(0, AListReversed, seen, totalNodesSeen);

    if (totalNodesSeen != n)
    {
        cout << "NO\n";

        for (int i = 0; i < n; i++)
        {
            if (!seen[i])
            {
                cout << i + 1 << " " << 1;
                break;
            }
        }

        return 0;
    }

    cout << "YES";

    return 0;
}
