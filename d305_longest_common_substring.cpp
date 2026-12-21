/*
Given two strings s1 and s2, find the length of the longest substring that appears in both strings.
Note: The comparison is case-sensitive, meaning uppercase and lowercase characters are considered different (e.g., 'A' ≠ 'a').

Examples:
Input: s1 = "acbc", s2 = "abc"
Output: 2
Explanation: The longest common substring is "bc", which has a length of 2.

Input: s1 = "YZ", s2 = "yz"
Output: 0
Explanation: Comparison is case-sensitive, so 'Y' ≠ 'y' and 'Z' ≠ 'z'. Hence, no common substring exists.

Input: s1 = "abc", s2 = ""
Output: 0
Explanation: Since the second string is empty, no common substring exists.

Constraints:
0 ≤ s1.size(), s2.size() ≤ 5 * 10^3
s1 consists only of English alphabets
s2 consists only of English alphabets
*/
// First approach solved by me on my own, and I took a little bit of help in the second. The rest was solved by me on my own. 
#include<iostream>
#include <unordered_map>
#include <vector>
using namespace std;









// TC : O(n1^3 + n2^3) SC : O(n1^3 + n2)
class Solution {
public:
    int longCommSubstr(string& s1, string& s2) {
        int n1 = s1.size(), n2 = s2.size();
        unordered_map<string, int> map1;
        
        for(int i = 0; i < n1; i++) {
            string temp = "";
            for(int j = i; j < n1; j++) {
                temp += s1[j];
                map1[temp] = j - i + 1;
            }
        }
        
        int ans = 0;
        for(int i = 0; i < n2; i++) {
            string temp = "";
            for(int j = i; j < n2; j++) {
                temp += s2[j];
                if(map1.find(temp) != map1.end())
                    ans = max(ans, map1[temp]);
            }
        }
        
        return ans;
    }
};










// TC : O(n1 * n2 * min(n1, n2)) SC : O(min(n1, n2))
class Solution {
public:
    int solve(string& s1, string& s2, int i, int j) {
        if(i == 0 || j == 0 || s1[i - 1] != s2[j - 1])
            return 0;
        else
            return solve(s1, s2, i - 1, j - 1) + 1;
    }
    
    int longCommSubstr(string& s1, string& s2) {
        int ans = 0;
        for(int i = 1; i <= s1.size(); i++) {
            for(int j = 1; j <= s2.size(); j++)
                ans = max(ans, solve(s1, s2, i, j));
        }
        
        return ans;
    }
};










// TC : O(n1 * n2) SC : O(n1 * n2)
class Solution {
public:
    int solve(string& s1, string& s2, int i, int j, vector<vector<int>>& dp) {
        if(i == 0 || j == 0 || s1[i - 1] != s2[j - 1])
            return 0;
        
        if(dp[i][j] != -1)
            return dp[i][j];
        
        return dp[i][j] = solve(s1, s2, i - 1, j - 1, dp) + 1;
    }
    
    int longCommSubstr(string& s1, string& s2) {
        int ans = 0;
        vector<vector<int>> dp(s1.size() + 1, vector<int>(s2.size() + 1, -1));
        
        for(int i = 1; i <= s1.size(); i++) {
            for(int j = 1; j <= s2.size(); j++)
                ans = max(ans, solve(s1, s2, i, j, dp));
        }
        
        return ans;
    }
};










// TC : O(n1 * n2) SC : O(n1 * n2)
class Solution {
public:
    int longCommSubstr(string& s1, string& s2) {
        int ans = 0;
        vector<vector<int>> dp(s1.size() + 1, vector<int>(s2.size() + 1, 0));
        
        for(int i = 1; i <= s1.size(); i++) {
            for(int j = 1; j <= s2.size(); j++) {
                if(s1[i - 1] == s2[j - 1]) {
                    dp[i][j] = 1 + dp[i - 1][j - 1];
                    ans = max(ans, dp[i][j]);
                }
            }
        }
        
        return ans;
    }
};










// TC : O(n1 * n2) SC : O(n2)
class Solution {
public:
    int longCommSubstr(string& s1, string& s2) {
        int ans = 0;
        vector<int> prev(s2.size() + 1, 0);
        
        for(int i = 1; i <= s1.size(); i++) {
            vector<int> cur(s2.size() + 1, 0);
            for(int j = 1; j <= s2.size(); j++) {
                if(s1[i - 1] == s2[j - 1]) {
                    cur[j] = 1 + prev[j - 1];
                    ans = max(ans, cur[j]);
                }
            }
            
            prev = cur;
        }
        
        return ans;
    }
};