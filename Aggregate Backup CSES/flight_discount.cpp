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

// Problem : https://cses.fi/problemset/task/1195/

/*
This could be solved with multi-dimensional Dijkstra's algorithm, however since the discount can be applied to only 1 edge,
an efficient and simpler method is to calculate the distance to every node from the start, and the distance from that node to the end
and iterating over every edge, checking the final result if the edge is "discounted"
*/
vector<long long> getMinDistances(vector<vector<pair<int, long long>>> &AList, int startNode)
{
    vector<long long> dist(AList.size(), LLONG_MAX);
    dist[startNode] = 0;
    auto cmp = [](const pair<int, long long> &a,
                  const pair<int, long long> &b)
    {
        return a.second > b.second;
    };

    priority_queue<
        pair<int, long long>,
        vector<pair<int, long long>>,
        decltype(cmp)>
        pq(cmp);

    pq.push({startNode, 0});

    while (!pq.empty())
    {
        auto curr = pq.top();
        pq.pop();
        if (curr.second != dist[curr.first])
        {
            continue;
        }

        for (auto &next : AList[curr.first])
        {
            if (dist[curr.first] + next.second < dist[next.first])
            {
                dist[next.first] = dist[curr.first] + next.second;
                pq.push({next.first, dist[next.first]});
            }
        }
    }

    return dist;
}

int main()
{
    int n, m;
    cin >> n >> m;

    vector<vector<pair<int, long long>>> AList(n);
    vector<vector<pair<int, long long>>> ReversedAList(n);

    int a, b, c;

    for (int i = 0; i < m; i++)
    {
        cin >> a >> b >> c;
        a--;
        b--;
        AList[a].push_back({b, (long long)c});
        ReversedAList[b].push_back({a, (long long)c});
    }

    vector<long long> distancesFromStart = getMinDistances(AList, 0);
    vector<long long> distancesToEnd = getMinDistances(ReversedAList, n - 1);

    // Traverse through every edje, and check what the overall distance is if that edge is divided by 2

    long long minimumDistance = LLONG_MAX;

    for (int i = 0; i < n; i++)
    {
        for (auto &edge : AList[i])
        {
            int leftNode = i;
            int rightNode = edge.first;
            long long edgeWeight = edge.second;

            // Check if the node is reachable from start and can reach end, necessary to prevent overflow since LLONG_MAX represents unreachability
            if (distancesFromStart[leftNode] == LLONG_MAX ||
                distancesToEnd[rightNode] == LLONG_MAX)
            {
                continue;
            }

            minimumDistance = min(minimumDistance, distancesFromStart[leftNode] + edgeWeight / 2 + distancesToEnd[rightNode]);
        }
    }

    cout << minimumDistance;

    return 0;
}
