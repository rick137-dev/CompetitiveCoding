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

// Problem : https://cses.fi/problemset/task/1680/
// The main idea here is to use Topological Sort to create a topologically ordered list of nodes to visit in such a way that
// longest path DP can be performed on the graph, i.e. every node visited has had dependent nodes already visited.
// The main thing to ensure here is to ONLY calculate paths from node 1, cconsidering other paths may result in a longest path which doesn't start from node 1, thus being invalid

int main()
{
    int n, m;
    cin >> n >> m;
    vector<vector<int>> AList(n);

    int a, b;

    vector<int> topoSorted;
    vector<int> inDegree(n, 0);
    vector<int> longestSequence(n, 0);
    vector<int> bestPrevious(n, -1);

    longestSequence[0] = 1;
    for (int i = 0; i < m; i++)
    {
        cin >> a >> b;
        a--;
        b--;
        AList[a].push_back(b);
        inDegree[b]++;
    }

    queue<int> myQueue;

    for (int i = 0; i < n; i++)
    {
        if (inDegree[i] == 0)
        {
            myQueue.push(i);
        }
    }

    while (!myQueue.empty())
    {
        int node = myQueue.front();
        myQueue.pop();
        topoSorted.push_back(node);

        for (int next : AList[node])
        {
            inDegree[next]--;
            if (inDegree[next] == 0)
            {
                myQueue.push(next);
            }
        }
    }

    for (int i = 0; i < n; i++)
    {
        int node = topoSorted[i];

        // This skips nodes which are not reachable from node 1
        if (longestSequence[node] == 0)
            continue;
        for (int next : AList[node])
        {
            if (1 + longestSequence[node] > longestSequence[next])
            {
                longestSequence[next] = 1 + longestSequence[node];
                bestPrevious[next] = node;
            }
        }
    }

    vector<int> result;
    int currNode = n - 1;

    while (currNode != -1)
    {
        result.push_back(currNode);
        currNode = bestPrevious[currNode];
    }

    if (result.back() != 0)
    {
        cout << "IMPOSSIBLE";
        return 0;
    }

    cout << result.size() << "\n";
    for (int i = result.size() - 1; i >= 0; i--)
    {
        cout << result[i] + 1 << " ";
    }

    return 0;
}
