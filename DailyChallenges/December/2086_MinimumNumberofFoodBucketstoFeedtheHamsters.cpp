#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();
        vector<bool> placed(n, false);
        int ans = 0;

        for (int i = 0; i < n; i++) {
            if (hamsters[i] == 'H') {

                // Already covered by a bucket on the left
                if (i > 0 && placed[i - 1]) {
                    continue;
                }

                // Place bucket on the right if possible
                if (i + 1 < n && hamsters[i + 1] == '.') {
                    placed[i + 1] = true;
                    ans++;
                }

                // Otherwise, place bucket on the left
                else if (i > 0 && hamsters[i - 1] == '.') {
                    placed[i - 1] = true;
                    ans++;
                }

                // No valid position available
                else {
                    return -1;
                }
            }
        }

        return ans;
    }
};

int main() {
    Solution sol;

    string hamsters = "H..H";

    cout << sol.minimumBuckets(hamsters) << endl;

    return 0;
}

/*
============================================================
                    LEETCODE 2086
       MINIMUM NUMBER OF BUCKETS REQUIRED TO COLLECT RAINWATER
============================================================

PROBLEM STATEMENT:

You are given a 0-indexed string hamsters representing a
street.

Each character is either:
'H' -> A house containing a hamster.
'.' -> An empty space where a bucket can be placed.

Every hamster must have a bucket in an adjacent position
(left or right).

Return the minimum number of buckets required to collect
rainwater for all hamsters.

If it is impossible to place buckets for every hamster,
return -1.

------------------------------------------------------------
EXAMPLE:

Input:
hamsters = "H..H"

Output:
2

Explanation:

Place one bucket at index 1 and another at index 2.

Street:
H B B H

Both hamsters have an adjacent bucket.

------------------------------------------------------------
BRUTE FORCE APPROACH:

1. IDEA:

Try every possible placement of buckets in empty positions.

For every configuration:
- Check whether all hamsters have an adjacent bucket.
- Count the number of buckets.
- Keep track of the minimum valid count.

This approach explores all possible subsets of empty
positions.

2. PSEUDO CODE:

function solve(hamsters):
    emptyPositions = positions containing '.'

    ans = infinity

    for every subset of emptyPositions:
        if every hamster has an adjacent bucket:
            ans = min(ans, number of selected buckets)

    if ans == infinity:
        return -1

    return ans

3. COMPLETE BRUTE FORCE CODE:

int bruteForce(string hamsters) {
    int n = hamsters.size();

    vector<int> empty;

    for (int i = 0; i < n; i++) {
        if (hamsters[i] == '.') {
            empty.push_back(i);
        }
    }

    int m = empty.size();
    int ans = INT_MAX;

    for (int mask = 0; mask < (1 << m); mask++) {

        vector<bool> bucket(n, false);
        int cnt = 0;

        for (int j = 0; j < m; j++) {
            if (mask & (1 << j)) {
                bucket[empty[j]] = true;
                cnt++;
            }
        }

        bool valid = true;

        for (int i = 0; i < n; i++) {
            if (hamsters[i] == 'H') {

                bool covered = false;

                if (i > 0 && bucket[i - 1])
                    covered = true;

                if (i + 1 < n && bucket[i + 1])
                    covered = true;

                if (!covered) {
                    valid = false;
                    break;
                }
            }
        }

        if (valid) {
            ans = min(ans, cnt);
        }
    }

    return ans == INT_MAX ? -1 : ans;
}

4. TIME COMPLEXITY:

Let n = length of string.

Number of empty positions <= n.

Number of subsets = O(2^n).

Checking each configuration takes O(n).

Time Complexity: O(n * 2^n)

5. SPACE COMPLEXITY:

O(n) for the bucket array.

------------------------------------------------------------
OPTIMAL APPROACH:

1. OBSERVATION:

A hamster can be covered by placing a bucket either:
- Immediately to its left.
- Immediately to its right.

We should prefer placing a bucket on the right whenever
possible.

Why?

A bucket on the right may also cover the next hamster,
avoiding an additional bucket.

2. INTUITION:

Traverse the string from left to right.

For every hamster:

CASE 1:
If there is already a bucket on its left,
it is already covered.

Do nothing.

CASE 2:
If the right position is empty,
place a bucket on the right.

CASE 3:
Otherwise, if the left position is empty,
place a bucket on the left.

CASE 4:
If neither side is available,
return -1 because it is impossible to cover this hamster.

Maintain a boolean array to remember bucket positions.

3. PSEUDO CODE:

function minimumBuckets(hamsters):

    n = length(hamsters)
    placed = boolean array of size n
    ans = 0

    for i from 0 to n-1:

        if hamsters[i] == 'H':

            if i > 0 and placed[i-1]:
                continue

            if i+1 < n and hamsters[i+1] == '.':
                placed[i+1] = true
                ans++

            else if i > 0 and hamsters[i-1] == '.':
                placed[i-1] = true
                ans++

            else:
                return -1

    return ans

4. COMPLETE OPTIMAL CODE:

class Solution {
public:
    int minimumBuckets(string hamsters) {

        int n = hamsters.size();

        vector<bool> placed(n, false);

        int ans = 0;

        for (int i = 0; i < n; i++) {

            if (hamsters[i] == 'H') {

                if (i > 0 && placed[i - 1]) {
                    continue;
                }

                if (i + 1 < n && hamsters[i + 1] == '.') {
                    placed[i + 1] = true;
                    ans++;
                }

                else if (i > 0 && hamsters[i - 1] == '.') {
                    placed[i - 1] = true;
                    ans++;
                }

                else {
                    return -1;
                }
            }
        }

        return ans;
    }
};

5. TIME COMPLEXITY:

O(n)

Every character is visited exactly once.

Each iteration performs constant-time operations.

6. SPACE COMPLEXITY:

O(n)

Boolean array of size n is used to track bucket positions.

------------------------------------------------------------
DRY RUN WITH EXAMPLE:

Input:
hamsters = "H..H"

Index:
             0 1 2 3

String:
             H . . H

Initially:
ans = 0
placed = [0, 0, 0, 0]

ITERATION 1:

i = 0
hamsters[0] = 'H'

Check right:
hamsters[1] = '.'

Place bucket at index 1.

placed = [0, 1, 0, 0]
ans = 1

ITERATION 2:

i = 1
hamsters[1] = '.'

No action.

ITERATION 3:

i = 2
hamsters[2] = '.'

No action.

ITERATION 4:

i = 3
hamsters[3] = 'H'

Check left:
placed[2] = false

Check right:
Out of bounds.

Check left position:
hamsters[2] = '.'

Place bucket at index 2.

placed = [0, 1, 1, 0]
ans = 2

FINAL OUTPUT:

2

Street arrangement:

H B B H

Both hamsters are covered.

------------------------------------------------------------
INTERVIEW NOTES:

1. PATTERN:

Greedy Algorithm
+
Linear Traversal
+
Local Optimal Choice

2. KEY OBSERVATION:

Always try placing a bucket on the right first.

This can potentially cover the current hamster as well
as the next hamster.

If the right side is unavailable, try the left side.

3. COMMON MISTAKES:

- Forgetting to check whether a hamster is already covered
  by a bucket on its left.

- Placing multiple buckets unnecessarily.

- Not checking array boundaries.

- Forgetting to return -1 when neither adjacent position
  can contain a bucket.

- Using the original string alone to track placed buckets.
  Maintain a separate array or update the string carefully.

4. WHEN TO USE THIS APPROACH:

Use this greedy pattern when:

- Every element needs to be covered by a neighboring
  selected position.

- Selecting a position can cover multiple neighboring
  elements.

- A locally optimal placement can reduce future selections.

- The problem asks for minimum placements or resources.

------------------------------------------------------------
FINAL COMPLEXITIES:

Optimal Time Complexity:  O(n)
Optimal Space Complexity: O(n)

============================================================
*/