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
// Not solved yet.
#include<iostream>
#include <vector>
#include <stack>
using namespace std;









class Solution {
public:
    void fillOrder(int u, vector<vector<int>> &adj, vector<bool> &visited, stack<int> &st) {
        visited[u] = true;
    
        for (int v : adj[u])
            if (!visited[v])
                fillOrder(v, adj, visited, st);

        st.push(u);
    }
    
    void dfsTranspose(int u, vector<vector<int>> &transpose, vector<bool> &visited) {
        visited[u] = true;
    
        for (int v : transpose[u])
            if (!visited[v])
                dfsTranspose(v, transpose, visited);
    }
    
    int countSCC(vector<vector<int>> &adj) {
        int n = adj.size();
        vector<vector<int>> transpose(n);
    
        for (int u = 0; u < n; u++)
            for (int v : adj[u])
                transpose[v].push_back(u);
    
        stack<int> st;
        vector<bool> visited(n, false);
    
        for (int i = 0; i < n; i++)
            if (!visited[i])
                fillOrder(i, adj, visited, st);
    
        fill(visited.begin(), visited.end(), false);
    
        int sccCount = 0;
        while (!st.empty()) {
            int u = st.top();
            st.pop();
    
            if (!visited[u]) {
                dfsTranspose(u, transpose, visited);
                sccCount++;
            }
        }
    
        return sccCount;
    }
};