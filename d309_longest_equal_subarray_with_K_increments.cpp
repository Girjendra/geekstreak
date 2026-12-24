/*
Given an array arr[] of positive integers and an integer k, find the maximum length of a contiguous subarray whose elements can be made equal using at
most k increments.
In one operation, you can increment any element of the array by 1.
An element can be incremented multiple times, but the total number of operations must not exceed k.
Note: You can only increase the elements, not decrease them.

Examples:
Input: arr[] = [2, 4, 8, 5, 9, 6], k = 6
Output: 3
Explanation: The subarray [8, 5, 9] can be converted into [9, 9, 9] using 5 increments. Hence, the maximum possible length is 3.

Input: arr[] = [2, 2, 4], k = 10
Output: 3
Explanation: The entire array can be converted into [4, 4, 4] using 4 increments.

Input: arr[] = [1, 2, 3, 4], k = 2
Output: 2
Explanation: The subarray [1, 2] can be converted into [2, 2] using 1 increment. No subarray of length 3 can be made equal within 2 increments.

Constraints:
1 ≤ arr.size() ≤ 10^5
1 ≤ arr[i] ≤ 10^9
0 ≤ k ≤ 10^9
*/
// Solved by me on my own.
#include<iostream>
#include <vector>
#include <deque>
using namespace std;










// TC : O(n^2) and SC: O(1)
class Solution {
public:
    int longestEqualK(vector<int>& arr, int k) {
        int n = arr.size();
        int ans = 0;
        
        for(int i = 0; i < n; i++) {
            int maxi = -1;
            long long sum = 0;
            
            for(int j = i; j < n; j++) {
                sum += arr[j]; 
                maxi = max(maxi, arr[j]);
                int len = j - i + 1;
                long long needed = (len * maxi) - sum;
                
                if(needed <= k)
                    ans = max(ans, len);
                else
                    break;
            }
        }
        
        return ans;
    }
};











// TC : O(n) and SC: O(n)
class Solution {
public:
    int longestEqualK(vector<int>& arr, int k) {
        int n = arr.size(), ans = 0, l = 0;
        long long sum = 0;
        deque<int> dq;

        for(int r = 0; r < n; r++) {
            sum += arr[r];

            while(!dq.empty() && arr[dq.back()] <= arr[r])
                dq.pop_back();

            dq.push_back(r);

            while(1LL * (r - l + 1) * arr[dq.front()] - sum > k) {
                if(dq.front() == l)
                    dq.pop_front();

                sum -= arr[l++];
            }

            ans = max(ans, r - l + 1);
        }

        return ans;
    }
};