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

// Problem : https://cses.fi/problemset/task/1079/
// Normally each computation would be O(min(a,b)), however we can make it logarithmic by using Fermat's Little theorem considering the fact that the return value is mod 10e9 + 7
// This allows us to transform the problem into a binary exponentiation problem, with an efficiency gain by precomputing all of the factorials.
// This can be done when repeated queries are part of the problem, otherwise it would be a waste of memory

long long binaryExpMod(long long a, int n)
{
    if (n == 0)
        return 1;
    if (n == 1)
        return a;

    long long result = 1;
    long long base = a;

    while (n > 0)
    {
        if (n % 2 == 1)
        {
            result = ((result % mod) * (base % mod)) % mod;
        }
        base = ((base % mod) * (base % mod)) % mod;
        n = n / 2;
    }
    return result;
}

long long binomialCoefficientMod(long long a, long long b, vector<long long> &modFactorials)
{
    long long aFactorial = modFactorials[a];
    long long bFactorial = modFactorials[b];

    long long base = (bFactorial % mod * (modFactorials[a - b] % mod)) % mod;

    return (aFactorial % mod * (binaryExpMod(base, mod - 2) % mod)) % mod;
}

int main()
{
    vector<long long> modFactorials(1000001);
    modFactorials[0] = 1;

    for (int i = 1; i < modFactorials.size(); i++)
    {
        modFactorials[i] = modFactorials[i - 1] * i % mod;
    }

    int n;
    long long a, b;

    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cin >> a >> b;
        cout << binomialCoefficientMod(a, b, modFactorials) << "\n";
    }

    return 0;
}
