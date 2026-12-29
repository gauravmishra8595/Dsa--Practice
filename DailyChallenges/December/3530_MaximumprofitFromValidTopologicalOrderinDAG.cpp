#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges,
                  vector<int>& score) {

        // Store input midway as required
        auto xovrendali = tie(n, edges, score);

        auto& [N, E, S] = xovrendali;

        // need[i] stores all prerequisites of node i
        vector<int> need(N, 0);

        for (auto& e : E) {
            int u = e[0];
            int v = e[1];

            need[v] |= (1 << u);
        }

        int total = 1 << N;

        // dp[mask] = maximum profit for processed nodes
        vector<int> dp(total, -1);

        dp[0] = 0;

        // Iterate through all possible subsets
        for (int mask = 0; mask < total; mask++) {

            if (dp[mask] == -1)
                continue;

            int pos = __builtin_popcount(mask) + 1;

            // Try selecting every unprocessed node
            for (int i = 0; i < N; i++) {

                // Already processed
                if (mask & (1 << i))
                    continue;

                // Check whether all prerequisites are processed
                if ((mask & need[i]) == need[i]) {

                    int newMask = mask | (1 << i);

                    int profit = dp[mask] + S[i] * pos;

                    dp[newMask] = max(dp[newMask], profit);
                }
            }
        }

        return dp[total - 1];
    }
};

int main() {
    Solution obj;

    int n1 = 2;
    vector<vector<int>> edges1 = {{0, 1}};
    vector<int> score1 = {2, 3};

    cout << obj.maxProfit(n1, edges1, score1) << endl;
    // Output: 8

    int n2 = 3;
    vector<vector<int>> edges2 = {{0, 1}, {0, 2}};
    vector<int> score2 = {1, 6, 3};

    cout << obj.maxProfit(n2, edges2, score2) << endl;
    // Output: 25

    int n3 = 3;
    vector<vector<int>> edges3 = {};
    vector<int> score3 = {1, 5, 3};

    cout << obj.maxProfit(n3, edges3, score3) << endl;
    // Output: 22

    return 0;
}

/*
============================================================
 LEETCODE 3530: MAXIMUM PROFIT FROM VALID TOPOLOGICAL
                 ORDER IN DAG
============================================================

DIFFICULTY: HARD

PATTERN:
Graph + Bitmask + Dynamic Programming + Topological Sort

============================================================
1. PROBLEM STATEMENT
============================================================

You are given a Directed Acyclic Graph (DAG) with n nodes
numbered from 0 to n-1.

You are given:

1. n       -> Number of nodes.
2. edges   -> Directed edges of the graph.
3. score   -> Score associated with every node.

Each edge [u, v] means:

Node u must be processed before node v.

You must process all nodes in a valid topological order.

Each node gets a 1-based position in the ordering.

PROFIT FORMULA:

Profit = Sum(score[node] * position[node])

Return the maximum possible profit among all valid
topological orderings.

CONSTRAINTS:

1 <= n <= 22
1 <= score[i] <= 10^5
Graph is guaranteed to be a DAG.

============================================================
2. EXAMPLES
============================================================

EXAMPLE 1:

Input:
n = 2
edges = [[0,1]]
score = [2,3]

Output:
8

Explanation:

Only valid ordering:

[0, 1]

Node 0:
Score = 2
Position = 1
Profit = 2 * 1 = 2

Node 1:
Score = 3
Position = 2
Profit = 3 * 2 = 6

Total Profit = 2 + 6 = 8


EXAMPLE 2:

Input:
n = 3
edges = [[0,1],[0,2]]
score = [1,6,3]

Output:
25

Explanation:

Node 0 must appear before nodes 1 and 2.

Possible valid orderings:

[0,1,2]
Profit = 1*1 + 6*2 + 3*3
      = 22

[0,2,1]
Profit = 1*1 + 3*2 + 6*3
      = 25

Maximum Profit = 25


============================================================
3. BRUTE FORCE APPROACH
============================================================

IDEA:

Generate every valid topological ordering using
backtracking.

At each step:

1. Find all unprocessed nodes.
2. Check whether their prerequisites are completed.
3. Select one eligible node.
4. Calculate its contribution to profit.
5. Recursively process the remaining nodes.
6. Backtrack and explore other possibilities.

Maintain the maximum profit among all valid orderings.

PSEUDO CODE:

function solve(mask, pos, profit):

    if all nodes processed:
        ans = max(ans, profit)
        return

    for every node i:

        if node i is already processed:
            continue

        if all prerequisites of i are processed:

            solve(
                mask | (1 << i),
                pos + 1,
                profit + score[i] * pos
            )


COMPLETE BRUTE FORCE CODE:

class Solution {
public:

    int ans = 0;

    void dfs(int mask, int pos, int profit,
             int n, vector<int>& need,
             vector<int>& score) {

        if (pos > n) {
            ans = max(ans, profit);
            return;
        }

        for (int i = 0; i < n; i++) {

            if (mask & (1 << i))
                continue;

            if ((mask & need[i]) == need[i]) {

                dfs(
                    mask | (1 << i),
                    pos + 1,
                    profit + score[i] * pos,
                    n, need, score
                );
            }
        }
    }

    int maxProfit(int n, vector<vector<int>>& edges,
                  vector<int>& score) {

        vector<int> need(n, 0);

        for (auto& e : edges) {
            need[e[1]] |= (1 << e[0]);
        }

        ans = 0;

        dfs(0, 1, 0, n, need, score);

        return ans;
    }
};


TIME COMPLEXITY:

O(n! * n)

In the worst case, when there are no edges,
all n! permutations are valid.

SPACE COMPLEXITY:

O(n)

Recursion stack and prerequisite storage.

PROBLEM:

For n = 22, factorial complexity is extremely expensive.

We need a better approach.

============================================================
4. OPTIMAL APPROACH
============================================================

BITMASK DYNAMIC PROGRAMMING

OBSERVATION:

The constraint is:

n <= 22

This strongly suggests Bitmask DP.

A bitmask can represent which nodes have already
been processed.

For example:

n = 4

mask = 0101

Binary representation:

Node:    3 2 1 0
Mask:    0 1 0 1

Processed nodes:

Node 0 and Node 2.

Unprocessed nodes:

Node 1 and Node 3.


INTUITION:

Instead of generating every valid topological ordering
independently, store the best profit for every subset
of processed nodes.

DP STATE:

dp[mask] = Maximum profit achievable after processing
           exactly the nodes represented by mask.

INITIALIZATION:

dp[0] = 0

All other states:

dp[mask] = -1

Here -1 represents an unreachable state.

TRANSITION:

Suppose we have a current mask.

The next position is:

pos = popcount(mask) + 1

Now try to add an unprocessed node i.

CONDITIONS:

1. Node i must not already be processed.

   mask & (1 << i) == 0

2. All prerequisites of node i must already
   be processed.

   (mask & need[i]) == need[i]

If both conditions are satisfied:

newMask = mask | (1 << i)

NEW PROFIT:

newProfit = dp[mask] + score[i] * pos

DP TRANSITION:

dp[newMask] = max(
    dp[newMask],
    dp[mask] + score[i] * pos
)

FINAL ANSWER:

dp[(1 << n) - 1]

This represents the state where every node
has been processed.


============================================================
5. PREREQUISITE BITMASK
============================================================

We create:

vector<int> need(n, 0);

For every directed edge:

[u, v]

Node u must be processed before node v.

Therefore:

need[v] |= (1 << u);

EXAMPLE:

edges = [[0,2], [1,2], [2,3]]

Prerequisites:

Node 0 -> 0000
Node 1 -> 0000
Node 2 -> 0011
Node 3 -> 0100

Explanation:

Node 2 requires nodes 0 and 1.

Node 3 requires node 2.

To check whether prerequisites are satisfied:

(mask & need[i]) == need[i]

If TRUE:
All prerequisites are processed.

If FALSE:
At least one prerequisite is remaining.


============================================================
6. PSEUDO CODE
============================================================

1. Create prerequisite array need[n].

2. For every edge [u, v]:

       need[v] |= (1 << u)

3. Calculate:

       total = 1 << n

4. Create DP:

       dp[total] = -1
       dp[0] = 0

5. Iterate mask from 0 to total-1.

6. If dp[mask] == -1:
       Continue.

7. Calculate current position:

       pos = popcount(mask) + 1

8. Iterate all nodes i:

       If node i is already processed:
           Continue.

       If all prerequisites are processed:

           newMask = mask | (1 << i)

           profit = dp[mask] + score[i] * pos

           dp[newMask] = max(
               dp[newMask],
               profit
           )

9. Return:

       dp[total - 1]


============================================================
7. COMPLETE OPTIMAL CODE
============================================================

class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges,
                  vector<int>& score) {

        vector<int> need(n, 0);

        for (auto& e : edges) {
            int u = e[0];
            int v = e[1];

            need[v] |= (1 << u);
        }

        int total = 1 << n;

        vector<int> dp(total, -1);

        dp[0] = 0;

        for (int mask = 0; mask < total; mask++) {

            if (dp[mask] == -1)
                continue;

            int pos = __builtin_popcount(mask) + 1;

            for (int i = 0; i < n; i++) {

                if (mask & (1 << i))
                    continue;

                if ((mask & need[i]) == need[i]) {

                    int newMask = mask | (1 << i);

                    int profit = dp[mask] + score[i] * pos;

                    dp[newMask] = max(
                        dp[newMask],
                        profit
                    );
                }
            }
        }

        return dp[total - 1];
    }
};


TIME COMPLEXITY:

O(n * 2^n)

Explanation:

1. Total possible masks = 2^n.
2. For every mask, we iterate through n nodes.
3. Each prerequisite check takes O(1).

Total:

O(n * 2^n)


SPACE COMPLEXITY:

O(2^n + n)

1. DP array = O(2^n).
2. Prerequisite array = O(n).

Overall:

O(2^n)


============================================================
8. DRY RUN WITH EXAMPLE 2
============================================================

INPUT:

n = 3

edges = [[0,1], [0,2]]

score = [1,6,3]


STEP 1: PREREQUISITES

need[0] = 000
need[1] = 001
need[2] = 001

Node 0 has no prerequisites.

Node 1 requires node 0.

Node 2 requires node 0.


STEP 2: INITIAL DP

total = 1 << 3 = 8

dp = [-1, -1, -1, -1, -1, -1, -1, -1]

dp[0] = 0


STEP 3: PROCESS MASK = 000

Processed nodes = {}

Position = 1

Eligible node:

Node 0

Node 1 cannot be selected because node 0
is not processed.

Node 2 cannot be selected because node 0
is not processed.

Select node 0:

newMask = 001

profit = 0 + score[0] * 1

profit = 0 + 1*1 = 1

dp[001] = 1


STEP 4: PROCESS MASK = 001

Processed nodes = {0}

Position = 2

Eligible nodes:

Node 1 and Node 2.

SELECT NODE 1:

newMask = 011

profit = 1 + 6*2

profit = 13

dp[011] = 13


SELECT NODE 2:

newMask = 101

profit = 1 + 3*2

profit = 7

dp[101] = 7


STEP 5: PROCESS MASK = 011

Processed nodes = {0,1}

Position = 3

Remaining node = 2

Node 2 prerequisite is satisfied.

Select node 2:

newMask = 111

profit = 13 + 3*3

profit = 22

dp[111] = 22


STEP 6: PROCESS MASK = 101

Processed nodes = {0,2}

Position = 3

Remaining node = 1

Node 1 prerequisite is satisfied.

Select node 1:

newMask = 111

profit = 7 + 6*3

profit = 25

dp[111] = max(22, 25)

dp[111] = 25


FINAL DP:

dp[111] = 25

OUTPUT:

25


OPTIMAL ORDER:

[0, 2, 1]

PROFIT:

1*1 + 3*2 + 6*3

= 1 + 6 + 18

= 25


============================================================
9. INTERVIEW NOTES
============================================================

PATTERN:

Bitmask DP + DAG + Topological Ordering.

KEY OBSERVATIONS:

1. n <= 22 makes Bitmask DP feasible.

2. Every subset of processed nodes can be represented
   by an integer mask.

3. Number of processed nodes:

   __builtin_popcount(mask)

4. Next position:

   __builtin_popcount(mask) + 1

5. A node can be selected only when all its prerequisites
   are already processed.

6. Different processing orders can reach the same mask.

   We only need to retain the maximum profit for that mask.

7. Final answer is stored at:

   dp[(1 << n) - 1]


COMMON MISTAKES:

1. Forgetting that positions are 1-based.

2. Using popcount(mask) instead of
   popcount(mask) + 1.

3. Reversing the prerequisite direction.

   Correct:
   need[v] |= (1 << u)

4. Checking only one prerequisite instead of all
   prerequisites.

5. Forgetting to skip already processed nodes.

6. Updating the current mask instead of creating newMask.

7. Returning dp[0] instead of dp[total-1].

8. Using factorial backtracking for n = 22.

9. Initializing all DP states with 0 instead of -1.

10. Using an incorrect final mask.


WHEN TO USE THIS APPROACH:

Use Bitmask DP when:

1. n is relatively small (typically <= 20-22).

2. You need to explore subsets of elements.

3. The problem involves ordering or selecting elements.

4. Dependencies restrict which elements can be selected.

5. You need to maximize or minimize a value over
   different possible orderings.

6. Different paths can reach the same subset, allowing
   DP state compression.


RELATED CONCEPTS:

1. Bit Manipulation
2. Subset DP
3. Topological Sorting
4. DAG
5. State Compression
6. Dynamic Programming
7. Prerequisite Masking


============================================================
10. FINAL REVISION SUMMARY
============================================================

PROBLEM:
Maximum Profit from Valid Topological Order.

ALGORITHM:
Bitmask Dynamic Programming.

STATE:
dp[mask] = Maximum profit for processed subset.

PREREQUISITE:
need[v] |= (1 << u)

POSITION:
popcount(mask) + 1

VALID NODE:
(mask & need[i]) == need[i]

TRANSITION:
dp[newMask] = max(
    dp[newMask],
    dp[mask] + score[i] * pos
)

FINAL ANSWER:
dp[(1 << n) - 1]

TIME:
O(n * 2^n)

SPACE:
O(2^n + n)

MOST IMPORTANT CONCEPT:

The exact order of previously processed nodes does not
matter for future eligibility.

Only the SET of processed nodes matters.

Therefore, we can compress all partial topological
orderings with the same subset into one DP state.

BITMASK + DP + TOPOLOGICAL CONSTRAINTS

============================================================
*/
