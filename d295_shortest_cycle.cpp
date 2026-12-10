/*
Given an undirected graph with V vertices numbered from 0 to V-1, represented by a 2D adjacency list adj[][], where adj[i] contains all vertices adjacent to vertex i.
Find the length of the shortest cycle in the graph. If the graph does not contain any cycle, return -1.
Note: A cycle is a path that starts and ends at the same vertex without repeating any edge or vertex (except the start/end vertex). The shortest cycle is the one with
the minimum number of edges.

Examples:
Input: adj[][] = [[5, 6], [5, 6, 4], [6, 3], [2, 4], [3, 1], [0, 1], [0, 1, 2]]
Output: 4
Explanation: Possible cycles are: 
0 -> 5 -> 1 -> 6 -> 0 (length = 4)
1 -> 4 -> 3 -> 2 -> 6 -> 1 (length = 5)
The smallest one is 0 -> 5 -> 1 -> 6 -> 0, with length 4. 

Input: adj[][] = [[5, 6], [2, 4, 5, 6], [1, 6, 3], [2, 4], [1, 3], [0, 1], [0, 1, 2]]
Output: 3
Explanation: Possible cycles include:
1 -> 2 -> 6 -> 1 (length = 3)
1 -> 2 -> 3 -> 4 -> 1 (length = 4)
0 -> 5 -> 1 -> 6 -> 0 (length = 4)
The smallest one is 1 -> 2 -> 6 -> 1, with length 3.

Constraints:
1 ≤ adj.size() ≤ 10^3
0 ≤ adj[i][j] < adj.size()
The graph does not contain self-loops or parallel edges.
*/
// Not solved yet.
#include<iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;






// TC : O(V*(v + E)) SC : O(V)
class Solution {
public:
    int bfs(int start, vector<vector<int>> &adj) {
        int V = adj.size();
    
        // Distance and parent arrays
        vector<int> dist(V, (int)(1e9));
        vector<int> par(V, -1);
    
        queue<int> q;
        dist[start] = 0;
        q.push(start);
    
        int ans = INT_MAX;
    
        while (!q.empty()) {
            int x = q.front();
            q.pop();
    
            for (int child : adj[x]) {
                // If not visited yet
                if (dist[child] == (int)(1e9)) {
                    dist[child] = dist[x] + 1;
                    par[child] = x;
                    q.push(child);
                }
    
                // If already visited and not the parent, cycle found
                else if (par[x] != child && par[child] != x)
                    ans = min(ans, dist[x] + dist[child] + 1);
            }
        }
    
        return ans;
    }

    int shortCycle(vector<vector<int>>& adj) {
        int V = adj.size();
        int ans = INT_MAX;
        
        // Run BFS from every vertex
        for (int i = 0; i < V; i++)
            ans = min(ans, bfs(i, adj));
        
        // If no cycle found
        if (ans == INT_MAX)
            return -1;
        
        return ans;
    }
};