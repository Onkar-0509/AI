#include <bits/stdc++.h>
using namespace std;

// Check if assigning color c to vertex v is valid
bool isSafe(int v, const vector<vector<int>>& adj, 
            const vector<string>& colorNames, 
            const vector<int>& colorAssigned, int c) 
{
    for (int u : adj[v]) {
        if (colorAssigned[u] == c) return false; 
    }
    return true;
}

// Backtracking function
bool solveColoring(int v, int n, int m, 
                   const vector<vector<int>>& adj, 
                   vector<int>& colorAssigned) 
{
    if (v == n) return true; // all vertices colored

    for (int c = 0; c < m; c++) { 
        if (isSafe(v, adj, {}, colorAssigned, c)) {
            colorAssigned[v] = c;
            
            if (solveColoring(v + 1, n, m, adj, colorAssigned)) 
                return true;

            colorAssigned[v] = -1; // backtrack
        }
    }
    return false;
}

int main() {
    int n, m, e;

    cout << "Enter number of vertices: ";
    cin >> n;
    cout << "Enter number of colors (m): ";
    cin >> m;

    vector<string> colorNames(m);
    cout << "Enter " << m << " color names:\n";
    for (int i = 0; i < m; i++) {
        cin >> colorNames[i];
    }

    cout << "Enter number of edges: ";
    cin >> e;

    vector<vector<int>> adj(n);
    cout << "Enter edges (u v) 0-based index:\n";
    for (int i = 0; i < e; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> colorAssigned(n, -1);

    if (solveColoring(0, n, m, adj, colorAssigned)) {
        cout << "\nColoring Result:\n";
        for (int i = 0; i < n; i++) {
            cout << "Vertex " << i << " -> " << colorNames[colorAssigned[i]] << "\n";
        }
    } else {
        cout << "\nNo valid coloring possible with given colors.\n";
    }

    return 0;
}
