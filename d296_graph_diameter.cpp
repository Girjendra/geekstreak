/*
Given an undirected connected graph with V vertices numbered from 0 to V - 1, represented as an adjacency list adj[][], where adj[u] contains all vertices directly
connected to vertex u.
Find the diameter of the graph. Diameter of a graph is the number of edges in the longest path between any two vertices in the graph.
Note: The graph does not contain any cycles.

Examples:
Input: adj[][] = [[1, 4], [0, 3, 2], [1, 5], [1], [0], [2]]
Output: 4
Explanation: The longest path in the graph is from vertices 4 to vertices 5 (4 -> 0 -> 1 -> 2 -> 5).

Input: adj[][] = [[2, 4, 3], [3, 6], [0], [0, 1, 5], [0], [3], [1]]    
Output: 4
Explanation: The longest path in the graph is from vertices 2 to vertices 6 (2 -> 0 -> 3 -> 1 -> 6).

Constraints:
2 ≤ adj.size() ≤ 10^5
0 ≤ adj[i][j] < adj.size()
*/
// Not solved yet.
#include<iostream>
#include <vector>
using namespace std;







// TC : O(V + E) SC : O(V)
class Solution {
public:
    void farthestNode(int curr, vector<vector<int>> &adj, int currentDist, vector<int> &dist, vector<bool> &visited) {
        if (visited[curr])
            return;

        if (dist[0] < currentDist) {
            // contains an array with index 0
            // having max dist and index 1 having
            // node at that distance from src
            dist[0] = currentDist;
            dist[1] = curr;
        }
    
        visited[curr] = true;
        for (int next : adj[curr]) {
            if (!visited[next])
                farthestNode(next, adj, currentDist + 1, dist, visited);
        }
    }
    
    int diameter(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<int> dist = {0, 0};
        vector<bool> visited(n + 1, false);
        
        // finding node at max distance from 0th node
        farthestNode(0, adj, 0, dist, visited);
        int end1 = dist[1];
        
        dist = {0, 0};
        
        // finding node at max distance
        // from end1 of diameter
        vector<bool> visited2(n, false);
        farthestNode(end1, adj, 0, dist, visited2);
        return dist[0];
    }
};