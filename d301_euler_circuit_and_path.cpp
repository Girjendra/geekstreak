/*
An Eulerian Path is a path in a graph that visits every edge exactly once. An Eulerian Circuit is an Eulerian Path that starts and ends at the same vertex.
Given an undirected graph represented by an adjacency list adj[][], where adj[i] contains all vertices connected to vertex i by an edge, determine whether
the graph contains an Eulerian Path or an Eulerian Circuit.
Return 2 if the graph contains an Eulerian Circuit.
Return 1 if the graph contains an Eulerian Path but not an Eulerian Circuit.
Return 0 if the graph contains neither.

Examples
Input: adj[][] = [[1, 2], [0, 2], [0, 1]]
Output: 2
Explanation: Following is an eulerian circuit in the mentioned graph: 1 -> 2 -> 0 -> 1

Input: adj[][] = [[1, 2], [0], [0]]
Output: 1
Explanation: Following is an eulerian path in the mentioned graph: 1 -> 0 -> 2

Constraints:
1 ≤ adj.size() ≤ 10^5
0 ≤ adj[i][j] < adj.size()
*/
// Not solved yet.
#include<iostream>
#include <vector>
using namespace std;








// TC = O(V + E) SC = O(V)
class Solution {
public:
    // Performs DFS traversal from the given vertex.
    void dfsUtil(int u, vector<bool> &vis, vector<vector<int>> &adj) {
        vis[u] = true;

        for (auto v : adj[u])
            if (!vis[v])
                dfsUtil(v, vis, adj);
    }

    // Checks whether all vertices with non-zero degree
    // belong to the same connected component.
    bool isConnected(vector<vector<int>> &adj) {
        int V = adj.size();
        vector<bool> vis(V, false);

        // Find the first vertex having a non-zero degree.
        int i;
        for (i = 0; i < V; i++)
            if (adj[i].size() > 0)
                break;

        // Graph has no edges.
        if (i == V)
            return true;

        // Traverse all reachable vertices.
        dfsUtil(i, vis, adj);

        // Check whether all non-zero degree vertices are visited.
        for (i = 0; i < V; i++)
            if (!vis[i] && adj[i].size() > 0)
                return false;

        return true;
    }
    
    int isEulerCircuit(vector<vector<int>>& adj) {
            int V = adj.size();
            
            // Graph must be connected.
            if (!isConnected(adj))
                return 0;
            
            int odd = 0;
            
            // Count the vertices having odd degree.
            for (int i = 0; i < V; i++)
                if (adj[i].size() & 1)
                    odd++;
            
            // More than two odd-degree vertices.
            if (odd > 2)
                return 0;
            
            // Return 2 for Euler Circuit and 1 for Euler Path.
            return odd ? 1 : 2; 
    }
};