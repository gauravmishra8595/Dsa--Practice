#include <bits/stdc++.h>
using namespace std;
class Solution
{
public:
    vector<int> parent, rankDSU;
    int find(int x)
    {
        if (parent[x] == x)
            return x;
        return parent[x] = find(parent[x]);
    }

    void unite(int x, int y)
    {
        int rootX = find(x);
        int rootY = find(y);
        if (rootX == rootY)
            return;
        if (rankDSU[rootX] > rankDSU[rootY])
        {
            parent[rootY] = rootX;
        }
        else if (rankDSU[rootX] < rankDSU[rootY])
        {
            parent[rootX] = rootY;
        }
        else
        {
            parent[rootX] = rootY;
            rankDSU[rootY]++;
        }
    }

    vector<bool> friendRequests(
        int n,
        vector<vector<int>> &restrictions,
        vector<vector<int>> &requests)
    {
        parent.resize(n);
        rankDSU.assign(n, 0);

        for (int i = 0; i < n; i++)
            parent[i] = i;

        vector<bool> result;

        for (auto &req : requests)
        {
            int u = req[0];
            int v = req[1];

            int rootU = find(u);
            int rootV = find(v);

            bool canBeFriends = true;

            if (rootU != rootV)
            {
                for (auto &restriction : restrictions)
                {
                    int rootX = find(restriction[0]);
                    int rootY = find(restriction[1]);

                    if ((rootX == rootU && rootY == rootV) ||
                        (rootX == rootV && rootY == rootU))
                    {
                        canBeFriends = false;
                        break;
                    }
                }
            }

            if (canBeFriends)
                unite(u, v);

            result.push_back(canBeFriends);
        }

        return result;
    }
};

int main()
{
    Solution sol;

    int n = 3;

    vector<vector<int>> restrictions = {
        {0, 1}};

    vector<vector<int>> requests = {
        {0, 2},
        {2, 1}};

    vector<bool> ans = sol.friendRequests(n, restrictions, requests);

    for (bool x : ans)
        cout << (x ? "true" : "false") << " ";

    cout << endl;

    return 0;
}

/*

============================================================
                    PROBLEM STATEMENT
============================================================

LeetCode 2076: Process Restricted Friend Requests

There are n people numbered from 0 to n-1.

We are given:
1. restrictions: Pairs of people who cannot become friends.
2. requests: Pairs of people requesting friendship.

A friendship request is accepted if merging the two
people's friendship groups does not violate any restriction.

If accepted:
    Merge their friendship groups.

If rejected:
    Do not change anything.

Return a boolean array representing whether each request
was accepted or rejected.

------------------------------------------------------------
EXAMPLE
------------------------------------------------------------

Input:

n = 3

restrictions = {{0, 1}}

requests = {{0, 2}, {2, 1}}

Output:

{true, false}

Explanation:

Request 1: {0, 2}

People 0 and 2 can become friends.
No restriction is violated.

Request 2: {2, 1}

Person 2 belongs to the group containing person 0.

Merging person 1 with this group would violate
the restriction {0, 1}.

Therefore, the request is rejected.

============================================================
                BRUTE FORCE APPROACH
============================================================

IDEA:

Maintain an adjacency list representing accepted
friendships.

For every request:
1. Temporarily add the friendship.
2. Check all restrictions using DFS/BFS.
3. If any restricted pair becomes connected,
   reject the request and remove the friendship.
4. Otherwise, accept the request.

PSEUDO CODE:

Initialize adjacency list.

For every request (u, v):

    Add edge u -> v
    Add edge v -> u

    valid = true

    For every restriction (x, y):

        If x and y are connected using DFS:
            valid = false
            break

    If valid == false:
        Remove edge u -> v
        Remove edge v -> u

    Add valid to answer.

Return answer.

COMPLETE BRUTE FORCE CODE:

    class BruteForceSolution {
    public:

        bool connected(
            int src,
            int dest,
            vector<vector<int>>& adj,
            vector<bool>& visited
        ) {
            if (src == dest)
                return true;

            visited[src] = true;

            for (int next : adj[src]) {
                if (!visited[next]) {
                    if (connected(next, dest, adj, visited))
                        return true;
                }
            }

            return false;
        }

        vector<bool> friendRequests(
            int n,
            vector<vector<int>>& restrictions,
            vector<vector<int>>& requests
        ) {
            vector<vector<int>> adj(n);
            vector<bool> ans;

            for (auto& req : requests) {
                int u = req[0];
                int v = req[1];

                adj[u].push_back(v);
                adj[v].push_back(u);

                bool valid = true;

                for (auto& r : restrictions) {
                    vector<bool> visited(n, false);

                    if (connected(r[0], r[1], adj, visited)) {
                        valid = false;
                        break;
                    }
                }

                if (!valid) {
                    adj[u].pop_back();
                    adj[v].pop_back();
                }

                ans.push_back(valid);
            }

            return ans;
        }
    };

TIME COMPLEXITY:

Let:
n = Number of people
m = Number of restrictions
q = Number of requests

Each request:
- Add/remove edge: O(1)
- Check one restriction using DFS: O(n + q)
- Check all restrictions: O(m * (n + q))

Total:

O(q * m * (n + q))

SPACE COMPLEXITY:

O(n + q)

For adjacency list, recursion stack and visited array.

============================================================
                  OPTIMAL APPROACH
============================================================

PATTERN:

Disjoint Set Union (DSU)
Union Find + Path Compression + Union by Rank

OBSERVATION:

Friendship groups can be represented as connected
components.

If two people belong to the same component,
they are already indirectly connected.

A restriction between two people means their
components must never be merged.

Before accepting a request (u, v):

1. Find rootU = find(u).
2. Find rootV = find(v).

If rootU == rootV:
    They are already in the same component.
    Accept the request.

Otherwise:

Check every restriction (x, y).

Find:
    rootX = find(x)
    rootY = find(y)

If:

    (rootX == rootU && rootY == rootV)

OR

    (rootX == rootV && rootY == rootU)

Then merging the requested components would
violate a restriction.

Reject the request.

Otherwise:
    Accept and merge both components.

INTUITION:

DSU efficiently maintains connected components.

Instead of traversing the entire friendship graph,
we only need to compare component representatives.

Path Compression:
Makes find() operations almost constant time.

Union by Rank:
Keeps the DSU tree approximately balanced.

PSEUDO CODE:

Initialize parent[i] = i.
Initialize rank[i] = 0.

FUNCTION find(x):

    If parent[x] == x:
        Return x

    parent[x] = find(parent[x])

    Return parent[x]


FUNCTION unite(x, y):

    rootX = find(x)
    rootY = find(y)

    If rootX == rootY:
        Return

    If rank[rootX] > rank[rootY]:
        parent[rootY] = rootX

    Else if rank[rootX] < rank[rootY]:
        parent[rootX] = rootY

    Else:
        parent[rootX] = rootY
        rank[rootY]++


FUNCTION friendRequests():

    For every request (u, v):

        rootU = find(u)
        rootV = find(v)

        valid = true

        If rootU != rootV:

            For every restriction (x, y):

                rootX = find(x)
                rootY = find(y)

                If (rootX == rootU AND rootY == rootV)
                OR
                (rootX == rootV AND rootY == rootU):

                    valid = false
                    Break

        If valid:
            unite(u, v)

        Add valid to answer.

    Return answer.


COMPLETE OPTIMAL CODE:

    class Solution {
    public:

        vector<int> parent, rankDSU;

        int find(int x) {
            if (parent[x] == x)
                return x;

            return parent[x] = find(parent[x]);
        }

        void unite(int x, int y) {
            int rootX = find(x);
            int rootY = find(y);

            if (rootX == rootY)
                return;

            if (rankDSU[rootX] > rankDSU[rootY]) {
                parent[rootY] = rootX;
            }
            else if (rankDSU[rootX] < rankDSU[rootY]) {
                parent[rootX] = rootY;
            }
            else {
                parent[rootX] = rootY;
                rankDSU[rootY]++;
            }
        }

        vector<bool> friendRequests(
            int n,
            vector<vector<int>>& restrictions,
            vector<vector<int>>& requests
        ) {
            parent.resize(n);
            rankDSU.assign(n, 0);

            for (int i = 0; i < n; i++)
                parent[i] = i;

            vector<bool> result;

            for (auto& req : requests) {
                int u = req[0];
                int v = req[1];

                int rootU = find(u);
                int rootV = find(v);

                bool canBeFriends = true;

                if (rootU != rootV) {
                    for (auto& restriction : restrictions) {
                        int rootX = find(restriction[0]);
                        int rootY = find(restriction[1]);

                        if ((rootX == rootU && rootY == rootV) ||
                            (rootX == rootV && rootY == rootU)) {
                            canBeFriends = false;
                            break;
                        }
                    }
                }

                if (canBeFriends)
                    unite(u, v);

                result.push_back(canBeFriends);
            }

            return result;
        }
    };


TIME COMPLEXITY:

Let:
n = Number of people
m = Number of restrictions
q = Number of requests

For each request:
- Find roots: O(alpha(n))
- Check all restrictions: O(m * alpha(n))
- Union: O(alpha(n))

Total:

O(q * m * alpha(n))

Where alpha(n) is the inverse Ackermann function.

It grows extremely slowly and is practically constant.

SPACE COMPLEXITY:

O(n)

DSU parent and rank arrays.

============================================================
                       DRY RUN
============================================================

Input:

n = 3

restrictions = {{0, 1}}

requests = {{0, 2}, {2, 1}}

INITIAL DSU:

parent = [0, 1, 2]
rank   = [0, 0, 0]

--------------------------------
REQUEST 1: (0, 2)
--------------------------------

rootU = find(0) = 0
rootV = find(2) = 2

Since roots are different, check restrictions.

Restriction: (0, 1)

rootX = 0
rootY = 1

Check:

(rootX == rootU && rootY == rootV)
(0 == 0 && 1 == 2) = false

(rootX == rootV && rootY == rootU)
(0 == 2 && 1 == 0) = false

No restriction violated.

Accept request.

Perform union(0, 2).

Since ranks are equal:

parent[0] = 2
rank[2] = 1

DSU:

parent = [2, 1, 2]
rank   = [0, 0, 1]

Result:

[true]

--------------------------------
REQUEST 2: (2, 1)
--------------------------------

rootU = find(2) = 2
rootV = find(1) = 1

Check restriction: (0, 1)

rootX = find(0) = 2
rootY = find(1) = 1

Check:

(rootX == rootU && rootY == rootV)
(2 == 2 && 1 == 1) = true

Restriction violated!

Reject request.

Do not perform union.

DSU remains:

parent = [2, 1, 2]
rank   = [0, 0, 1]

Final Result:

[true, false]

============================================================
                     INTERVIEW NOTES
============================================================

1. PATTERN:

Disjoint Set Union (DSU)
Connected Components
Union Find
Path Compression
Union by Rank

2. KEY OBSERVATION:

A restriction is violated only when the two
restricted people become part of the same
connected component.

Therefore, checking component representatives
is sufficient.

3. COMMON MISTAKES:

- Checking only the requested individuals instead
  of their component representatives.

- Forgetting to check both orientations of a
  restriction.

- Merging components before validating restrictions.

- Forgetting that a rejected request must not
  modify the DSU.

- Not using path compression.

- Not initializing rank to zero.

- Using a variable named union, which is a
  reserved keyword in C++.

4. WHEN TO USE THIS APPROACH:

Use DSU when problems involve:

- Dynamic merging of groups.
- Connected components.
- Friendship networks.
- Network connectivity.
- Detecting cycles in undirected graphs.
- Kruskal's Minimum Spanning Tree algorithm.
- Checking whether two elements belong to
  the same component.

IMPORTANT INTERVIEW TAKEAWAY:

Whenever a problem involves merging groups,
think about DSU.

Whenever merging is conditional on restrictions,
validate the components BEFORE performing union.

============================================================

*/
