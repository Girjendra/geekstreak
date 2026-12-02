/*
Given an undirected graph represented by an adjacency list adj[][], check whether the graph is bipartite or not.
A bipartite graph is a graph whose vertices can be colored using two colors such that no two adjacent vertices have
the same color. Equivalently, the vertices can be divided into two disjoint sets such that:
Every edge connects a vertex from one set to a vertex in the other set.
No edge connects two vertices within the same set.

Examples:
Input: adj[][] = [[1], [0, 2], [1]]
Bipartite-Graph
Output: true
Explanation: The vertices can be colored using two colors such that every pair of adjacent vertices has different colors.

Input: adj[][] = [[3, 2], [2], [0, 1, 3], [0, 2]]
Output: false 
Explanation: The vertices form a triangle, so it is not possible to color them using two colors without two adjacent vertices
having the same color.

Constraints:
2 ≤ adj.size() ≤ 5 * 104
0 ≤ adj[i][j] < adj.size()
*/
// Solved both the approaches by my own.
#include<iostream>
#include <vector>
#include <queue>
using namespace std;










// TC = O(V + E) SC = O(V)
class Solution {
public:
    bool DFS(int node, vector<vector<int>> &adj, vector<bool>& vis, vector<int>& color) {
        vis[node] = true;
        
        for(int v : adj[node]) {
            if(!vis[v]) {
                color[v] = !color[node];
            
                if(!DFS(v, adj, vis, color))
                    return false;
            }
            else if(color[v] == color[node])
                return false;
        }
        
        return true;
    }
    
    bool isBipartite(vector<vector<int>> &adj) {
        int n = adj.size();
        vector<bool> vis(n, false);
        vector<int> color(n, -1);
        
        for(int i = 0; i < n; i++) {
            if(!vis[i]) {
                color[i] = 0;
                if(!DFS(i, adj, vis, color))
                    return false;
            }
        }
        
        return true;
    }
};










// TC = O(V + E) SC = O(V)
class Solution {
public:
    bool BFS(int node, vector<vector<int>> &adj, vector<bool>& vis, vector<int>& color) {
        vis[node] = true;
        color[node] = 0;
        
        queue<int> que;
        que.push(node);
        
        while(!que.empty()) {
            int front = que.front();
            que.pop();
            
            for(int v : adj[front]) {
                if(!vis[v]){  
                    que.push(v);
                    vis[v] = true;
                    color[v] = !color[front];
                }
                else if(color[v] == color[front])
                    return false;
            }
        }
        
        return true;
    }

    bool isBipartite(vector<vector<int>> &adj) {
        int n = adj.size();
        vector<bool> vis(n, false);
        vector<int> color(n, -1);
        
        for(int i = 0; i < n; i++)
            if(!vis[i])
                if(!BFS(i, adj, vis, color))
                    return false;

        return true;
    }
};