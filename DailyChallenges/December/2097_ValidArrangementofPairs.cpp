#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> inDegree, outDegree;
        // Build directed graph
        for (auto& p : pairs) {
            int u = p[0];
            int v = p[1];

            adj[u].push_back(v);
            outDegree[u]++;
            inDegree[v]++;
        }

        // Find starting node
        int start = pairs[0][0];

        for (auto& [node, degree] : outDegree) {
            if (degree - inDegree[node] == 1) {
                start = node;
                break;
            }
        }

        // Hierholzer's Algorithm
        stack<int> st;
        vector<int> path;

        st.push(start);

        while (!st.empty()) {
            int node = st.top();

            if (!adj[node].empty()) {
                int next = adj[node].back();
                adj[node].pop_back();
                st.push(next);
            }
            else {
                path.push_back(node);
                st.pop();
            }
        }

        // Reverse Eulerian path
        reverse(path.begin(), path.end());

        // Convert vertex path into edges
        vector<vector<int>> result;

        for (int i = 0; i + 1 < path.size(); i++) {
            result.push_back({path[i], path[i + 1]});
        }

        return result;
    }
};

int main() {
    Solution sol;

    vector<vector<int>> pairs = {
        {5, 1},
        {4, 5},
        {11, 9},
        {9, 4}
    };

    vector<vector<int>> ans = sol.validArrangement(pairs);

    cout << "Valid Arrangement:\n";

    for (auto& p : ans) {
        cout << "[" << p[0] << ", " << p[1] << "]\n";
    }

    return 0;
}

/*
============================================================
                    LEETCODE 2097
              VALID ARRANGEMENT OF PAIRS
============================================================

1. PROBLEM STATEMENT

You are given a 2D integer array pairs where each pair
[u, v] represents a directed edge from u to v.

Arrange all pairs such that:

pairs[i][1] == pairs[i + 1][0]

Every pair must be used exactly once.

Return any valid arrangement.

------------------------------------------------------------
2. EXAMPLE

Input:
pairs = [[5,1],[4,5],[11,9],[9,4]]

Output:
[[11,9],[9,4],[4,5],[5,1]]

Explanation:

11 -> 9 -> 4 -> 5 -> 1

Every directed edge is used exactly once.

------------------------------------------------------------
3. BRUTE FORCE APPROACH

IDEA:

Generate all possible permutations of the given pairs.

Check whether consecutive pairs satisfy:

pairs[i][1] == pairs[i+1][0]

Return the first valid permutation.

PSEUDO CODE:

function bruteForce(pairs):

    generate all permutations of pairs

    for each permutation:
        valid = true

        for i = 0 to n-2:
            if pairs[i][1] != pairs[i+1][0]:
                valid = false
                break

        if valid:
            return permutation

    return empty array

COMPLETE BRUTE FORCE CODE:

    vector<vector<int>> bruteForce(
        vector<vector<int>>& pairs
    ) {
        sort(pairs.begin(), pairs.end());

        do {
            bool valid = true;

            for (int i = 0; i + 1 < pairs.size(); i++) {
                if (pairs[i][1] != pairs[i + 1][0]) {
                    valid = false;
                    break;
                }
            }

            if (valid) {
                return pairs;
            }

        } while (next_permutation(
            pairs.begin(), pairs.end()
        ));

        return {};
    }

TIME COMPLEXITY:

O(N! * N)

SPACE COMPLEXITY:

O(N) auxiliary space, excluding permutation storage.

------------------------------------------------------------
4. OPTIMAL APPROACH

PATTERN:

Directed Graph + Eulerian Path
Hierholzer's Algorithm

OBSERVATION:

Each pair [u, v] represents a directed edge:

u -> v

We need to arrange all edges such that the destination
of one edge becomes the source of the next edge.

This is exactly an Eulerian Path problem.

An Eulerian Path visits every edge exactly once.

INTUITION:

1. Construct a directed graph using an adjacency list.

2. Calculate in-degree and out-degree of every vertex.

3. Find the starting vertex.

For a directed Eulerian Path:

outDegree - inDegree = 1
    Starting vertex

inDegree - outDegree = 1
    Ending vertex

inDegree = outDegree
    Intermediate vertex

4. Apply Hierholzer's Algorithm.

5. Traverse unused outgoing edges using a stack.

6. When no outgoing edge remains, add the current
   vertex to the path and backtrack.

7. Reverse the path.

8. Convert consecutive vertices into directed edges.

PSEUDO CODE:

function validArrangement(pairs):

    create adjacency list
    create indegree and outdegree maps

    for each edge (u, v):
        adj[u].push(v)
        outdegree[u]++
        indegree[v]++

    start = pairs[0][0]

    for each vertex:
        if outdegree[vertex] - indegree[vertex] == 1:
            start = vertex
            break

    stack.push(start)

    while stack is not empty:

        node = stack.top()

        if adj[node] is not empty:
            next = adj[node].back()
            remove edge from adjacency list
            stack.push(next)

        else:
            path.push_back(node)
            stack.pop()

    reverse(path)

    for i = 0 to path.size()-2:
        answer.push([path[i], path[i+1]])

    return answer

COMPLETE OPTIMAL CODE:

    class Solution {
    public:
        vector<vector<int>> validArrangement(
            vector<vector<int>>& pairs
        ) {
            unordered_map<int, vector<int>> adj;
            unordered_map<int, int> inDegree, outDegree;

            for (auto& p : pairs) {
                int u = p[0];
                int v = p[1];

                adj[u].push_back(v);
                outDegree[u]++;
                inDegree[v]++;
            }

            int start = pairs[0][0];

            for (auto& [node, degree] : outDegree) {
                if (degree - inDegree[node] == 1) {
                    start = node;
                    break;
                }
            }

            stack<int> st;
            vector<int> path;

            st.push(start);

            while (!st.empty()) {
                int node = st.top();

                if (!adj[node].empty()) {
                    int next = adj[node].back();
                    adj[node].pop_back();
                    st.push(next);
                }
                else {
                    path.push_back(node);
                    st.pop();
                }
            }

            reverse(path.begin(), path.end());

            vector<vector<int>> result;

            for (int i = 0; i + 1 < path.size(); i++) {
                result.push_back({
                    path[i], path[i + 1]
                });
            }

            return result;
        }
    };

TIME COMPLEXITY:

O(N)

Building graph: O(N)
Calculating degrees: O(N)
Hierholzer's Algorithm: O(N)
Reversing path: O(N)
Constructing answer: O(N)

Total: O(N)

SPACE COMPLEXITY:

O(N)

Adjacency list: O(N)
Degree maps: O(N)
Stack: O(N)
Path: O(N)
Result: O(N)

------------------------------------------------------------
5. DRY RUN WITH EXAMPLE

INPUT:

pairs = [
    [5,1],
    [4,5],
    [11,9],
    [9,4]
]

STEP 1: BUILD GRAPH

5  -> 1
4  -> 5
11 -> 9
9  -> 4

STEP 2: CALCULATE DEGREES

Vertex    InDegree    OutDegree

5            1           1
1            1           0
4            1           1
11           0           1
9            1           1

STEP 3: FIND STARTING NODE

For vertex 11:

outDegree - inDegree = 1 - 0 = 1

Therefore:

start = 11

STEP 4: APPLY HIERHOLZER'S ALGORITHM

Traverse:

11 -> 9
 9 -> 4
 4 -> 5
 5 -> 1

No outgoing edges remain.

Backtracking generates:

path = [1, 5, 4, 9, 11]

STEP 5: REVERSE PATH

path = [11, 9, 4, 5, 1]

STEP 6: CONVERT INTO EDGES

[11, 9]
[9, 4]
[4, 5]
[5, 1]

FINAL OUTPUT:

[[11,9],[9,4],[4,5],[5,1]]

------------------------------------------------------------
6. INTERVIEW NOTES

PATTERN:

Graph + Eulerian Path + Hierholzer's Algorithm

KEY OBSERVATION:

Whenever a problem asks to use every edge exactly once,
think about Eulerian Path or Eulerian Circuit.

For a directed Eulerian Path:

Starting vertex:
    outDegree - inDegree = 1

Ending vertex:
    inDegree - outDegree = 1

Intermediate vertices:
    inDegree = outDegree

COMMON MISTAKES:

1. Forgetting to reverse the path after DFS.

2. Using visited vertices instead of consuming edges.

3. Choosing an incorrect starting vertex.

4. Confusing Eulerian Path with Hamiltonian Path.

5. Returning vertices instead of converting consecutive
   vertices into edges.

6. Using recursive DFS unnecessarily when an iterative
   stack avoids recursion-depth issues.

7. Using the wrong return type.

IMPORTANT LEETCODE SIGNATURE:

vector<vector<int>> validArrangement(
    vector<vector<int>>& pairs
)

WHEN TO USE THIS APPROACH:

Use Hierholzer's Algorithm when:

1. Every edge must be visited exactly once.

2. The problem asks to construct an Eulerian Path.

3. The problem asks to construct an Eulerian Circuit.

4. You need to arrange directed or undirected edges
   into one continuous traversal.

EULERIAN vs HAMILTONIAN:

Eulerian Path:
    Visits every edge exactly once.

Hamiltonian Path:
    Visits every vertex exactly once.

============================================================
                    END OF NOTES
============================================================
*/
