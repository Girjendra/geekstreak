/*
Given an undirected graph represented by an adjacency list adj[][] and two vertices u and v, find the minimum number of edges in a path from
vertex u to vertex v.
If no path exists between the two vertices, return -1.

Examples:
Input: adj[][] = [[1], [0, 2], [1, 3], [2, 4, 5], [3, 5], [4, 3]], u = 2, v = 5
Output: 2
Explanation: The path between vertex 2 and vertex 5: 2 -> 3 -> 5, has 2 edges.

Input: adj[][] = [[2, 3], [2], [1, 0], [0], [5], [4]], u = 1, v = 5
Output: -1
Explanation: There is no path between the two vertices.

Constraints:
2 ≤ adj.size() ≤ 10^5
0 ≤ adj[i][j], u, v < adj.size()
u != v
*/
// Understood the problem and solved using both the approaches, one is DFS and another is BFS.
#include<iostream>
#include <vector>
#include <climits>
#include <queue>
using namespace std;








// TC : O(!V * V + E) SC : O(V)
class Solution {
public:
    int solve(int u, int v, vector<vector<int>> &adj, vector<bool>& vis, int edges) {
        if(u == v)
            return edges;

        int ans = INT_MAX;
        vis[u] = true;
        for(int it : adj[u])
            if(!vis[it])
                ans = min(ans, solve(it, v, adj, vis, edges + 1));
        
        vis[u] = false;
        return ans;
    }
    
    int minEdges(vector<vector<int>> &adj, int u, int v) {
        int n = adj.size();
        vector<bool> vis(n, false);
        
        int ans = solve(u, v, adj, vis, 0);
        if(ans != INT_MAX)
            return ans;
        else
            return -1;
    }
};









// TC : O(V + E) SC : O(V)
class Solution {
public:
    int BFS(int u, int v, vector<vector<int>> &adj) {
        int n = adj.size();
        queue<int> que;
        que.push(u);
        
        vector<bool> vis(n, false);
        vis[u] = true;
        vector<int> dist(n, INT_MAX);
        dist[u] = 0;
        
        while(!que.empty()) {
            int top = que.front();
            que.pop();
            
            for(int it : adj[top]) {
                if(!vis[it]) {
                    que.push(it);
                    vis[it] = true;    
                    dist[it] = min(dist[it], dist[top] + 1);
                }
            }
        }
        
        return (dist[v] == INT_MAX) ? -1 : dist[v];
    }

    int minEdges(vector<vector<int>> &adj, int u, int v) {
        return BFS(u, v, adj);
    }
};