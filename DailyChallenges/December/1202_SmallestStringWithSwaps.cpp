#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    string smallestStringWithSwaps(string s, vector<vector<int>> &pairs)
    {
        int n = s.size();

        vector<int> parent(n), sz(n);
        iota(parent.begin(), parent.end(), 0);
        fill(sz.begin(), sz.end(), 1);

        // Find with Path Compression
        function<int(int)> find = [&](int x)
        {
            if (parent[x] == x)
                return x;

            return parent[x] = find(parent[x]);
        };

        // Union by Size
        auto unite = [&](int a, int b)
        {
            a = find(a);
            b = find(b);

            if (a == b)
                return;

            if (sz[a] < sz[b])
                swap(a, b);

            parent[b] = a;
            sz[a] += sz[b];
        };

        // Connect indices that can be swapped
        for (auto &p : pairs)
        {
            unite(p[0], p[1]);
        }

        // Group characters belonging to the same component
        unordered_map<int, vector<int>> groups;

        for (int i = 0; i < n; i++)
        {
            groups[find(i)].push_back(i);
        }

        // Sort characters in each connected component
        for (auto &it : groups)
        {
            vector<int> &indices = it.second;
            string chars = "";

            for (int idx : indices)
            {
                chars += s[idx];
            }

            sort(chars.begin(), chars.end());

            sort(indices.begin(), indices.end());

            for (int i = 0; i < indices.size(); i++)
            {
                s[indices[i]] = chars[i];
            }
        }

        return s;
    }
};

int main()
{
    Solution sol;

    string s = "dcab";

    vector<vector<int>> pairs = {
        {0, 3},
        {1, 2}};

    cout << sol.smallestStringWithSwaps(s, pairs) << endl;

    return 0;
}

/*
============================================================
                 LEETCODE 1202
             SMALLEST STRING WITH SWAPS
============================================================

PROBLEM STATEMENT:
------------------
Given a string s and an array of pairs where each pair
[i, j] represents two indices that can be swapped.

We can perform any number of swaps using the given pairs.

Return the lexicographically smallest string that can
be obtained after performing the allowed swaps.

IMPORTANT:
Swaps can be performed multiple times, and connected
indices can indirectly exchange their characters.

------------------------------------------------------------
EXAMPLE:
------------------------------------------------------------

Input:
s = "dcab"
pairs = [[0,3],[1,2]]

Output:
"bacd"

Explanation:

Allowed swaps:
Index 0 <-> Index 3
Index 1 <-> Index 2

Connected components:
Component 1 = {0, 3}
Component 2 = {1, 2}

Characters:
Component 1 = {'d', 'b'}
Component 2 = {'c', 'a'}

After sorting:
Component 1 = {'b', 'd'}
Component 2 = {'a', 'c'}

Place sorted characters at sorted indices:

Index 0 -> b
Index 1 -> a
Index 2 -> c
Index 3 -> d

Final Answer = "bacd"


============================================================
                 BRUTE FORCE APPROACH
============================================================

IDEA:
-----
Try performing all possible valid swaps and generate
different strings.

Keep track of the lexicographically smallest string.

This approach explores possible swap combinations
and becomes extremely expensive for large inputs.

PSEUDO CODE:
------------

1. Initialize answer = s.
2. Generate all possible strings using allowed swaps.
3. For every generated string:
      If current string < answer:
          Update answer.
4. Return answer.

COMPLETE BRUTE FORCE CODE:
--------------------------

The following is a conceptual brute force implementation.
It explores reachable strings using BFS.

    string bruteForce(string s, vector<vector<int>>& pairs) {

        int n = s.size();

        vector<vector<int>> adj(n);

        for (auto &p : pairs) {
            adj[p[0]].push_back(p[1]);
            adj[p[1]].push_back(p[0]);
        }

        queue<string> q;
        unordered_set<string> visited;

        q.push(s);
        visited.insert(s);

        string ans = s;

        while (!q.empty()) {

            string curr = q.front();
            q.pop();

            ans = min(ans, curr);

            for (auto &p : pairs) {

                string next = curr;

                swap(next[p[0]], next[p[1]]);

                if (!visited.count(next)) {
                    visited.insert(next);
                    q.push(next);
                }
            }
        }

        return ans;
    }

TIME COMPLEXITY:
----------------
Let K = number of distinct reachable strings.

O(K * (P + N))

Where:
K can be extremely large, up to N! in the worst case.

SPACE COMPLEXITY:
-----------------
O(K * N)

Stores all visited strings.


============================================================
                 OPTIMAL APPROACH
              DISJOINT SET UNION (DSU)
============================================================

OBSERVATION:
------------
If index i can be swapped with index j, they belong
to the same connected component.

If:
0 <-> 1
1 <-> 2
2 <-> 3

Then all four indices can exchange characters through
a sequence of valid swaps.

Therefore, every connected component can be treated
independently.

KEY OBSERVATION:

For every connected component:

1. Collect all indices.
2. Collect characters at those indices.
3. Sort the indices.
4. Sort the characters.
5. Assign sorted characters to sorted indices.

This produces the lexicographically smallest string.

INTUITION:
----------
We need the smallest possible character at the earliest
available index.

Since all indices inside one connected component can
exchange characters, we can freely rearrange their
characters.

Therefore, placing the smallest character at the smallest
index gives the optimal result.

DSU efficiently identifies these connected components.

------------------------------------------------------------
PSEUDO CODE:
------------------------------------------------------------

1. Initialize DSU for all N indices.

2. For every pair [a, b]:
      Union(a, b).

3. Create groups based on DSU components.

4. For every index i:
      root = find(i)
      groups[root].push_back(i)

5. For every component:
      Collect characters from its indices.
      Sort characters.
      Sort indices.

6. Place sorted characters at sorted indices.

7. Return modified string.

------------------------------------------------------------
COMPLETE OPTIMAL CODE:
------------------------------------------------------------

    class Solution {
    public:
        string smallestStringWithSwaps(
            string s,
            vector<vector<int>>& pairs
        ) {

            int n = s.size();

            vector<int> parent(n), sz(n);

            iota(parent.begin(), parent.end(), 0);
            fill(sz.begin(), sz.end(), 1);

            function<int(int)> find = [&](int x) {

                if (parent[x] == x)
                    return x;

                return parent[x] = find(parent[x]);
            };

            auto unite = [&](int a, int b) {

                a = find(a);
                b = find(b);

                if (a == b)
                    return;

                if (sz[a] < sz[b])
                    swap(a, b);

                parent[b] = a;
                sz[a] += sz[b];
            };

            for (auto &p : pairs) {
                unite(p[0], p[1]);
            }

            unordered_map<int, vector<int>> groups;

            for (int i = 0; i < n; i++) {
                groups[find(i)].push_back(i);
            }

            for (auto &it : groups) {

                vector<int>& indices = it.second;

                string chars = "";

                for (int idx : indices) {
                    chars += s[idx];
                }

                sort(chars.begin(), chars.end());
                sort(indices.begin(), indices.end());

                for (int i = 0; i < indices.size(); i++) {
                    s[indices[i]] = chars[i];
                }
            }

            return s;
        }
    };

TIME COMPLEXITY:
----------------

Let:
N = Length of string
P = Number of swap pairs

1. DSU Initialization:
   O(N)

2. Union Operations:
   O(P * α(N))

3. Finding Components:
   O(N * α(N))

4. Sorting Components:
   O(N log N) overall upper bound

Total:

O(N log N + P * α(N))

Where α(N) is the inverse Ackermann function,
which is practically constant.

SPACE COMPLEXITY:
-----------------

O(N)

For:
- DSU parent array
- DSU size array
- Component grouping
- Character storage

============================================================
                    DRY RUN
============================================================

Input:

s = "dcab"

pairs = [[0,3],[1,2]]

STEP 1: INITIALIZE DSU

Index:   0  1  2  3
Parent:  0  1  2  3

STEP 2: PROCESS PAIRS

Pair [0,3]:

Union(0,3)

Component:
{0,3}

Pair [1,2]:

Union(1,2)

Component:
{1,2}

STEP 3: FIND COMPONENTS

Component 1:
Indices = [0,3]
Characters = ['d','b']

Component 2:
Indices = [1,2]
Characters = ['c','a']

STEP 4: SORT EACH COMPONENT

Component 1:

Indices = [0,3]
Chars   = ['b','d']

Component 2:

Indices = [1,2]
Chars   = ['a','c']

STEP 5: PLACE CHARACTERS

Index 0 = b
Index 1 = a
Index 2 = c
Index 3 = d

Final String:

"bacd"

OUTPUT:
bacd

============================================================
                  INTERVIEW NOTES
============================================================

1. PATTERN:
------------

Disjoint Set Union (DSU)
Union Find
Connected Components
Greedy + Sorting

2. KEY OBSERVATION:
-------------------

Indices connected directly or indirectly through
swappable pairs belong to the same component.

Characters can be rearranged freely inside a component.

Sort characters and assign them to sorted indices.

3. COMMON MISTAKES:
-------------------

1. Considering only directly connected pairs.

   WRONG:
   Only swapping the given pairs once.

   CORRECT:
   Consider transitive connectivity using DSU.

2. Sorting the entire string.

   WRONG:
   Characters from different components cannot
   necessarily be exchanged.

   CORRECT:
   Sort characters separately inside each component.

3. Forgetting to sort indices.

   Characters must be assigned in increasing
   index order.

4. Not using path compression.

   DSU without optimization can become inefficient.

5. Not using union by size or rank.

   These optimizations keep DSU operations efficient.

4. WHEN TO USE THIS APPROACH:
-----------------------------

Use DSU when:

- Elements are connected through given pairs.
- Connectivity is transitive.
- Groups or connected components are required.
- Operations are allowed between connected elements.
- Elements inside a component can be rearranged.

SIMILAR LEETCODE PROBLEMS:
--------------------------

1. LC 547  - Number of Provinces
2. LC 684  - Redundant Connection
3. LC 721  - Accounts Merge
4. LC 947  - Most Stones Removed with Same Row or Column
5. LC 990  - Satisfiability of Equality Equations
6. LC 1202 - Smallest String With Swaps

============================================================
                   FINAL TAKEAWAY
============================================================

DSU identifies which indices belong together.

Sorting gives the smallest possible arrangement
inside each connected component.

DSU + Sorting = Optimal Solution

Time:  O(N log N + P * α(N))
Space: O(N)

============================================================
*/