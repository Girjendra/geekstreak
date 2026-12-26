/*
Given an array arr[] of distinct integers, find the minimum number of deques required to arrange the elements in increasing order.
Process the elements from left to right.
Each element must be inserted at either the front or the back of any existing deque, or into a new empty deque.
Once inserted, an element cannot be moved or removed.
After processing all elements, each deque must contain its elements in increasing order.
The deques can be arranged in some order such that concatenating them gives the sorted array.

Examples:
Input: arr[] = [3, 6, 0, 9, 5, 4]
Output: 2
Explanation: After inserting 3, 6, 0, 9, deque holds [0, 3, 6, 9], and 5 cannot be inserted at either end while maintaining the increasing order. Hence,
one deque is not enough. The elements can be arranged into two deques: [0, 3] and [4, 5, 6, 9]. Concatenating them forms a sorted array. Hence, the minimum
number of deques required is 2.

Input: arr[] = [50, 45, 55, 60, 65, 40, 70, 35, 30, 75]
Output: 1
Explanation: All elements can be inserted into a single deque to obtain [30, 35, 40, 45, 50, 55, 60, 65, 70, 75]. Hence, only one deque is required.

Constraints:
1 ≤ arr.size() ≤ 10^5
0 ≤ arr[i] ≤ 10^9
All elements of arr are distinct.
*/
// Just understood the solutions.
#include<iostream>
#include <vector>
#include <algorithm>
using namespace std;










// TC : O(n^3) SC : O(n)
class Solution {
public:
    int minDeques(vector<int>& arr) {
        int n = arr.size();
        vector<int> fronts, backs;
        
        for (int i = 0; i < n; i++) {
            bool inserted = false;
            
            for (int j = 0; j < fronts.size(); j++) {
                if (arr[i] < fronts[j]) {
                    bool valid = true;
                    
                    for (int k = i + 1; k < n; k++) {
                        if (arr[k] > arr[i] && arr[k] < fronts[j]) {
                            valid = false;
                            break;
                        }
                    }

                    if (valid) {
                        fronts[j] = arr[i];
                        inserted = true;
                        break;
                    }
                }
            }
        
            if (!inserted) {
                for (int j = 0; j < backs.size(); j++) {
                    if (arr[i] > backs[j]) {
                        bool valid = true;
        
                        for (int k = i + 1; k < n; k++) {
                            if (arr[k] < arr[i] && arr[k] > backs[j]) {
                                valid = false;
                                break;
                            }
                        }
        
                        if (valid) {
                            backs[j] = arr[i];
                            inserted = true;
                            break;
                        }
                    }
                }
            }

            if (!inserted) {
                fronts.push_back(arr[i]);
                backs.push_back(arr[i]);
            }
        }
        
        return fronts.size();
    }
};











// TC : O(nlogn) SC : O(n)
class Solution {
public:
    int minDeques(vector<int>& arr) {
        int n = arr.size();
        vector<pair<int, int>> v;
        
        for (int i = 0; i < n; i++)
            v.push_back({arr[i], i});
        
        sort(v.begin(), v.end());
        
        int count = 1;
        bool increasing = false;

        for (int i = 1; i < n; i++) {
            if (v[i].second > v[i - 1].second)
                increasing = true;
            else if (increasing) {
                count++;
                increasing = false;
            }
        }
        
        return count;
    }
};