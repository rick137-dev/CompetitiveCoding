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

// Problem : https://cses.fi/problemset/task/1644/
// The solution is essentially to maintain a running list of seen prefix sum array values, only within valid ranges, and efficiently compute the minimum value to get the maximum subarray sum for any index i in a valid range

int main()
{

    int n, a, b;
    cin >> n >> a >> b;

    vector<long long> nums(n);

    for (int i = 0; i < n; i++)
    {
        cin >> nums[i];
    }
    multiset<long long> seenMins;

    for (int i = 1; i < n; i++)
    {
        nums[i] += nums[i - 1];
    }

    long long maxSum = nums[a - 1];
    seenMins.insert(0);

    for (int i = a; i < n; i++)
    {
        seenMins.insert(nums[i - a]);
        if (i - b >= 1)
        {

            seenMins.erase(seenMins.find(nums[i - b - 1]));
        }
        if (i == b)
        {
            seenMins.erase(seenMins.find(0));
        }

        long long currMax = nums[i] - *seenMins.begin();
        maxSum = max(maxSum, currMax);
    }

    cout << maxSum;
    return 0;
}
