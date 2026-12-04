#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    int firstMatchingIndex(string s)
    {
        int n = s.size();

        int left = 0, right = n - 1;

        while (left <= right)
        {
            if (s[left] == s[right])
            {
                return left;
            }

            left++;
            right--;
        }

        return -1;
    }
};

int main()
{
    Solution sol;

    string s;
    cin >> s;

    cout << sol.firstMatchingIndex(s) << endl;

    return 0;
}

/*
============================================================
            LEETCODE 3884: FIRST MATCHING CHARACTER
                       FROM BOTH ENDS
============================================================

PROBLEM STATEMENT:
------------------
Given a string s of length n containing lowercase English
letters, find the smallest index i such that:

    s[i] == s[n - i - 1]

Return the smallest valid index.
If no such index exists, return -1.

EXAMPLE:
--------
Input:
    s = "abcacbd"

Output:
    1

Explanation:
    i = 0: s[0] = 'a', s[6] = 'd' -> Not equal
    i = 1: s[1] = 'b', s[5] = 'b' -> Equal

    Therefore, answer = 1.

Other Examples:

    Input: "abc"
    Output: 1

    Input: "abcdab"
    Output: -1


============================================================
BRUTE FORCE APPROACH
============================================================

1. IDEA:
--------
Check every index from 0 to n-1.

For every index i, compare:
    s[i] and s[n-i-1]

If both characters are equal, return i immediately.

Otherwise, continue checking.

If no matching index is found, return -1.

2. PSEUDO CODE:
---------------
function firstMatchingIndex(s):

    n = length(s)

    for i = 0 to n-1:

        if s[i] == s[n-i-1]:
            return i

    return -1


3. COMPLETE BRUTE FORCE CODE:
------------------------------
class Solution {
public:
    int firstMatchingIndex(string s) {

        int n = s.size();

        for (int i = 0; i < n; i++) {

            if (s[i] == s[n-i-1]) {
                return i;
            }
        }

        return -1;
    }
};


4. TIME COMPLEXITY:
-------------------
O(n)

We check each index at most once.

5. SPACE COMPLEXITY:
--------------------
O(1)

Only a constant amount of extra space is used.


============================================================
OPTIMAL APPROACH: TWO POINTERS
============================================================

1. OBSERVATION:
---------------
We need to compare characters from opposite ends.

The required comparison is:

    s[i] == s[n-i-1]

Notice that both indices move towards the center.

Therefore, we can use two pointers:

    left  = 0
    right = n-1

Instead of calculating the mirrored index every time,
we directly maintain the left and right positions.

We only need to check until:

    left <= right

2. INTUITION:
-------------
Start with two pointers:

    left = 0
    right = n-1

At every step:

    1. Compare s[left] and s[right].
    2. If equal, return left.
    3. Otherwise, move both pointers towards the center.

Since left moves in increasing order, the first match
is guaranteed to be the smallest valid index.

IMPORTANT:
For an odd-length string, both pointers eventually meet
at the middle character.

A character always matches itself.

3. PSEUDO CODE:
---------------
function firstMatchingIndex(s):

    left = 0
    right = length(s) - 1

    while left <= right:

        if s[left] == s[right]:
            return left

        left = left + 1
        right = right - 1

    return -1


4. COMPLETE OPTIMAL CODE:
--------------------------
class Solution {
public:
    int firstMatchingIndex(string s) {

        int n = s.size();

        int left = 0;
        int right = n - 1;

        while (left <= right) {

            if (s[left] == s[right]) {
                return left;
            }

            left++;
            right--;
        }

        return -1;
    }
};


5. TIME COMPLEXITY:
-------------------
O(n)

Both pointers move towards the center.
At most ceil(n/2) comparisons are performed.

6. SPACE COMPLEXITY:
--------------------
O(1)

No extra data structure is required.


============================================================
DRY RUN WITH EXAMPLE
============================================================

Input:
    s = "abcacbd"

String indices:

    Index:  0 1 2 3 4 5 6
    String: a b c a c b d

Initially:

    left = 0
    right = 6

ITERATION 1:
------------
    s[left]  = s[0] = 'a'
    s[right] = s[6] = 'd'

    'a' != 'd'

    left  = 1
    right = 5

ITERATION 2:
------------
    s[left]  = s[1] = 'b'
    s[right] = s[5] = 'b'

    'b' == 'b'

    Return left = 1

FINAL OUTPUT:
-------------
    1


============================================================
INTERVIEW NOTES
============================================================

1. PATTERN:
-----------
Two Pointers

More specifically:
Opposite Direction / Converging Pointers.

2. KEY OBSERVATION:
-------------------
The problem compares symmetric characters from both ends.

Instead of calculating:

    s[i] == s[n-i-1]

Use two pointers:

    left = 0
    right = n-1

Move both towards the center.

3. COMMON MISTAKES:
-------------------
- Forgetting to check the middle character.
- Using left < right instead of left <= right.
- Returning right instead of left.
- Continuing after finding the first match.
- Forgetting to return -1 if no match exists.

IMPORTANT EDGE CASES:

    "a"       -> 0
    "aa"      -> 0
    "ab"      -> -1
    "abc"     -> 1
    "abcacbd" -> 1
    "abcdab"  -> -1

4. WHEN TO USE THIS APPROACH:
-----------------------------
Use converging two pointers when:

- Comparing elements from opposite ends.
- Checking symmetric positions.
- Processing palindromes.
- Finding matching pairs from both ends.
- Moving towards the center of an array or string.

============================================================
FINAL COMPLEXITY
============================================================

Approach       Time Complexity    Space Complexity

Brute Force        O(n)                O(1)
Optimal            O(n)                O(1)

The two-pointer approach is optimal because it checks
only the necessary symmetric pairs and uses constant space.

============================================================
                    END OF NOTES
============================================================
*/