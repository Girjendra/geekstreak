/*
Given a Directed Acyclic Graph (DAG) with V vertices numbered from 0 to V - 1, represented by an adjacency list adj[][], where adj[i] contains
all vertices reachable from vertex i through a directed edge.
You are also given two vertices u and v, count the total number of distinct paths from vertex u to vertex v. If no path exists between vertex u
and vertex v, return 0.
Note: Since the number of distinct paths can be very large, return modulo 109 + 7.

Examples:
Input: adj[][] = [[1, 2, 4], [3, 4], [4], [2], []], u = 0, v = 4
Output: 4
Explanation: 
There are 4 paths from 0 to 4.
0 -> 4
0 -> 1 -> 4
0 -> 2 -> 4
0 -> 1 -> 3 -> 2 -> 4.

Input: adj[][] = [[1, 3], [2, 3], [3], []], u = 0, v = 3
Output: 3
Explanation:
There are 3 paths from 0 to 3.
0 -> 3
0 -> 1 -> 3
0 -> 1 -> 2 -> 3.

Constraints:
2 ≤ adj.size() ≤ 5 * 10^4
0 ≤ adj[i][j], u, v < adj.size()
u != v
*/
// Solved both the approaches by my own.
#include<iostream>
#include <vector>
using namespace std;









// TC = O(2^V) SC = O(V)
class Solution {
public:
    int MODE = 1e9 + 7;
    int findPaths(int u, int v, vector<vector<int>> &adj) {
        if(u == v)
            return 1;
        
        int ans = 0;
        for(int it : adj[u])
            ans = (ans + findPaths(it, v, adj)) % MODE;

        return ans;
    }
    
    int countPaths(vector<vector<int>> &adj, int u, int v) {
        return findPaths(u, v, adj);
    }
};









// TC = O(V + E) SC = O(V)
class Solution {
public:
    int MODE = 1e9 + 7;
    int findPaths(int u, int v, vector<vector<int>> &adj, vector<int>& vis) {
        if(u == v)
            return 1;
        
        if(vis[u] != -1)
            return vis[u];
            
        int ans = 0;
        for(int it : adj[u])
            ans = (ans + findPaths(it, v, adj, vis)) % MODE;
                
        return vis[u] = ans;
    }
    
    int countPaths(vector<vector<int>> &adj, int u, int v) {
        vector<int> vis(adj.size(), -1);
        return findPaths(u, v, adj, vis);
    }
};