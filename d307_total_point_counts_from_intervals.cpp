/*
Given an integer n representing the number of points numbered from 0 to n - 1 and a 2D array intervals[][], where each intervals[i] = [l, r, count]
represents an operation that adds count to every point in the range [l, r] (inclusive).
Initially, the count at each point is 0. Return an array of size n containing the total count at each point after applying all the given operations.

Examples:
Input: n = 5, intervals[][] = [[0, 1, 9], [1, 3, 5], [2, 4, 7]]
Output: [9, 14, 12, 12, 7]
Explanation: Initially, all points have a count of 0.
Interval [0, 1, 9] updates the counts to [9, 9, 0, 0, 0].
Interval [1, 3, 5] updates the counts to [9, 14, 5, 5, 0].
Interval [2, 4, 7] updates the counts to [9, 14, 12, 12, 7].

Input: n = 4, intervals[][] = [[0, 2, 2], [1, 3, 3]]
Output: [2, 5, 5, 3]
Explanation: Initially, all points have a count of 0. 
Interval [0, 2, 2] updates the counts to [2, 2, 2, 0]. 
Interval [1, 3, 3] updates the counts to [2, 5, 5, 3].

Constraints:
1 ≤ n, intervals.size() ≤ 10^5
intervals[i].size() = 3
0 ≤ l ≤ r ≤ n-1
1 ≤ count ≤ 10^4
*/
// Solved both the approaches by my own.
#include<iostream>
#include <vector>
using namespace std;









// TC : O(n * m) SC : O(n)
class Solution {
public:
    vector<int> pointCounts(int n, vector<vector<int>> &intervals) {
        vector<int> ans(n, 0);
        for(auto& it : intervals) {
            int l = it[0], r = it[1], count = it[2];
            for(int i = l; i <= r; i++)
                ans[i] += count;
        }
        
        return ans;
    }
};










// TC : O(n + m) SC : O(n)
class Solution {
public:
    vector<int> pointCounts(int n, vector<vector<int>> &intervals) {
        vector<int> ans(n, 0);
        for(auto& it : intervals) {
            int l = it[0], r = it[1], count = it[2];
            ans[r] += count;
            if(l - 1 >= 0)
                ans[l - 1] -= count;
        }
        
        for(int i = n - 2; i >= 0; i--)
            ans[i] += ans[i + 1];
            
        return ans;
    }
};