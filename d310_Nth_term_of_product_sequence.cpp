/*
Given an integer n and an array arr[] of size k, representing the first k terms of a sequence, find the term F(n). Each subsequent term is defined
as the product of the previous k terms.
The sequence is defined as follows:
F(i) = arr[i], for 0 ≤ i < k.
F(i) = F(i - 1) × F(i - 2) × ... × F(i - k), for i ≥ k.
Here, F(i) represents the term at index i. Since the answer can be very large, return it modulo 109 + 7.
Note: The sequence follows zero-based indexing.

Examples:
Input: n = 5, arr[] = [1, 2]
Output: 32
Explanation: Each term is the product of the previous two terms. The sequence is [1, 2, 2, 4, 8, 32]. Therefore, F5 = 32.

Input: n = 5, arr[] = [1, 2, 3]
Output: 648
Explanation: Each term is the product of the previous three terms. The sequence is [1, 2, 3, 6, 36, 648]. Therefore, F5 = 648.

Input: n = 7, arr[] = [2, 3]
Output: 408146688
Explanation: The sequence is [2, 3, 6, 18, 108, 1944, 209952, 408146688]. Therefore, F7 = 408146688.

Constraints:
2 ≤ n, arr.size() ≤ 10^5
1 ≤ arr[i] ≤ 10^9
n ≥ arr.size()
*/
#include<iostream>
#include <vector>
using namespace std;








// TC O(n * k) SC O(n)
class Solution {
public:
    int findNthTerm(int n, vector<int>& arr) {
        const int MOD = 1e9 + 7;
        int k = arr.size();
        
        vector<long long> dp(n + 1);
        for (int i = 0; i < k; i++)
            dp[i] = arr[i];

        for (int i = k; i <= n; i++) {
            dp[i] = 1;
            for (int j = i - k; j < i; j++)
                dp[i] = (dp[i] * dp[j]) % MOD;
        }
        
        return dp[n];
    }
};













// TC : (n * log(MODE)) SC : O(n)
class Solution {
public:
    static const long long MOD = 1e9 + 7;
    long long power(long long a, long long b) {
        long long res = 1;
        while(b > 0) {
            if(b & 1)
                res = (res * a) % MOD;

            a = (a * a) % MOD;
            b >>= 1;
        }

        return res;
    }

    int findNthTerm(int n, vector<int>& arr) {
        vector<long long> ans;
        long long prod = 1;

        for(int it : arr) {
            prod = (prod * it) % MOD;
            ans.push_back(it);
        }

        int k = arr.size();
        for(int i = k; i <= n; i++) {
            ans.push_back(prod);
            long long inv = power(ans[i - k], MOD - 2);
            prod = (prod * prod) % MOD;
            prod = (prod * inv) % MOD;
        }

        return ans[n];
    }
};