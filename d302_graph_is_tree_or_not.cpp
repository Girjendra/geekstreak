/*
Given an undirected graph with V vertices numbered from 0 to V - 1 and an edge list edges[][], where each edge is represented as [u, v], indicating
an edge between vertices u and v, check whether the graph is a tree.
Return true if the graph is a tree; otherwise, return false.
Note: The input graph can have self-loops and multiple edges.

Examples:
Input: V = 4, edges = [[0, 1], [0, 2], [1, 2], [2, 3]]
Output: false
Explanation: The graph contains a cycle, therefore it is not a tree.

Input: V = 4, edges = [[0, 1], [1, 2], [2, 3]]
Output: true
Explanation: Every node is connected and the graph has no cycles, so it is a tree.

Constraints:
1 ≤ V ≤ 10^5
0 ≤ edges.size() ≤ 10^5
0 ≤ edges[i][j] < V
edges[i].size() = 2
*/
// DFS solved by my own, and understood the rest two approaches. 
#include<iostream>
#include <vector>
#include <set>
#include <queue>
using namespace std;









// TC = O(V + E), SC = O(V + E)
class Solution {
public:
    // Returns true if a cycle is detected.
    bool DFS(int node, vector<bool>& vis, vector<set<int>>& adj, int parent) {
        vis[node] = true;

        for(int nbr : adj[node]) {
            if(nbr == parent)
                continue;

            // A visited neighbor other than the parent indicates a cycle.
            if(vis[nbr])
                return true;

            if(DFS(nbr, vis, adj, node))
                return true;
        }

        return false;
    }

    bool isTree(int V, vector<vector<int>>& edges) {
        vector<set<int>> adj(V);

        for(auto it : edges) {
            // A self-loop makes the graph cyclic.
            if(it[0] == it[1])
                return false;

            // Reject duplicate undirected edges.
            if(!adj[it[0]].insert(it[1]).second)
                return false;

            adj[it[1]].insert(it[0]);
        }

        vector<bool> vis(V, false);

        // A tree must be acyclic.
        if(DFS(0, vis, adj, -1))
            return false;

        // A tree must also be connected.
        for(int i = 0; i < V; i++)
            if(!vis[i])
                return false;

        return true;
    }
};








// TC = O(V + E), SC = O(V + E)
class Solution {
public:
    bool isTree(int V, vector<vector<int>>& edges) {
        // A tree with V nodes must have exactly V - 1 edges.
        if (edges.size() != V - 1)
            return false;
        
        // Build the adjacency list for the undirected graph.
        vector<vector<int>> adj(V);
        
        for (auto &edge : edges) {
            int u = edge[0];
            int v = edge[1];
        
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        
        // Keep track of visited nodes during BFS.
        vector<bool> visited(V, false);
        queue<int> q;
        
        // Start BFS from node 0.
        visited[0] = true;
        q.push(0);
        
        int visitedCount = 1;
        
        // Perform BFS to check whether all nodes are connected.
        while (!q.empty()) {
            int node = q.front();
            q.pop();
        
            for (int neighbor : adj[node]) {
                // Visit the neighbor if it has not been visited yet.
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    visitedCount++;
                    q.push(neighbor);
                }
            }
        }
        
        // The graph is a tree only if all nodes are connected.
        return visitedCount == V;
    }
};









// TC = O(V + E), SC = O(V)
class Solution {
public:
    // Find the representative of a set using path compression.
    int findParent(int node, vector<int> &parent) {
        if (parent[node] == node)
            return node;
    
        return parent[node] = findParent(parent[node], parent);
    }
    
    // Merge two sets using union by rank.
    bool unionSets(int u, int v, vector<int> &parent, vector<int> &rank)
    {
        int pu = findParent(u, parent);
        int pv = findParent(v, parent);

        // If both nodes have the same parent, adding this edge creates a cycle.
        if (pu == pv)
            return false;

        // Attach the smaller rank tree under the larger rank tree.
        if (rank[pu] < rank[pv])
            parent[pu] = pv;
        else if (rank[pu] > rank[pv])
            parent[pv] = pu;
        else
        {
            parent[pv] = pu;
            rank[pu]++;
        }

        return true;
    }
    
    bool isTree(int V, vector<vector<int>>& edges) {
        // A tree with V nodes must have exactly V - 1 edges.
        if (edges.size() != V - 1)
            return false;
    
        // Initially, every node belongs to its own set.
        vector<int> parent(V);
        vector<int> rank(V, 0);
    
        for (int i = 0; i < V; i++)
            parent[i] = i;
        
        // Process every edge.
        for (auto &edge : edges) {
            int u = edge[0];
            int v = edge[1];

            // If both nodes are already in the same set,
            // this edge creates a cycle.
            if (!unionSets(u, v, parent, rank))
                return false;
        }
    
        // With V - 1 edges and no cycle, the graph is a tree.
        return true;
    }
};