/*
Given an undirected acyclic graph with V vertices numbered from 0 to V - 1, represented by an adjacency list adj[][], and an integer x, find the level of vertex x.
The level of a vertex is the minimum number of edges required to reach it from vertex 0.
Return -1 if vertex x is not reachable from vertex 0.

Examples:
Input: adj[][] = [[1, 2], [0, 3], [0, 4], [1], [2]], x = 4
Output: 2
Explanation: The path from vertex 0 to vertex 4 is 0 -> 2 -> 4, which contains 2 edges. Therefore, the level of vertex 4 is 2.

Input: adj[][] = [[1, 2], [0, 3], [0, 5], [1], [6], [2], [4]], x = 4
Output: -1
Explanation: Vertex 4 is not connected to vertex 0. Therefore, vertex 4 cannot be reached from vertex 0, so the answer is -1.

Constraints:
1 ≤ adj.size() ≤ 10^5
0 ≤ adj[i][j], x < adj.size()
The graph does not contain multiple edges.
*/
// Both approaches solved by my own.
#include<iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;







// TC : O(V + E), SC: O(V)
class Solution {
public:
    void DFS(int node, vector<vector<int>>& adj, vector<int>& vis, int cost, int x, int& ans) {
        if(node == x) {
            ans = max(ans, cost);
            return ;
        }
        
        vis[node] = true;
        for(int nbr : adj[node]) {
            if(!vis[nbr])
                DFS(nbr, adj, vis, cost + 1, x, ans);
        }
    }
    
    int nodeLevel(vector<vector<int>>& adj, int x) {
        int V = adj.size();
        
        int ans = -1;
        vector<int> vis(V, false);
        DFS(0, adj, vis, 0, x, ans);
        
        return ans;
    }
};









// TC : O(V + E), SC: O(V)
class Solution {
public:
    int nodeLevel(vector<vector<int>>& adj, int x) {
        int V = adj.size();

        vector<int> vis(V, false);
        queue<int> que;
        vector<int> cost(V, INT_MAX);

        vis[0] = true;
        que.push(0);
        cost[0] = 0;

        while(!que.empty()) {
            int front = que.front();
            que.pop();
            
            for(int nbr : adj[front]) {
                if(vis[nbr])
                    cost[nbr] = min(cost[nbr], cost[front] + 1);
                else {
                    vis[nbr] = true;
                    que.push(nbr);
                    cost[nbr] = cost[front] + 1;
                }
            }
        }
        
        return (cost[x] == INT_MAX) ? -1 : cost[x];
    }
};