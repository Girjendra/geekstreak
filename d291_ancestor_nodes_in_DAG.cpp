/*
Given a Directed Acyclic Graph (DAG) with V vertices numbered from 0 to V - 1, represented as an adjacency list adj[][], where adj[u] contains all vertices
directly reachable from vertex u.
Return a 2D array containing all ancestors of each vertex, sorted in ascending order.
A vertex u is considered an ancestor of vertex v if there exists a directed path from u to v in the graph.

Examples:
Input: adj[][] = [[4], [2], [], [], [1, 3]]
Output: [[], [0, 4], [0, 1, 4], [0, 4], [0]]
Explanation: 
There is no ancestor of 0.
Ancestors of 1 are 0, 4.
Ancestors of 2 are 0, 1, 4.
Ancestors of 3 are 0, 4.
Ancestors of 4 is 0.

Input: adj[][] = [[1, 2], [2], [3], []]
Output: [[], [0], [0, 1], [0, 1, 2]]
Explanation:
There is no ancestor of 0.
Ancestors of 1 is 0.
Ancestors of 2 are 0, 1.
Ancestors of 3 are 0, 1, 2.

Constraints:
1 ≤ adj.size() ≤ 10^3
0 ≤ adj[i][j] < adj.size()
*/
// Not solved yet.
#include<iostream>
#include <vector>
#include <set>
#include <stack>
using namespace std;








// TC : O(V*(V + E)) SC : O(V^2)
class Solution {
public:
    void dfs(int u, vector<vector<int>> &adj, vector<bool> &vis) {
        vis[u] = true;
        for (int v : adj[u])
            if (!vis[v])
                dfs(v, adj, vis);
    }
    
    vector<vector<int>> findAncestors(vector<vector<int>> &adj) {
        int n = adj.size();

        vector<vector<int>> res(n);
        for (int i = 0; i < n; i++) {
            vector<bool> vis(n, false);
            dfs(i, adj, vis);
    
            for (int j = 0; j < n; j++)
                if (vis[j] && i != j)
                    res[j].push_back(i);
        }
    
        return res;
    }
};










// TC : O(V*(V + E)) SC : O(V^2 + E)
class Solution {
public:
    void dfs(int u, vector<vector<int>>& adj, vector<bool>& vis, stack<int>& st) {
        vis[u] = true;
        for(int v : adj[u])
            if(!vis[v])
                dfs(v, adj, vis, st);

        st.push(u);
    }

    vector<vector<int>> findAncestors(vector<vector<int>>& adj) {
        int n = adj.size();

        stack<int> st;
        vector<bool> vis(n, false);

        // Generate topological ordering.
        for(int i = 0; i < n; i++)
            if(!vis[i])
                dfs(i, adj, vis, st);

        vector<int> topo;
        while(!st.empty()) {
            topo.push_back(st.top());
            st.pop();
        }
        
        vector<set<int>> ancestors(n);
        // Propagate ancestors in topological order.
        for(int u : topo) {
            for(int v : adj[u]) {
                ancestors[v].insert(u);

                for(int x : ancestors[u])
                    ancestors[v].insert(x);
            }
        }

        // Convert sets into sorted result vectors.
        vector<vector<int>> res(n);
        for(int i = 0; i < n; i++)
            res[i] = vector<int>(ancestors[i].begin(), ancestors[i].end());

        return res;
    }
};