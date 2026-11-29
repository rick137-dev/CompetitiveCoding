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

// Problem : https://cses.fi/problemset/task/3421

// The main solution here comes from a combinatorial argument regarding choosing the possible combinaitons of positions of repeated values
// This becomes the product of (1+freq_i) where freq_i is the frequency of the ith distinct element

int main()
{

    int n;
    cin >> n;

    int temp;
    unordered_map<int, int> freq;

    for (int i = 0; i < n; i++)
    {
        cin >> temp;
        freq[temp]++;
    }

    long long result = 1;

    for (const auto &[key, value] : freq)
    {
        result = (result % mod) * (((long long)value + 1) % mod) % mod;
    }

    cout << (result - 1) % mod;

    return 0;
}
