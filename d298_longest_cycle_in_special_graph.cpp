/*
Given a directed special graph where each vertex has at most one outgoing edge, find the length of the longest cycle in the graph.  The graph is given as adjacency list adj[][].
Return -1 if the graph contains no cycle.

Examples:
Input: adj[][] = [[5], [0], [4], [1], [6], [6], [3]]
Output: 5

Explanation: The longest cycle in the graph is: 0 -> 5 -> 6 -> 3 -> 1 -> 0.The cycle contains 5 distinct vertices, so its length is 5.
Input: adj[][] = [[1], [2], [3], [0], [1], [4], [2], [6]]
Output: 4
Explanation: The longest cycle in the graph is: 0 -> 1 -> 2 -> 3 -> 0. Therefore, the longest cycle has length 4.

Constraints:
1 ≤ adj.size() ≤ 10^4
0 ≤ adj[i][j] < adj.size()
Each vertex has at most one outgoing edge.
*/
// I derived the kahn's Algorithm approach by my own and understood the DFS approach from the solution of the problem.
#include<iostream>
#include <vector>
#include <unordered_map>
#include <queue>
#include <functional>
using namespace std;






// TC: O(V), SC: O(V)
// Approach: Kahn's Algorithm (Modified for Longest Cycle)
class Solution {
public:
    int longestCycle(vector<vector<int>>& adj) {
        int V = adj.size();

        // Handle empty graph
        if(V == 0) return -1;

        unordered_map<int, int> m;

        // Kahn's Algorithm: Calculate indegree of each vertex
        for(auto it : adj)
            if(!it.empty())
                m[it[0]]++;

        // Add all vertices with indegree 0 to the queue
        queue<int> q;
        for(int i = 0; i < V; i++)
            if(m[i] == 0)
                q.push(i);

        vector<bool> removed(V, false);

        // Apply Kahn's Algorithm to remove non-cycle vertices
        while(!q.empty()) {
            int u = q.front();
            q.pop();

            removed[u] = true;

            // Reduce the indegree of the adjacent vertex
            if(!adj[u].empty()) {
                int v = adj[u][0];
                m[v]--;

                // If indegree becomes 0, add the vertex to the queue
                if(m[v] == 0)
                    q.push(v);
            }
        }

        // Lambda function to calculate the length of a cycle
        function<int(vector<vector<int>>&, vector<int>&, int)> getLength =
            [](vector<vector<int>>& adj, vector<int>& vis, int i) {

            int ans = 1;
            vis[i] = true;
            int st = adj[i][0];

            // Traverse the cycle until we reach the starting vertex
            while(st != i) {
                vis[st] = true;
                ans++;
                st = adj[st][0];
            }

            return ans;
        };

        int ans = -1;
        vector<int> vis(V, false);

        // Find the longest cycle among the remaining vertices
        for(int i = 0; i < V; i++)
            if(!removed[i] && !vis[i])
                ans = max(ans, getLength(adj, vis, i));

        return ans;
    }
};










// TC : O(V) SC : O(V)
class Solution {
public:
    int DFS(vector<vector<int>>& adj, vector<int>& vis, vector<int>& dist, int node) {
        // Mark the current node as visited
        vis[node] = true;
        int ans = -1;

        // Process the outgoing neighbor, if it exists
        if(!adj[node].empty()) {
            int nbr = adj[node][0];

            // If the neighbor is unvisited, continue DFS
            if(!vis[nbr]) {
                // Assign distance from the starting node
                dist[nbr] = dist[node] + 1;
                ans = max(ans, DFS(adj, vis, dist, nbr));
            }
            // If the neighbor is in the current recursion path, a cycle is found
            else if(dist[nbr] != -1) {
                // Calculate the cycle length
                ans = max(ans, dist[node] - dist[nbr] + 1);
            }
        }

        // Remove the current node from the recursion path
        dist[node] = -1;
        return ans;
    }

    int longestCycle(vector<vector<int>>& adj) {
        int V = adj.size();

        // Handle an empty graph
        if(V == 0)
            return -1;

        int ans = -1;
        vector<int> vis(V, false);
        vector<int> dist(V, -1);

        // Start DFS from every unvisited node
        for(int i = 0; i < V; i++) {
            if(!vis[i]) {
                // Set the starting node's distance to 0
                dist[i] = 0;
                ans = max(ans, DFS(adj, vis, dist, i));
            }
        }

        return ans;
    }
};