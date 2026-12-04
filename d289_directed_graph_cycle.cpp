/*
Given a directed graph with V vertices, numbered from 0 to V - 1, represented by an adjacency list adj[][], where adj[u] contains all vertices
reachable from vertex u through a directed edge, check whether the graph contains a cycle.
Return true if cycle exists, otherwise; return false.
Note: The graph may have multiple connected components. Self-loops are allowed, but repeated edges are not allowed.

Examples:
Input: adj[][] = [[1], [2], [0, 3], []]
Output: true
Explanation: The diagram clearly shows a cycle 0 -> 1 -> 2 -> 0.

Input: adj[][] = [[1, 2], [2], [3], []]
Output: false
Explanation: The graph does not contain any cycle.

Constraints:
1 ≤ adj.size() ≤ 10^5
0 ≤ adj[i][j] < adj.size()
*/
// Not solved yet.
#include<iostream>
#include <vector>
using namespace std;








// TC : O(V + E) SC : O(V)
class Solution {
public:
    bool DFS(int node, vector<vector<int>>& adj, vector<bool>& vis, vector<bool>& pathVis) {
        vis[node] = true;
        pathVis[node] = true;

        for(int v : adj[node]) {
            if(!vis[v]) {
                if(DFS(v, adj, vis, pathVis))
                    return true;
            }
            else if(pathVis[v])
                return true;
        }

        pathVis[node] = false;
        return false;
    }

    bool isCyclic(vector<vector<int>>& adj) {
        int V = adj.size();
        vector<bool> vis(V, false);
        vector<bool> pathVis(V, false);

        for(int i = 0; i < V; i++) {
            if(!vis[i])
                if(DFS(i, adj, vis, pathVis))
                    return true;
        }

        return false;
    }
};