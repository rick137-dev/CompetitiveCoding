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

// Problem : https://cses.fi/problemset/task/1650/

// Since XOR is an associative, commutative and invertible operation, we can just use a prefix XOR array, like with static range sum queries

int main()
{
    int n, q;
    cin >> n >> q;

    vector<int> nums(n);
    cin >> nums[0];

    for (int i = 1; i < n; i++)
    {
        cin >> nums[i];
        nums[i] = nums[i] ^ nums[i - 1];
    }

    int a, b;

    for (int i = 0; i < q; i++)
    {
        cin >> a >> b;
        a--;
        b--;
        if (a == 0)
        {
            cout << nums[b] << "\n";
        }
        else
        {
            cout << (nums[a - 1] ^ nums[b]) << "\n";
        }
    }

    return 0;
}
