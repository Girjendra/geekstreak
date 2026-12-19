/*
Given an array arr[] representing the heights of n towers and a positive integer k. For each tower, perform exactly one of the following operations exactly once:
Increase its height by k, or
Decrease its height by k.
After performing the operation on every tower, the height of any tower must not become negative.
Return the minimum possible difference between the heights of the tallest and the shortest towers after modifying all the towers.

Examples :
Input: k = 2, arr[] = [1, 5, 8, 10]
Output: 5
Explanation: The array can be modified as [1+k, 5-k, 8-k, 10-k] = [3, 3, 6, 8]. The difference between the largest and the smallest is 8-3 = 5.

Input: k = 3, arr[] = [3, 9, 12, 16, 20]
Output: 11
Explanation: The array can be modified as [3+k, 9+k, 12-k, 16-k, 20-k] = [6, 12, 9, 13, 17]. The difference between the largest and the smallest is 17-6 = 11. 

Constraints:
1 ≤ k, arr[i] ≤ 10^7
1 ≤ arr.size() ≤ 10^5
*/
// Recursive solution is solved by my own and understood the optimized solution.
#include<iostream>
#include <vector>
#include <climits>
#include <tuple>
#include <map>
#include <algorithm>
using namespace std;








// TC : O(2^n) SC : O(n)
class Solution {
public:
    int solve(int i, vector<int>& arr, int k, int mini, int maxi) {
        if(i == arr.size())
            return (maxi - mini);
            
        int increase = solve(i + 1, arr, k, min(mini, arr[i] + k), max(maxi, arr[i] + k));
        int decrease = INT_MAX;
        if(arr[i] >= k)
            decrease = solve(i + 1, arr, k, min(mini, arr[i] - k), max(maxi, arr[i] - k));
        
        return min(increase, decrease);
    }
    
    int getMinDiff(vector<int> &arr, int k) {
        return solve(0, arr, k, INT_MAX, INT_MIN);
    }
};









// TC : O(SlogS) SC : O(S + N) S is the number of states in the dp map
class Solution {
public:
    map<tuple<int, int, int>, int> dp;
    int solve(int i, vector<int>& arr, int k, int mini, int maxi) {
        if (i == arr.size())
            return maxi - mini;

        auto state = make_tuple(i, mini, maxi);

        if (dp.count(state))
            return dp[state];

        int increase = solve(i + 1, arr, k,
            min(mini, arr[i] + k),
            max(maxi, arr[i] + k));

        int decrease = INT_MAX;

        if (arr[i] >= k) {
            decrease = solve(i + 1, arr, k,
                min(mini, arr[i] - k),
                max(maxi, arr[i] - k));
        }

        return dp[state] = min(increase, decrease);
    }

    int getMinDiff(vector<int>& arr, int k) {
        return solve(0, arr, k, INT_MAX, INT_MIN);
    }
};









// TC : O(nlogn) SC : O(1)
class Solution {
public:
    int getMinDiff(vector<int>& arr, int k) {
        int n = arr.size();
        sort(arr.begin(), arr.end());
        int ans = arr[n - 1] - arr[0];
        
        for(int i = 1; i < n; i++) {
            if(arr[i] - k < 0)
                continue;
                
            int minh = min(arr[0] + k, arr[i] - k);
            int maxh = max(arr[i - 1] + k, arr[n - 1] - k);
            
            ans = min(ans, maxh - minh);
        }
        
        return ans;
    }
};