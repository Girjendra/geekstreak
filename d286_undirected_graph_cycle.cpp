/*
Given an undirected graph with V vertices numbered from 0 to V - 1, represented by an adjacency list adj[][], where adj[u] contains all vertices adjacent to
vertex u, find if the graph contains a cycle.
Return true if the graph contains a cycle; otherwise, return false.
Note: The graph may consist of multiple connected components.

Examples:
Input: adj[][] = [[1, 2], [0, 2], [0, 1, 3], [2]]
Output: true
Explanation: 
1 -> 2 -> 0 -> 1 is a cycle.

Input: adj[][] = [[1], [0, 2], [1, 3], [2]]
Output: false
Explanation: 
No cycle in the graph.

Constraints:
2 ≤ adj.size() ≤ 5 * 10^4
0 ≤ adj[i][j] < adj.size()
*/
#include<iostream>
#include <vector>
#include <queue>
using namespace std;









// TC = O(V + E), SC = O(V)
class Solution {
public:
    bool DFS(int node, int parent, vector<vector<int>>& adj, vector<bool>& vis) {
        int n = adj.size();
        vis[node] = true;
        
        bool ans = false;
        for(int v : adj[node]) {
            if(v == parent)
                continue;

            if(vis[v])
                return true;
            
            ans = (ans || DFS(v, node, adj, vis));
        }
        
        return ans;
    }
    
    bool isCycle(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<bool> vis(n, false);
        
        for(int i = 0; i < n; i++) {
            if(!vis[i])
                if(DFS(i, -1, adj, vis))
                    return true;
        }
        
        return false;
    }
};










// TC = O(V + E), SC = O(V)
class Solution {
public:
    bool BFS(int node, vector<vector<int>>& adj, vector<bool>& vis) {
        vis[node] = true;
        queue<pair<int, int>> que;
        que.push({node, -1});
    
        bool ans = false;
        while(!que.empty()) {
            auto it = que.front();
            int front = it.first;
            int parent = it.second;
            que.pop();
            
            for(int v : adj[front]) {
                if(v == parent)
                    continue;
                    
                if(vis[v])
                    return true;
                    
                que.push({v, front});
                vis[v] = true;
            }
        }
        
        return false;
    }
    
    bool isCycle(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<bool> vis(n, false);

        for(int i = 0; i < n; i++) {
            if(!vis[i])
                if(BFS(i, adj, vis))
                    return true;
        }
        
        return false;
    }
};