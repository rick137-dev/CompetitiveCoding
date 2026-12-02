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

// Problem : https://cses.fi/problemset/task/1163/

// The solution here is to maintain two sets, every time we get a new light, we find out what path is it breaking, extract it from the set, and insert the 2 new paths the traffic light creates
// set<> and multiset<> are perfect data structures for this since they have insertion, deletion and search in O(logN) time

int main()
{

    // These are necessary to fix a slow input/output process slowing down the program
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int x, n;
    cin >> x >> n;

    multiset<int> distances;
    set<int> lightPositions;

    distances.insert(x);
    lightPositions.insert(0);
    lightPositions.insert(x);

    int pos;

    for (int i = 0; i < n; i++)
    {
        cin >> pos;
        if (pos != 0 && pos != x)
        {
            auto itRight = lightPositions.upper_bound(pos);
            auto itLeft = itRight;
            itLeft--;

            distances.erase(distances.find(*itRight - *itLeft));
            distances.insert(*itRight - pos);
            distances.insert(pos - *itLeft);

            auto itMax = distances.rbegin();

            cout << *itMax << " ";

            lightPositions.insert(pos);
        }
    }

    return 0;
}
