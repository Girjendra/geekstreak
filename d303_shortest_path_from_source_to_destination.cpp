/*
Given an undirected weighted graph with V vertices numbered from 1 to V, represented by an adjacency list adj[][][], where adj[u] contains pairs [v, w] representing
an undirected edge between vertices u and v with weight w.
You are also given two vertices src and dest. Find the shortest path from src to dest.
If multiple shortest paths exist with the same total weight, return the one whose sequence of vertices is lexicographically smallest.
If no path exists between src and dest, return {-1}.
Note: The graph contains only positive-weighted edges.

Examples:
Input: adj[][][] = [[[2, 2], [4, 1]], [[1, 2], [5, 5], [3, 4]], [[2, 4], [4, 3], [5, 1]], [[1, 1], [3, 3]], [[2, 5], [3, 1]]], src = 1, dest = 5
Output: [1, 4, 3, 5]
Explanation: The shortest path from vertex 1 to vertex 5 is 1 -> 4 -> 3 -> 5 with a total weight of 5.

Input: adj[][][] = [[[2, 1], [3, 1]], [[1, 1], [4, 1], [5, 2]], [[1, 1], [4, 1]], [[2, 1], [3, 1], [6, 1]], [[2, 2], [6, 1]], [[4, 1], [5, 1]]], src = 1, dest = 6
Output: [1, 2, 4, 6]
Explanation: There are two shortest paths from 1 to 6 with total weight 3: 1 -> 2 -> 4 -> 6 and 1 -> 3 -> 4 -> 6. 
Since [1, 2, 4, 6] is lexicographically smaller, it is returned.

Input: adj[][][] = [[[2, 4]], [[1, 4], [3, 2]], [[2, 2]], [[5, 1]], [[4, 1]]], src = 1, dest = 5
Output: [-1]
Explanation: Since there is no path between vertices 1 and 5, so return [-1].

Constraints:
2 ≤ adj.size() ≤ 5 * 10^4
1 ≤ adj[i][j][0], src, dest ≤ adj.size()
1 ≤ adj[i][j][1] ≤ 10^4
src != dest
*/
// The first approach is solved by me on my own, and understood second approach from the solution.
#include<iostream>
#include <vector>
#include <climits>
#include <queue>
using namespace std;








// TC : O(V! * V) SC : O(V + E)
class Solution {
public:
    void DFS(int node, int dest,
            vector<vector<vector<int>>>& adj,
            vector<bool>& vis, long long& ans, long long cost,
            vector<int>& curpath, vector<int>& ansPath) {

        // Update the shortest and lexicographically smallest path.
        if(node == dest) {
            if(cost < ans || (cost == ans && curpath < ansPath)) {
                ans = cost;
                ansPath = curpath;
            }
            return;
        }

        vis[node] = true;

        // Explore all unvisited adjacent vertices.
        for(auto it : adj[node - 1]) {
            int v = it[0];
            int w = it[1];

            if(!vis[v]) {
                curpath.push_back(v);

                DFS(v, dest, adj, vis, ans, cost + w, curpath, ansPath);

                // Backtrack the current path.
                curpath.pop_back();
            }
        }

        // Backtrack the visited state.
        vis[node] = false;
    }

    vector<int> shortestPath(vector<vector<vector<int>>>& adj, int src, int dest) {
        int V = adj.size();

        long long ans = LLONG_MAX;
        vector<int> ansPath;
        vector<int> curpath = {src};
        vector<bool> vis(V + 1, false);

        // Explore all possible simple paths.
        DFS(src, dest, adj, vis, ans, 0, curpath, ansPath);

        // Return {-1} if no path exists.
        return ansPath.empty() ? vector<int>{-1} : ansPath;
    }
};









// TC : O((V + E) * log(V)) SC : O(V + E)
class Solution {
public:
    vector<int> shortestPath(vector<vector<vector<int>>> &adj, int src, int dest) {
        int V = adj.size();
        
        // Distance array.
        vector<int> dist(V + 1, INT_MAX);
        
        // Visited array.
        vector<bool> vis(V + 1, false);
        
        // Min-heap storing {distance, node}.
        priority_queue<
            pair<int, int>,
            vector<pair<int, int>>,
            greater<pair<int, int>>
        > pq;
        
        dist[dest] = 0;
        pq.push({0, dest});
        
        // Dijkstra from destination.
        while (!pq.empty()) {
            int d = pq.top().first;
            int node = pq.top().second;
            pq.pop();
        
            // Skip already finalized nodes.
            if (vis[node])
                continue;
        
            vis[node] = true;
        
            // adj[node - 1] holds neighbors of node.
            for (auto &edge : adj[node - 1]) {
                int adjNode = edge[0];
                int wt = edge[1];
        
                if (!vis[adjNode] && d + wt < dist[adjNode]) {
                    dist[adjNode] = d + wt;
                    pq.push({dist[adjNode], adjNode});
                }
            }
        }
        
        // No path exists.
        if (dist[src] == INT_MAX)
            return {-1};
        
        // Construct lexicographically smallest shortest path.
        vector<int> path = {src};
        int node = src;
        
        while (node != dest) {
            int nextNode = -1;
        
            for (auto &edge : adj[node - 1]) {
                int adjNode = edge[0];
                int wt = edge[1];
        
                // Check if this edge is on a shortest path.
                if (dist[adjNode] != INT_MAX && dist[node] == dist[adjNode] + wt) {
                    // Pick the smallest node.
                    if (nextNode == -1 || adjNode < nextNode)
                        nextNode = adjNode;
                }
            }
        
            node = nextNode;
            path.push_back(node);
        }
        
        return path;
    }
};