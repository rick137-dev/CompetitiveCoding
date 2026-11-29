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

// Problem : https://cses.fi/problemset/task/1091/

// Here we need efficient search, insertion and removal at O(logN) time, which are satisfied in C++ by the multiset<> data structure, which supports all of these and duplicate elements.

int main()
{
    int n, m;
    cin >> n >> m;

    multiset<int> availablePrices;
    int temp;

    for (int i = 0; i < n; i++)
    {
        cin >> temp;
        availablePrices.insert(temp);
    }

    for (int i = 0; i < m; i++)
    {
        cin >> temp;
        auto it = availablePrices.upper_bound(temp);
        if (it != availablePrices.begin())
        {
            it--;
            cout << *it << "\n";
            availablePrices.erase(it);
        }
        else
        {
            cout << -1 << "\n";
        }
    }

    return 0;
}
