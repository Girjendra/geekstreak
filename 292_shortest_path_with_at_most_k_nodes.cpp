/*
Given a weighted directed graph of V vertices numbered from 0 to V - 1, represented by a 2D array edges[][], where each element edges[i] = {u, v, w} denotes
a directed edge from vertex u to vertex v with cost w, along with three integers src, dst, and k.
Find the minimum cost to travel from src to dst using at most k intermediate nodes. If no such path exists, return -1.
Note: Since the graph is directed, the cost from vertex u to vertex v may differ from the cost from vertex v to vertex u.

Examples:
Input: V = 6, edges[][] = [[0, 1, 10], [1, 2, 20], [1, 3, 10], [2, 5, 30], [3, 4, 10], [4, 5, 10]], src = 0, dst = 5, k = 2
Output: 60
Explanation: Route marked with a red arrow takes cost = 10 + 10 + 10 + 10 = 40 using three nodes. Route marked with green arrow takes cost = 10 + 20 + 30 = 60
using two nodes. Since there can be at most 2 nodes, the answer will be 60.

Input: V = 3, edges[][] = [[0, 1, 10], [0, 2, 50], [1, 2, 10]], src = 0, dst = 2, k = 1
Output: 20
Explanation: Since k is 1, the the green-colored path can be taken with a minimum cost of 20.

Constraints:
1 ≤ V ≤ 100
0 ≤ edges.size() ≤ 104
0 ≤ src, dst, k < V
0 ≤ u, v < V
1 ≤ w ≤ 104
*/
// Not solved yet.
#include<iostream>
#include <vector>
#include <queue>
using namespace std;







// TC : O(E * K) SC  : O(V + E)
class Solution {
public:
    int findCheapestCost(int V, vector<vector<int>>& edges, int src, int dst, int k) {
        
        // if the destination cannot be reached
        if (dst > V)
            return -1;
        
        // Increase k by 1 Because on reaching
        // destination, k becomes k+1
        k = k + 1;
        
        // Making Adjacency List
        vector<pair<int, int>> adj[V];
        
        // U->{v, wt}
        for (auto it : edges)
        {
            adj[it[0]].push_back({it[1], it[2]});
        }
        
        // Vector for Storing prices
        vector<int> prices(V, -1);
        
        // Queue for storing vertex and cost
        queue<pair<int, int>> q;
        
        q.push({src, 0});
        prices[src] = 0;
        
        while (!q.empty())
        {
        
            // If all the k stops are used,
            // then break
            if (k == 0)
                break;
        
            int sz = q.size();
            while (sz--)
            {
                int node = q.front().first;
                int cost = q.front().second;
                q.pop();
        
                for (auto it : adj[node])
                {
                    if (prices[it.first] == -1 or cost + it.second < prices[it.first])
                    {
                        prices[it.first] = cost + it.second;
                        q.push({it.first, cost + it.second});
                    }
                }
            }
            k--;
        }
        return prices[dst];
    }
};