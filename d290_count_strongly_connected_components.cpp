/*
Given a directed graph with V vertices labeled from 0 to V - 1, represented by an adjacency list adj[][], find the number of strongly connected
components (SCCs) in the graph.
A strongly connected component is a maximal set of vertices in which every vertex is reachable from every other vertex in the same set.

Examples:
Input: adj[][] = [[1], [2], [0, 3], [4], [3, 5], []]
Output: 3
Explanation: The strongly connected components are: {0, 1, 2}, {3, 4} and {5}. Therefore, the total number of SCCs is 3.

Input: adj[][] = [[1], [2], [0]]
Output: 1
Explanation: All of the nodes are connected to each other. So, there's only one SCC.

Constraints:
1 ≤ adj.size() ≤ 10^5
0 ≤ adj[i][j] < adj.size()
*/
// 
#include<iostream>
#include <vector>
#include <stack>
#include <queue>
#include <unordered_set>
using namespace std;








// TC : O(V*(V + E)) SC : O(V^2 + V + E)
// This approach uses Disjoint Set Union (DSU) to find strongly connected components using Reachability between each other.
class Solution {
public:
    // Find root of the set containing x (with path compression)
    int find(int x, vector<int> &parent) {
        if (parent[x] != x)
            parent[x] = find(parent[x], parent);
        return parent[x];
    }
    
    // Union by rank
    void unite(int x, int y, vector<int> &parent, vector<int> &rnk) {
        int px = find(x, parent), py = find(y, parent);

        if (px == py) return;

        if (rnk[px] < rnk[py])
            swap(px, py);

        parent[py] = px;

        if (rnk[px] == rnk[py])
            rnk[px]++;
    }

    // BFS to find all vertices reachable from src
    vector<bool> bfsReach(int src, vector<vector<int>> &adj) {
        int n = adj.size();
        vector<bool> visited(n, false);
        queue<int> q;

        visited[src] = true;
        q.push(src);

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (int v : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }

        return visited;
    }
    
    int countSCC(vector<vector<int>>& adj) {
        int n = adj.size();
    
        // Compute reachability set for every vertex
        vector<vector<bool>> reach(n);
    
        for (int i = 0; i < n; i++)
            reach[i] = bfsReach(i, adj);
            
        // Initialize DSU
        vector<int> parent(n), rnk(n, 0);

        for (int i = 0; i < n; i++)
            parent[i] = i;
            
        // Union vertices that can reach each other
        for (int u = 0; u < n; u++)
            for (int v = u + 1; v < n; v++)
                if (reach[u][v] && reach[v][u])
                    unite(u, v, parent, rnk);
        
        // Count distinct sets (= number of SCCs)
        unordered_set<int> roots;
        for (int i = 0; i < n; i++)
            roots.insert(find(i, parent));

        return roots.size();
    }
};









// TC : O(V + E) SC : O(V + E)
// This approach uses Kosaraju's algorithm.
/*
Kosaraju's Algorithm Steps:
1. Perform a DFS on the original graph and store vertices in a stack according to their finishing
    times(Topological Order).
2. Reverse the graph (transpose).
3. Perform DFS on the transposed graph in the order defined by the stack. Each DFS call will give
    one strongly connected component.
*/
class Solution {
public:
    // Store vertices according to their DFS finishing time
    void DFS(int u, vector<vector<int>> &adj, vector<bool> &visited, stack<int> &st) {
        visited[u] = true;

        for (int v : adj[u])
            if (!visited[v])
                DFS(v, adj, visited, st);

        // Push after visiting all adjacent vertices
        st.push(u);
    }
    
    // DFS on the transpose graph to find one SCC
    void dfsTranspose(int u, vector<vector<int>> &transpose, vector<bool> &visited) {
        visited[u] = true;

        for (int v : transpose[u])
            if (!visited[v])
                dfsTranspose(v, transpose, visited);
    }
    
    int countSCC(vector<vector<int>>& adj) {
        int n = adj.size();
        stack<int> st;
        vector<bool> visited(n, false);
        
        // First DFS: store vertices by finishing time
        for (int i = 0; i < n; i++)
            if (!visited[i])
                DFS(i, adj, visited, st);
        
        vector<vector<int>> transpose(n);
        // Build the transpose graph
        for (int u = 0; u < n; u++) {
            visited[u] = 0;
            for (int v : adj[u])
                transpose[v].push_back(u);
        }
            
        int sccCount = 0;
        // Process vertices in decreasing finishing order
        while (!st.empty()) {
            int u = st.top();
            st.pop();
            
            if (!visited[u]) {
                // Each DFS gives one strongly connected component
                dfsTranspose(u, transpose, visited);
                sccCount++;
            }
        }
        
        return sccCount;
    }
};