#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    int countPyramids(vector<vector<int>> &grid)
    {
        int m = grid.size();
        int n = grid[0].size();

        vector<vector<int>> dp(m, vector<int>(n, 0));
        int ans = 0;

        // Count normal pyramids (pointing upwards)
        for (int i = m - 1; i >= 0; i--)
        {
            for (int j = 0; j < n; j++)
            {
                if (grid[i][j] == 0)
                    continue;

                if (i == m - 1 || j == 0 || j == n - 1)
                {
                    dp[i][j] = 1;
                }
                else
                {
                    dp[i][j] = 1 + min({dp[i + 1][j - 1],
                                        dp[i + 1][j],
                                        dp[i + 1][j + 1]});
                }

                ans += dp[i][j] - 1;
            }
        }

        // Count inverted pyramids (pointing downwards)
        dp.assign(m, vector<int>(n, 0));

        for (int i = 0; i < m; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (grid[i][j] == 0)
                    continue;

                if (i == 0 || j == 0 || j == n - 1)
                {
                    dp[i][j] = 1;
                }
                else
                {
                    dp[i][j] = 1 + min({dp[i - 1][j - 1],
                                        dp[i - 1][j],
                                        dp[i - 1][j + 1]});
                }

                ans += dp[i][j] - 1;
            }
        }

        return ans;
    }
};

int main()
{
    Solution sol;

    vector<vector<int>> grid = {
        {0, 1, 1, 0},
        {1, 1, 1, 1}};

    cout << sol.countPyramids(grid) << endl;

    return 0;
}

/*
============================================================
                LEETCODE 2088
        COUNT PYRAMIDAL AND INVERSE PYRAMIDAL SUMS
============================================================

PROBLEM STATEMENT:
------------------
Given an m x n binary grid, count the number of
pyramidal and inverse-pyramidal plots.

A pyramid consists of:
- An apex cell containing 1.
- Each lower row contains consecutive 1s.
- Each lower row is wider by one cell on both sides.

An inverse pyramid is the same structure upside down.

A single cell is NOT considered a pyramid.

EXAMPLE:
--------
Input:
grid = [
    [0, 1, 1, 0],
    [1, 1, 1, 1]
]

Output:
2

Explanation:
Two valid pyramids of height 2 can be formed.

============================================================
BRUTE FORCE APPROACH
============================================================

IDEA:
-----
Consider every cell containing 1 as a possible apex.

For each apex:
1. Expand downward to check normal pyramids.
2. Expand upward to check inverse pyramids.
3. At every level, check whether all required cells are 1.
4. Count every valid structure having height >= 2.

PSEUDO CODE:
------------
ans = 0

for every cell (i, j):
    if grid[i][j] == 1:

        // Normal pyramid
        for height = 2 onwards:
            check required cells below
            if valid:
                ans++

        // Inverted pyramid
        for height = 2 onwards:
            check required cells above
            if valid:
                ans++

return ans

COMPLETE BRUTE FORCE CODE:
--------------------------
int countPyramids(vector<vector<int>>& grid) {
    int m = grid.size();
    int n = grid[0].size();
    int ans = 0;

    // Normal pyramids
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {

            if (grid[i][j] == 0) continue;

            for (int h = 2; i + h - 1 < m; h++) {
                bool valid = true;

                for (int r = 0; r < h; r++) {
                    int left = j - r;
                    int right = j + r;

                    if (left < 0 || right >= n) {
                        valid = false;
                        break;
                    }

                    for (int c = left; c <= right; c++) {
                        if (grid[i + r][c] == 0) {
                            valid = false;
                            break;
                        }
                    }

                    if (!valid) break;
                }

                if (valid) ans++;
                else break;
            }

            // Inverse pyramids
            for (int h = 2; i - h + 1 >= 0; h++) {
                bool valid = true;

                for (int r = 0; r < h; r++) {
                    int left = j - r;
                    int right = j + r;

                    if (left < 0 || right >= n) {
                        valid = false;
                        break;
                    }

                    for (int c = left; c <= right; c++) {
                        if (grid[i - r][c] == 0) {
                            valid = false;
                            break;
                        }
                    }

                    if (!valid) break;
                }

                if (valid) ans++;
                else break;
            }
        }
    }

    return ans;
}

TIME COMPLEXITY:
----------------
O(m * n * min(m, n)^2)

SPACE COMPLEXITY:
-----------------
O(1) auxiliary space.

============================================================
OPTIMAL APPROACH: DYNAMIC PROGRAMMING
============================================================

OBSERVATION:
------------
A pyramid of height h requires three smaller pyramids
directly below its apex:

- Bottom-left diagonal
- Bottom cell
- Bottom-right diagonal

Similarly, an inverse pyramid depends on the three
corresponding cells in the previous row.

INTUITION:
----------
Define:

dp[i][j] = Maximum height of a pyramid having its
           apex at cell (i, j).

For normal pyramids:

dp[i][j] =
    1 + min(
        dp[i+1][j-1],
        dp[i+1][j],
        dp[i+1][j+1]
    )

For inverse pyramids:

dp[i][j] =
    1 + min(
        dp[i-1][j-1],
        dp[i-1][j],
        dp[i-1][j+1]
    )

If grid[i][j] == 0:
    dp[i][j] = 0

Boundary cells have dp = 1 because they cannot
form a pyramid of height greater than 1 in that direction.

IMPORTANT:
----------
If dp[i][j] = 3, it means:
- One pyramid of height 2 exists.
- One pyramid of height 3 exists.

Therefore, contribution = dp[i][j] - 1.

We calculate both orientations separately and add
their contributions.

PSEUDO CODE:
------------
ans = 0

// Normal pyramids
Traverse rows from bottom to top:

    if grid[i][j] == 0:
        dp[i][j] = 0

    else if boundary:
        dp[i][j] = 1

    else:
        dp[i][j] = 1 + min(
            dp[i+1][j-1],
            dp[i+1][j],
            dp[i+1][j+1]
        )

    ans += dp[i][j] - 1

// Inverse pyramids
Reset dp to zero.

Traverse rows from top to bottom:

    if grid[i][j] == 0:
        dp[i][j] = 0

    else if boundary:
        dp[i][j] = 1

    else:
        dp[i][j] = 1 + min(
            dp[i-1][j-1],
            dp[i-1][j],
            dp[i-1][j+1]
        )

    ans += dp[i][j] - 1

return ans

COMPLETE OPTIMAL CODE:
----------------------
int countPyramids(vector<vector<int>>& grid) {
    int m = grid.size();
    int n = grid[0].size();

    vector<vector<int>> dp(m, vector<int>(n, 0));
    int ans = 0;

    // Normal pyramids
    for (int i = m - 1; i >= 0; i--) {
        for (int j = 0; j < n; j++) {

            if (grid[i][j] == 0) continue;

            if (i == m - 1 || j == 0 || j == n - 1) {
                dp[i][j] = 1;
            }
            else {
                dp[i][j] = 1 + min({
                    dp[i+1][j-1],
                    dp[i+1][j],
                    dp[i+1][j+1]
                });
            }

            ans += dp[i][j] - 1;
        }
    }

    // Inverse pyramids
    dp.assign(m, vector<int>(n, 0));

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {

            if (grid[i][j] == 0) continue;

            if (i == 0 || j == 0 || j == n - 1) {
                dp[i][j] = 1;
            }
            else {
                dp[i][j] = 1 + min({
                    dp[i-1][j-1],
                    dp[i-1][j],
                    dp[i-1][j+1]
                });
            }

            ans += dp[i][j] - 1;
        }
    }

    return ans;
}

TIME COMPLEXITY:
----------------
O(m * n)

We visit every cell exactly twice:
- Once for normal pyramids.
- Once for inverse pyramids.

Each cell takes O(1) time.

SPACE COMPLEXITY:
-----------------
O(m * n) for the DP matrix.

============================================================
DRY RUN WITH EXAMPLE
============================================================

Input:
grid = [
    [0, 1, 1, 0],
    [1, 1, 1, 1]
]

NORMAL PYRAMIDS:
----------------

Process from bottom to top.

Bottom row:
dp = [1, 1, 1, 1]

Top row:
- dp[0][1] = 1 + min(1, 1, 1) = 2
- dp[0][2] = 1 + min(1, 1, 1) = 2

Contribution:
- Cell (0,1): 2 - 1 = 1
- Cell (0,2): 2 - 1 = 1

Total normal pyramids = 2

INVERSE PYRAMIDS:
-----------------

Process from top to bottom.

Top row:
dp = [0, 1, 1, 0]

Bottom row:
All cells are either boundary cells or have
a zero predecessor contribution.

Total inverse pyramids = 0

FINAL ANSWER:
-------------
ans = 2 + 0 = 2

============================================================
INTERVIEW NOTES
============================================================

PATTERN:
--------
2D Dynamic Programming
Directional DP
Grid DP

KEY OBSERVATION:
----------------
The maximum pyramid height at a cell depends only
on three neighboring cells in the next row
(or previous row for inverse pyramids).

Every cell contributes:

    dp[i][j] - 1

This counts all valid pyramid heights except
the single-cell structure.

COMMON MISTAKES:
----------------
1. Counting height 1 as a pyramid.
   Always subtract 1 from the DP value.

2. Forgetting inverse pyramids.
   Both orientations must be counted.

3. Using the wrong traversal direction.
   Normal: bottom to top.
   Inverse: top to bottom.

4. Missing boundary conditions.
   First/last columns and the relevant outer row
   must have DP value 1 for a cell containing 1.

5. Forgetting to reset the DP matrix between
   the two directional calculations.

6. Counting only the maximum pyramid.
   A DP value of h contributes h - 1 pyramids.

WHEN TO USE THIS APPROACH:
--------------------------
Use this technique when:
- A shape is constructed from smaller neighboring shapes.
- A cell's answer depends on three adjacent cells.
- You need to count all possible heights.
- A grid problem has directional dependencies.
- Brute force repeatedly checks overlapping substructures.

FINAL COMPLEXITIES:
-------------------
Brute Force:
    Time  : O(m * n * min(m,n)^2)
    Space : O(1) auxiliary

Optimal DP:
    Time  : O(m * n)
    Space : O(m * n)

============================================================
                    END OF NOTES
============================================================
*/