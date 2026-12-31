#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {

        // The center appears in both first two edges
        if (edges[0][0] == edges[1][0] ||
            edges[0][0] == edges[1][1]) {
            return edges[0][0];
        }

        return edges[0][1];
    }
};

int main() {
    Solution obj;

    vector<vector<int>> edges1 = {
        {1, 2},
        {2, 3},
        {4, 2}
    };

    cout << obj.findCenter(edges1) << endl; // 2

    vector<vector<int>> edges2 = {
        {1, 2},
        {5, 1},
        {1, 3},
        {1, 4}
    };

    cout << obj.findCenter(edges2) << endl; // 1

    vector<vector<int>> edges3 = {
        {10, 20},
        {30, 10},
        {40, 10}
    };

    cout << obj.findCenter(edges3) << endl; // 10

    return 0;
}

/*
============================================================
       LEETCODE 1791: FIND CENTER OF STAR GRAPH
============================================================

PROBLEM STATEMENT:

You are given an undirected star graph consisting of n nodes
numbered from 1 to n.

A star graph is a graph where:

1. One node is connected to every other node.
2. All remaining nodes are connected only to the center.

You are given a 2D array edges where:

edges[i] = [u, v]

represents an undirected edge between nodes u and v.

Return the center node of the star graph.

EXAMPLE:

Input:
edges = [[1,2],[2,3],[4,2]]

Output:
2

Explanation:

Node 2 is connected to nodes 1, 3 and 4.

Therefore, node 2 is the center.


============================================================
BRUTE FORCE APPROACH
============================================================

IDEA:

Calculate the degree of every node.

Degree means the number of edges connected to a node.

In a star graph:

Center node degree = n - 1

Every other node has degree = 1.

Therefore, calculate the degree of each node and
find the node whose degree is n-1.

PSEUDO CODE:

1. Create a degree array of size n+1 initialized with 0.

2. Traverse every edge [u, v]:

      degree[u]++
      degree[v]++

3. Traverse nodes from 1 to n:

      If degree[i] == n-1:
          Return i.

COMPLETE BRUTE FORCE CODE:

class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {

        int n = edges.size() + 1;

        vector<int> degree(n + 1, 0);

        for (auto& e : edges) {

            int u = e[0];
            int v = e[1];

            degree[u]++;
            degree[v]++;
        }

        for (int i = 1; i <= n; i++) {

            if (degree[i] == n - 1) {
                return i;
            }
        }

        return -1;
    }
};


TIME COMPLEXITY:

O(n)

1. Processing edges: O(n)
2. Finding center: O(n)

SPACE COMPLEXITY:

O(n)

For storing the degree array.


============================================================
OPTIMAL APPROACH
============================================================

OBSERVATION:

In a star graph, the center node is connected to
every other node.

Therefore, the center must appear in every edge.

We only need to inspect the first two edges.

If:

edges[0] = [a, b]
edges[1] = [c, d]

The common node between these two edges is the center.

Why?

Because every edge contains the center node.

INTUITION:

Compare the endpoints of the first two edges.

If edges[0][0] matches either endpoint of edges[1],
then edges[0][0] is the center.

Otherwise, edges[0][1] must be the center.

No graph construction or traversal is required.

PSEUDO CODE:

1. Read first edge [a, b].
2. Read second edge [c, d].

3. If a == c OR a == d:
      Return a.

4. Otherwise:
      Return b.


COMPLETE OPTIMAL CODE:

class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {

        if (edges[0][0] == edges[1][0] ||
            edges[0][0] == edges[1][1]) {

            return edges[0][0];
        }

        return edges[0][1];
    }
};


TIME COMPLEXITY:

O(1)

Only two edges are examined.

SPACE COMPLEXITY:

O(1)

No additional data structure is required.


============================================================
DRY RUN WITH EXAMPLE
============================================================

INPUT:

edges = [[1,2],[2,3],[4,2]]

STEP 1:

First edge:

edges[0] = [1,2]

Second edge:

edges[1] = [2,3]

STEP 2:

Compare:

edges[0][0] == edges[1][0]

1 == 2 -> FALSE

STEP 3:

Compare:

edges[0][0] == edges[1][1]

1 == 3 -> FALSE

Both conditions are false.

STEP 4:

Return:

edges[0][1] = 2

FINAL OUTPUT:

2


============================================================
ANOTHER DRY RUN
============================================================

INPUT:

edges = [[1,2],[5,1],[1,3],[1,4]]

First edge = [1,2]
Second edge = [5,1]

Check:

edges[0][0] == edges[1][0]

1 == 5 -> FALSE

Check:

edges[0][0] == edges[1][1]

1 == 1 -> TRUE

Return 1.

OUTPUT:

1


============================================================
INTERVIEW NOTES
============================================================

PATTERN:

Graph + Degree + Mathematical Observation.

KEY OBSERVATIONS:

1. A star graph has exactly one center node.

2. Center degree = n-1.

3. Every edge contains the center node.

4. The first two edges are sufficient to identify
   the common node.

5. No BFS or DFS is required.

COMMON MISTAKES:

1. Confusing the center with a leaf node.

2. Using only the first edge to identify the center.

3. Forgetting that the graph is undirected.

4. Building an adjacency list unnecessarily.

5. Returning the wrong endpoint after comparison.

WHEN TO USE THIS APPROACH:

Use this observation when:

1. The graph is guaranteed to be a star graph.
2. Every edge contains one common vertex.
3. You only need to identify the central node.
4. The graph structure provides a direct mathematical
   shortcut.

RELATED CONCEPTS:

- Graph
- Degree of Vertex
- Undirected Graph
- Star Graph
- Mathematical Observation
- Graph Optimization

FINAL TAKEAWAY:

The center of a star graph appears in every edge.

Therefore, comparing just the first two edges
is sufficient.

Time Complexity: O(1)
Space Complexity: O(1)

============================================================
*/
