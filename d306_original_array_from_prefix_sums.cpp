/*
Given an array presum[] representing the prefix sums of an original array, reconstruct and return the original array.
The prefix sum at index i represents the sum of all elements from index 0 to i in the original array.

Examples:
Input: presum[] = [5, 7, 10, 11, 18]
Output:  [5, 2, 3, 1, 7]
Explanation:  The given presum array [5, 7, 10, 11, 18] is sum of prefixes of  [5, 2, 3, 1, 7] 
Prefix sum array for the output array can be validated as {5, 5+2, 5+2+3, 5+2+3+1, 5+2+3+1+7} = {5, 7, 10, 11, 18}

Input: presum[] = [45, 57, 63, 78, 89, 97]
Output:  [45, 12, 6, 15, 11, 8]
Explanation: The given presum array [45, 57, 63, 78, 89, 97] is sum of prefixes of  [45, 12, 6, 15, 11, 8]. 
Prefix sum array for the output array can be validated as {45, 45+12, 45+12+6, 45+12+6+15, 45+12+6+15+11, 45+12+6+15+11+8} =  [45, 57, 63, 78, 89, 97]

Constraints:
1 ≤ presum.size() ≤ 10^5
-109 ≤ presum[i] ≤ 10^9
*/
// Solve by my own.
#include<iostream>
#include <vector>
using namespace std;









// TC : O(n) SC : O(1)
class Solution {
public:
    vector<int> decodeArray(vector<int> &presum) {
        for(int i = presum.size() - 2; i >= 0; i--)
            presum[i + 1] = presum[i + 1] - presum[i];

        return presum;
    }
};