#include <bits/stdc++.h>
using namespace std;
class Solution
{
public:
    vector<vector<int>> findFarmland(vector<vector<int>> &land)
    {
        int m = land.size();
        int n = land[0].size();

        vector<vector<int>> result;

        for (int i = 0; i < m; i++)
        {
            for (int j = 0; j < n; j++)
            {

                if (land[i][j] == 0)
                    continue;

                int c1 = j;

                // Find right boundary
                while (c1 < n && land[i][c1] == 1)
                {
                    c1++;
                }

                int r1 = i;

                // Find bottom boundary
                while (r1 < m && land[r1][j] == 1)
                {
                    r1++;
                }

                // Convert exclusive boundaries
                // into inclusive boundaries
                c1--;
                r1--;

                // Store top-left and bottom-right
                result.push_back({i, j, r1, c1});

                // Mark farmland as visited
                for (int k = i; k <= r1; k++)
                {
                    for (int l = j; l <= c1; l++)
                    {
                        land[k][l] = 0;
                    }
                }
            }
        }

        return result;
    }
};

// ============================================================
// MAIN FUNCTION (VS CODE RUNNABLE)
// ============================================================

int main()
{
    Solution obj;

    int m, n;

    cout << "Enter rows and columns: ";
    cin >> m >> n;

    vector<vector<int>> land(m, vector<int>(n));

    cout << "Enter matrix elements:\n";

    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> land[i][j];
        }
    }

    vector<vector<int>> result = obj.findFarmland(land);

    cout << "\nFarmland Groups:\n";

    for (auto &group : result)
    {
        cout << "[";
        for (int j = 0; j < 4; j++)
        {
            cout << group[j];

            if (j != 3)
                cout << ", ";
        }
        cout << "]\n";
    }

    return 0;
}

/*
================================================================
                    COMPLETE DSA NOTES
================================================================

PROBLEM STATEMENT:
------------------

You are given an m x n binary matrix land.

1 represents farmland.
0 represents forest.

Farmland consists of rectangular groups of connected 1s.

No two farmland groups are adjacent horizontally or vertically.

Return the coordinates of the top-left and bottom-right
corners of every farmland group.

Answer format:

{topRow, leftCol, bottomRow, rightCol}


================================================================
EXAMPLE
================================================================

Input:

land = {
    {1, 0, 0},
    {0, 1, 1},
    {0, 1, 1}
};

Output:

{
    {0, 0, 0, 0},
    {1, 1, 2, 2}
};

Explanation:

Group 1:
Top-left     = (0, 0)
Bottom-right = (0, 0)

Group 2:
Top-left     = (1, 1)
Bottom-right = (2, 2)


================================================================
BRUTE FORCE APPROACH
================================================================

1. IDEA:
--------

Use DFS to find all connected components of farmland.

Whenever we encounter an unvisited cell containing 1:

1. Start DFS from that cell.
2. Visit all connected farmland cells.
3. Maintain minimum row and column.
4. Maintain maximum row and column.
5. These four coordinates represent the rectangle.

Use a visited matrix to avoid processing cells twice.


2. PSEUDO CODE:
---------------

Initialize result array.
Initialize visited matrix.

For every cell (i, j):

    If land[i][j] == 1 and not visited:

        Initialize:
            minRow = i
            minCol = j
            maxRow = i
            maxCol = j

        Perform DFS(i, j):

            Mark current cell visited.

            Update minimum and maximum coordinates.

            Explore four directions:
                UP
                DOWN
                LEFT
                RIGHT

            Visit valid unvisited farmland cells.

        Add:
            {minRow, minCol, maxRow, maxCol}

Return result.


3. COMPLETE BRUTE FORCE CODE:
-----------------------------

class Solution {
public:

    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    void dfs(int i, int j,
             vector<vector<int>>& land,
             vector<vector<int>>& vis,
             int& minRow, int& minCol,
             int& maxRow, int& maxCol) {

        int m = land.size();
        int n = land[0].size();

        vis[i][j] = 1;

        minRow = min(minRow, i);
        minCol = min(minCol, j);
        maxRow = max(maxRow, i);
        maxCol = max(maxCol, j);

        for (int d = 0; d < 4; d++) {

            int ni = i + dr[d];
            int nj = j + dc[d];

            if (ni >= 0 && ni < m &&
                nj >= 0 && nj < n &&
                land[ni][nj] == 1 &&
                !vis[ni][nj]) {

                dfs(ni, nj, land, vis,
                    minRow, minCol,
                    maxRow, maxCol);
            }
        }
    }

    vector<vector<int>> findFarmland(
        vector<vector<int>>& land) {

        int m = land.size();
        int n = land[0].size();

        vector<vector<int>> vis(
            m, vector<int>(n, 0));

        vector<vector<int>> result;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {

                if (land[i][j] == 1 && !vis[i][j]) {

                    int minRow = i;
                    int minCol = j;
                    int maxRow = i;
                    int maxCol = j;

                    dfs(i, j, land, vis,
                        minRow, minCol,
                        maxRow, maxCol);

                    result.push_back({
                        minRow, minCol,
                        maxRow, maxCol
                    });
                }
            }
        }

        return result;
    }
}


4. TIME COMPLEXITY:
-------------------

O(M * N)

Every cell is visited at most once.


5. SPACE COMPLEXITY:
--------------------

O(M * N)

Visited matrix requires O(M * N).

DFS recursion stack can also take O(M * N)
in the worst case.


================================================================
OPTIMAL APPROACH
================================================================

1. OBSERVATION:
---------------

Every farmland group is guaranteed to be rectangular.

Also, no two farmland groups are adjacent.

When traversing the matrix from top to bottom
and left to right:

The first encountered cell containing 1 is
the top-left corner of that farmland rectangle.

Therefore, we do not need DFS or BFS.

We can directly find the rectangle boundaries.


2. INTUITION:
-------------

Suppose we encounter:

land[i][j] == 1

This is the top-left corner.

STEP 1:
Move right in the same row until we find 0.

The previous column is the right boundary.

STEP 2:
Move down in the same column until we find 0.

The previous row is the bottom boundary.

STEP 3:
Store:

{i, j, bottomRow, rightCol}

STEP 4:
Mark the complete rectangle as visited by changing
its cells from 1 to 0.

This prevents processing the same farmland again.


3. PSEUDO CODE:
---------------

Initialize result array.

For i = 0 to M - 1:

    For j = 0 to N - 1:

        If land[i][j] == 0:
            Continue.

        c1 = j

        While c1 < N and land[i][c1] == 1:
            c1++

        r1 = i

        While r1 < M and land[r1][j] == 1:
            r1++

        c1 = c1 - 1
        r1 = r1 - 1

        Add {i, j, r1, c1} to result.

        Mark rectangle as visited:

        For k = i to r1:
            For l = j to c1:
                land[k][l] = 0

Return result.


4. COMPLETE OPTIMAL CODE:
-------------------------

class Solution {
public:
    vector<vector<int>> findFarmland(
        vector<vector<int>>& land) {

        int m = land.size();
        int n = land[0].size();

        vector<vector<int>> result;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {

                if (land[i][j] == 0)
                    continue;

                int c1 = j;

                // Find right boundary
                while (c1 < n && land[i][c1] == 1) {
                    c1++;
                }

                int r1 = i;

                // Find bottom boundary
                while (r1 < m && land[r1][j] == 1) {
                    r1++;
                }

                c1--;
                r1--;

                result.push_back({i, j, r1, c1});

                // Mark visited
                for (int k = i; k <= r1; k++) {
                    for (int l = j; l <= c1; l++) {
                        land[k][l] = 0;
                    }
                }
            }
        }

        return result;
    }
}


5. TIME COMPLEXITY:
-------------------

O(M * N)

- Outer matrix traversal: O(M * N).
- Boundary detection: O(M * N) total.
- Marking farmland cells: O(M * N) total.

Every farmland cell is marked only once.


6. SPACE COMPLEXITY:
--------------------

O(1) Auxiliary Space.

No visited matrix or recursion stack is required.

Output space: O(K), where K is the number
of farmland groups.


================================================================
DRY RUN WITH EXAMPLE
================================================================

INPUT:

land = {
    {1, 0, 0},
    {0, 1, 1},
    {0, 1, 1}
};


INITIAL MATRIX:

        j=0   j=1   j=2

i=0      1     0     0

i=1      0     1     1

i=2      0     1     1


ITERATION 1:
------------

i = 0, j = 0

land[0][0] == 1

Top-left = (0, 0)

Find right boundary:

land[0][0] = 1
land[0][1] = 0

c1 = 1

Find bottom boundary:

land[0][0] = 1
land[1][0] = 0

r1 = 1

After decrement:

c1 = 0
r1 = 0

Store:

{0, 0, 0, 0}


ITERATION 2:
------------

i = 0, j = 1

land[0][1] == 0

Skip.


ITERATION 3:
------------

i = 0, j = 2

land[0][2] == 0

Skip.


ITERATION 4:
------------

i = 1, j = 0

land[1][0] == 0

Skip.


ITERATION 5:
------------

i = 1, j = 1

land[1][1] == 1

Top-left = (1, 1)

Find right boundary:

land[1][1] = 1
land[1][2] = 1

c1 = 3

Find bottom boundary:

land[1][1] = 1
land[2][1] = 1

r1 = 3

After decrement:

c1 = 2
r1 = 2

Store:

{1, 1, 2, 2}

Mark the rectangle as visited.


FINAL RESULT:

{
    {0, 0, 0, 0},
    {1, 1, 2, 2}
}


================================================================
INTERVIEW NOTES
================================================================

1. PATTERN:
-----------

Matrix Traversal + Rectangle Boundary Detection

Related concepts:

- 2D Matrix Traversal
- Connected Components
- DFS / BFS
- Boundary Detection
- Greedy Observation


2. KEY OBSERVATION:
-------------------

The first encountered 1 is the top-left corner
of its rectangular farmland group.

Because every group is rectangular and groups
are not adjacent, we can find its boundaries
using only rightward and downward traversal.

DFS/BFS is unnecessary.


3. COMMON MISTAKES:
-------------------

1. Forgetting to subtract 1 from c1 and r1.

2. Not checking array boundaries:

   c1 < n
   r1 < m

3. Confusing row and column coordinates.

4. Starting the marking loop from 0 instead of i.

5. Forgetting to mark the rectangle as visited
   when using this implementation.

6. Using DFS unnecessarily when the rectangular
   structure is guaranteed.

7. Modifying the input matrix without realizing
   that this implementation changes land.


4. WHEN TO USE THIS APPROACH:
-----------------------------

Use direct boundary detection when:

- Every connected region is rectangular.
- Regions do not touch horizontally or vertically.
- You need only the rectangle coordinates.
- The first encountered cell identifies the
  top-left corner.

Use DFS/BFS when:

- Connected regions have irregular shapes.
- Rectangle structure is not guaranteed.
- You need to explore arbitrary connected cells.


================================================================
                    END OF NOTES
================================================================
*/
