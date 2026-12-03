#include <bits/stdc++.h>
using namespace std;
class Solution
{
public:
    vector<int> sortItems(int n, int m, vector<int> &group,
                          vector<vector<int>> &beforeItems)
    {
        // Assign a unique group to every ungrouped item
        for (int i = 0; i < n; i++)
        {
            if (group[i] == -1)
            {
                group[i] = m++;
            }
        }

        int totalGroups = m;

        // Graphs and indegree arrays
        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(totalGroups);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(totalGroups, 0);

        // Build item-level and group-level graphs
        for (int i = 0; i < n; i++)
        {
            for (int prev : beforeItems[i])
            {

                // Same group: only item dependency
                if (group[i] == group[prev])
                {
                    itemGraph[prev].push_back(i);
                    itemIndegree[i]++;
                }
                else
                {
                    // Different groups: group dependency
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Topological sort for items
        auto topoSort = [](vector<vector<int>> &graph,
                           vector<int> &indegree)
        {
            queue<int> q;

            for (int i = 0; i < indegree.size(); i++)
            {
                if (indegree[i] == 0)
                {
                    q.push(i);
                }
            }

            vector<int> order;

            while (!q.empty())
            {
                int node = q.front();
                q.pop();

                order.push_back(node);

                for (int next : graph[node])
                {
                    indegree[next]--;

                    if (indegree[next] == 0)
                    {
                        q.push(next);
                    }
                }
            }

            if (order.size() != graph.size())
            {
                return vector<int>{};
            }

            return order;
        };

        // Sort groups
        vector<int> groupOrder =
            topoSort(groupGraph, groupIndegree);

        if (groupOrder.empty())
        {
            return {};
        }

        // Sort items
        vector<int> itemOrder =
            topoSort(itemGraph, itemIndegree);

        if (itemOrder.empty())
        {
            return {};
        }

        // Store sorted items group-wise
        vector<vector<int>> groupedItems(totalGroups);

        for (int item : itemOrder)
        {
            groupedItems[group[item]].push_back(item);
        }

        // Construct final answer following group order
        vector<int> ans;

        for (int g : groupOrder)
        {
            for (int item : groupedItems[g])
            {
                ans.push_back(item);
            }
        }

        return ans;
    }
};

int main()
{
    Solution sol;

    int n = 8, m = 2;

    vector<int> group = {-1, -1, 1, 0, 0, 1, 0, -1};

    vector<vector<int>> beforeItems = {
        {}, {6}, {5}, {6}, {3, 6}, {}, {}, {}};

    vector<int> ans = sol.sortItems(n, m, group, beforeItems);

    if (ans.empty())
    {
        cout << "No valid ordering exists\n";
    }
    else
    {
        cout << "Valid ordering: ";
        for (int x : ans)
        {
            cout << x << " ";
        }
        cout << "\n";
    }
    return 0;
}

/*
============================================================
                 LEETCODE 1203
       SORT ITEMS BY GROUP RESPECTING DEPENDENCIES
============================================================

1. PROBLEM STATEMENT
--------------------

There are n items numbered from 0 to n-1.

Each item belongs to a group numbered from 0 to m-1.
Some items may not belong to any group (-1).

We are given beforeItems[i], which contains all items
that must appear before item i.

We need to return an ordering such that:

1. Every item appears exactly once.
2. All dependencies are respected.
3. Items belonging to the same group appear consecutively.

If no valid ordering exists, return an empty vector.


2. EXAMPLE
----------

Input:

n = 8
m = 2

group = [-1,-1,1,0,0,1,0,-1]

beforeItems = [
    [],
    [6],
    [5],
    [6],
    [3,6],
    [],
    [],
    []
]

Output:

[6,3,4,5,2,0,1,7]

Explanation:

- All dependencies are satisfied.
- Items belonging to the same group are consecutive.
- Ungrouped items are treated as independent groups.

Note: Multiple valid answers may exist.


3. BRUTE FORCE APPROACH
-----------------------

IDEA:

Try to generate a valid ordering of all items while
maintaining group contiguity and dependency constraints.

We can enumerate possible permutations and validate each.

For every permutation:
1. Check whether all dependencies are satisfied.
2. Check whether every group's items are consecutive.
3. Return the first valid permutation.

This is extremely expensive and useful only for
understanding the constraints.

PSEUDO CODE:

function bruteForce(items):
    generate every permutation

    for each permutation:
        if all dependencies are satisfied
           AND every group is consecutive:
               return permutation

    return empty


COMPLETE BRUTE FORCE CODE:

------------------------------------------------------------

vector<int> bruteForce(
    int n,
    vector<int>& group,
    vector<vector<int>>& beforeItems
) {
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);

    do {
        vector<int> pos(n);

        for (int i = 0; i < n; i++) {
            pos[p[i]] = i;
        }

        bool valid = true;

        // Check dependencies
        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {
                if (pos[prev] > pos[i]) {
                    valid = false;
                    break;
                }
            }
            if (!valid) break;
        }

        if (!valid) continue;

        // Check group contiguity
        unordered_map<int, pair<int, int>> range;
        unordered_map<int, int> count;

        for (int i = 0; i < n; i++) {
            int g = group[p[i]];

            if (!range.count(g)) {
                range[g] = {i, i};
            }

            range[g].second = i;
            count[g]++;
        }

        for (auto& [g, r] : range) {
            if (r.second - r.first + 1 != count[g]) {
                valid = false;
                break;
            }
        }

        if (valid) return p;

    } while (next_permutation(p.begin(), p.end()));

    return {};
}

------------------------------------------------------------

TIME COMPLEXITY:

O(n! * (n + E))

E = Total number of dependency edges.

SPACE COMPLEXITY:

O(n + m)

Excluding recursion/internal permutation generation
and auxiliary validation structures.


4. OPTIMAL APPROACH
-------------------

OBSERVATION:

There are TWO different types of dependencies:

1. Dependencies between items belonging to the same group.
2. Dependencies between items belonging to different groups.

We need to maintain both item ordering and group ordering.

INTUITION:

Use TWO topological sorts.

GRAPH 1: ITEM GRAPH

- Contains n nodes.
- Add an edge prev -> i only when both items belong
  to the same group.
- This maintains internal ordering inside each group.

GRAPH 2: GROUP GRAPH

- Contains one node per group.
- Add an edge group[prev] -> group[i] whenever
  the dependency crosses two different groups.
- This maintains group-level ordering.

IMPORTANT:

Every item with group = -1 gets a unique new group.

After building both graphs:

1. Topologically sort the group graph.
2. Topologically sort the item graph.
3. Collect items according to their sorted groups.
4. Concatenate groups in topological order.

If either topological sort fails, return {}.


PSEUDO CODE:

function sortItems(n, m, group, beforeItems):

    Assign unique groups to ungrouped items

    Create itemGraph
    Create groupGraph

    Create itemIndegree
    Create groupIndegree

    for each item i:
        for each prev in beforeItems[i]:

            if group[i] == group[prev]:
                add prev -> i to itemGraph

            else:
                add group[prev] -> group[i]
                to groupGraph

    groupOrder = topologicalSort(groupGraph)

    if groupOrder is invalid:
        return empty

    itemOrder = topologicalSort(itemGraph)

    if itemOrder is invalid:
        return empty

    Put sorted items into their respective groups

    ans = empty

    for each group in groupOrder:
        append its items to ans

    return ans


COMPLETE OPTIMAL CODE:

------------------------------------------------------------

class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        int totalGroups = m;

        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(totalGroups);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(totalGroups, 0);

        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {

                if (group[i] == group[prev]) {
                    itemGraph[prev].push_back(i);
                    itemIndegree[i]++;
                }
                else {
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        auto topoSort = [](vector<vector<int>>& graph,
                           vector<int>& indegree) {

            queue<int> q;

            for (int i = 0; i < indegree.size(); i++) {
                if (indegree[i] == 0) {
                    q.push(i);
                }
            }

            vector<int> order;

            while (!q.empty()) {
                int node = q.front();
                q.pop();

                order.push_back(node);

                for (int next : graph[node]) {
                    indegree[next]--;

                    if (indegree[next] == 0) {
                        q.push(next);
                    }
                }
            }

            if (order.size() != graph.size()) {
                return vector<int>{};
            }

            return order;
        };

        vector<int> groupOrder =
            topoSort(groupGraph, groupIndegree);

        if (groupOrder.empty()) return {};

        vector<int> itemOrder =
            topoSort(itemGraph, itemIndegree);

        if (itemOrder.empty()) return {};

        vector<vector<int>> groupedItems(totalGroups);

        for (int item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }

        vector<int> ans;

        for (int g : groupOrder) {
            for (int item : groupedItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};

------------------------------------------------------------

TIME COMPLEXITY:

O(n + m + E)

Where:

n = Number of items
m = Number of original groups
E = Total number of dependency edges

Both topological sorts together take linear time.
Building graphs and constructing the answer also take
linear time.

SPACE COMPLEXITY:

O(n + m + E)

For:
- Item graph
- Group graph
- Indegree arrays
- Grouped items
- Topological ordering
- Final answer


5. DRY RUN WITH EXAMPLE
-----------------------

Input:

n = 8
m = 2

group = [-1,-1,1,0,0,1,0,-1]

beforeItems = [
    [],
    [6],
    [5],
    [6],
    [3,6],
    [],
    [],
    []
]

STEP 1: ASSIGN UNIQUE GROUPS

Original groups:

Item 0 -> -1
Item 1 -> -1
Item 2 -> 1
Item 3 -> 0
Item 4 -> 0
Item 5 -> 1
Item 6 -> 0
Item 7 -> -1

Assign new groups:

Item 0 -> 2
Item 1 -> 3
Item 7 -> 4

Updated groups:

[2,3,1,0,0,1,0,4]

Total groups = 5


STEP 2: BUILD ITEM GRAPH

Same-group dependencies:

Item 3 -> Item 4

Item graph:

3 -> 4


STEP 3: BUILD GROUP GRAPH

Cross-group dependencies:

Item 6 -> Item 1
Group 0 -> Group 3

Item 6 -> Item 4
Same group, already handled in item graph.

Item 5 -> Item 2
Same group, already handled in item graph.

Group graph:

0 -> 3


STEP 4: TOPOLOGICAL SORT GROUPS

One possible ordering:

[0,1,2,3,4]


STEP 5: TOPOLOGICAL SORT ITEMS

Item graph:

3 -> 4

One possible ordering:

[0,1,2,3,5,6,7,4]

Notice that item 3 appears before item 4.


STEP 6: GROUP ITEMS

Group 0: [3,4,6]
Group 1: [2,5]
Group 2: [0]
Group 3: [1]
Group 4: [7]


STEP 7: CONSTRUCT ANSWER

Follow group order:

Group 0 -> [3,4,6]
Group 1 -> [2,5]
Group 2 -> [0]
Group 3 -> [1]
Group 4 -> [7]

One valid answer:

[3,4,6,2,5,0,1,7]

All dependencies are satisfied and each group
appears contiguously.


6. INTERVIEW NOTES
------------------

PATTERN:

- Topological Sorting
- Kahn's Algorithm (BFS)
- Directed Acyclic Graph (DAG)
- Multi-level Dependency Resolution

KEY OBSERVATION:

A single topological sort of items is insufficient
because items belonging to the same group must
also appear consecutively.

Therefore, use two levels of topological sorting:

1. Group-level ordering.
2. Item-level ordering within groups.

COMMON MISTAKES:

1. Not assigning unique groups to -1 items.
2. Adding every dependency to both graphs.
3. Forgetting to check cycles in either graph.
4. Sorting items but ignoring group contiguity.
5. Adding same-group dependencies to the group graph.
6. Forgetting that multiple valid answers can exist.
7. Assuming an empty group ordering always means
   there is a cycle without checking the n = 0 case.

WHEN TO USE THIS APPROACH:

Use this pattern when a problem contains:

- Items with group/category restrictions.
- Dependencies between individual items.
- A requirement that each category stays contiguous.
- Multiple levels of ordering constraints.

Similar concepts appear in:

- Course scheduling
- Build systems
- Task dependency resolution
- Job scheduling
- Hierarchical DAG problems

============================================================
                 END OF NOTES
============================================================
*/