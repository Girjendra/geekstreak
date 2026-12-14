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
// Solved both the approaches almost by myself.
#include<iostream>
#include <vector>
#include <queue>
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








// TC : O(V + E) SC : O(V)
// This approach uses Kahn's algorithm that is derived by me.
class Solution {
public:
    bool isCyclic(vector<vector<int>>& adj) {
        int V = adj.size();
        
        // Array to store in-degree of each vertex
        vector<int> inDegree(V, 0);

        queue<int> q;

        // Count of visited (processed) nodes
        int visited = 0;

        // Compute in-degrees of all vertices
        for (int u = 0; u < V; u++)
            for (int v : adj[u])
                inDegree[v]++;

        // Add all vertices with in-degree 0 to the queue
        for (int u = 0; u < V; u++)
            if (inDegree[u] == 0)
                q.push(u);

        // Perform BFS (Topological Sort)
        while (!q.empty()) {
            int u = q.front();
            q.pop();

            visited++;
            // Reduce in-degree of neighbors
            for (int v : adj[u]) {
                inDegree[v]--;

                if (inDegree[v] == 0)
                    // Add to queue when in-degree becomes 0
                    q.push(v);
            }
        }

        // If visited nodes != total nodes, a cycle exists
        return visited != V;
    }
};