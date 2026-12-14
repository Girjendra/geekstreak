/*
Given an undirected graph consisting of V vertices numbered from 0 to V - 1, represented by an adjacency list adj[][],
and an integer m, check whether the graph can be colored using at most m different colors such that no two adjacent vertices have the same color.
Note: The graph may be connected or disconnected.

Examples:
Input: adj[][] = [[1, 3, 2], [0, 3], [3, 0], [1, 2, 0]], m = 3
Output: true
Explanation: It is possible to color the given graph using 3 colors, for example, one of the possible ways vertices can be colored as follows:
Vertex 0: Color 1
Vertex 1: Color 2
Vertex 2: Color 2
Vertex 3: Color 3

Input: adj[][] = [[1, 2], [0, 2], [0, 1]], m = 2
Output: false
Explanation: It is not possible to color the given graph using only 2 colors because vertices 0, 1, and 2 form a triangle.

Constraints:
adj.size() ≤ 10
0 ≤ adj[i][j] < adj.size()
1 ≤ m ≤ adj.size()
*/
// Solved using first approach by my own and understood the second approach from GFG article.
#include<iostream>
#include <vector>
using namespace std;








// TC : O((V + E) * m^V) SC : O(V)
class Solution {
public:
    bool goodcolor(vector<vector<int>> &adj, vector<int> col) {
        for (int i = 0; i < col.size(); i++) {
            for (auto it : adj[i]) {
                if (i!= it && col[i] == col[it])
                    return false;
            }
        }

        return true;
    }

    bool generateColor(int i, vector<int> col, int m, vector<vector<int>> &adj) {
        if (i >= col.size()) {
            if (goodcolor(adj, col))
                return true;
    
            return false;
        }
    
        for (int j = 0; j < m; j++) {
            col[i] = j;
            if (generateColor(i + 1, col, m, adj))
                return true;

            col[i] = -1;
        }
    
        return false;
    }

    bool graphColoring(vector<vector<int>> &adj, int m) {
        int v = adj.size();
        vector<int> color(v, -1);
    
        return generateColor(0, color, m, adj);        
    }
};









// TC : O(V * m^V) SC : O(V)
class Solution {
public:
    bool issafe(int vertex, int col, vector<vector<int>> &adj, vector<int> &color) {
        for (auto it : adj[vertex])
            if (color[it] != -1 && col == color[it])
                return false;
        
        return true;
    }

    bool cancolor(int vertex, int m, vector<vector<int>> &adj, vector<int> &color) {
        if (vertex == color.size())
            return true;

        for (int i = 0; i < m; i++) {
            if (issafe(vertex, i, adj, color)) {
                color[vertex] = i;
                if (cancolor(vertex + 1, m, adj, color))
                    return true;
    
                color[vertex] = -1;
            }
        }

        return false;
    }

    bool graphColoring(vector<vector<int>> &adj, int m) {
        int v = adj.size();
        
        vector<int> color(v, -1);
        return cancolor(0, m, adj, color);       
    }
};