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

// Problem : https://cses.fi/problemset/task/1196

// The main intuition here comes from the fact that Dijkstra keeps an ordered list of nodes by distance, with some modification we can ensure that the i-th time a node is processed, it is the i-th shortest distance.
// The required modifications are to process every node k times, instead of the one time in normal Dijkstra. That way, we expand the frontier based not only on minimum distance but on an ordered list of distances from the source.

int main()
{
    int n, m, k;
    cin >> n >> m >> k;

    vector<vector<pair<int, long long>>> AList(n);

    int a, b, c;

    for (int i = 0; i < m; i++)
    {
        cin >> a >> b >> c;
        a--;
        b--;
        AList[a].push_back({b, c});
    }

    auto cmp = [](const pair<int, long long> &a, const pair<int, long long> &b)
    {
        return a.second > b.second;
    };

    priority_queue<
        pair<int, long long>,
        vector<pair<int, long long>>,
        decltype(cmp)>
        pq(cmp);

    vector<int> shortestRoutesRepeated(n, 0);

    pq.push({0, 0});

    while (!pq.empty())
    {
        auto curr = pq.top();
        pq.pop();

        if (curr.first == n - 1)
        {
            if (shortestRoutesRepeated[curr.first] < k)
            {
                cout << curr.second << " ";
            }
            else
            {
                break;
            }
        }

        if (shortestRoutesRepeated[curr.first] < k)
        {
            shortestRoutesRepeated[curr.first]++;
        }
        else
        {
            continue;
        }

        auto &nextList = AList[curr.first];

        for (auto &next : nextList)
        {
            long long newDist = curr.second + next.second;
            pq.push({next.first, newDist});
        }
    }

    return 0;
}
