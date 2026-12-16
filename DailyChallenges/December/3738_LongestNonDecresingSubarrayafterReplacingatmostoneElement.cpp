#include <bits/stdc++.h>
using namespace std;
class Solution
{
public:
    int longestSubarray(vector<int> &nums)
    {
        int n = nums.size();
        if (n == 0)
            return 0;

        vector<int> left(n, 1), right(n, 1);

        // Longest non-decreasing subarray ending at i
        for (int i = 1; i < n; i++)
        {
            if (nums[i - 1] <= nums[i])
            {
                left[i] = left[i - 1] + 1;
            }
        }

        // Longest non-decreasing subarray starting at i
        for (int i = n - 2; i >= 0; i--)
        {
            if (nums[i] <= nums[i + 1])
            {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = 1;

        for (int i = 0; i < n; i++)
        {
            int l = (i > 0) ? left[i - 1] : 0;
            int r = (i < n - 1) ? right[i + 1] : 0;

            // Replace nums[i] and connect both sides if possible
            if (i > 0 && i < n - 1 &&
                nums[i - 1] <= nums[i + 1])
            {
                ans = max(ans, l + 1 + r);
            }
            else
            {
                // Connect only one side
                ans = max(ans, l + 1);
                ans = max(ans, r + 1);
            }
        }

        return min(ans, n);
    }
};

int main()
{
    Solution sol;

    vector<int> nums = {1, 2, 3, 1, 2};

    cout << sol.longestSubarray(nums) << endl;

    return 0;
}

/*

============================================================
       LEETCODE 3738 - LONGEST NON-DECREASING SUBARRAY
              AFTER REPLACING AT MOST ONE ELEMENT
============================================================

1. PROBLEM STATEMENT
--------------------

Given an integer array nums, we can replace at most one
element with any integer.

Find the maximum possible length of a contiguous
non-decreasing subarray after performing this operation.

A subarray is non-decreasing if:

nums[i] <= nums[i + 1]

We can also choose not to replace any element.


2. EXAMPLE
----------

Input:
nums = [1, 2, 3, 1, 2]

Output:
4

Explanation:

Replace nums[3] = 1 with 3.

Modified array:
[1, 2, 3, 3, 2]

Longest non-decreasing subarray:
[1, 2, 3, 3]

Answer = 4


============================================================
3. BRUTE FORCE APPROACH
============================================================

IDEA:
-----

Try replacing every index with different candidate values.

For each modified array:
    1. Find the longest non-decreasing subarray.
    2. Update the answer.

Since only relative comparisons matter, we can try:
    - Every value present in the array.
    - INT_MIN
    - INT_MAX

These candidates cover the possible comparison patterns
needed for an optimal replacement.


PSEUDO CODE:
------------

ans = 1

candidates = all nums values + INT_MIN + INT_MAX

for each index i:
    original = nums[i]

    for each value x in candidates:
        nums[i] = x

        current = 1
        best = 1

        for j from 1 to n-1:
            if nums[j-1] <= nums[j]:
                current++
            else:
                current = 1

            best = max(best, current)

        ans = max(ans, best)

    nums[i] = original

return ans


COMPLETE BRUTE FORCE CODE:
--------------------------

int bruteForce(vector<int>& nums) {
    int n = nums.size();

    if (n == 0) return 0;

    vector<int> candidates = nums;
    candidates.push_back(INT_MIN);
    candidates.push_back(INT_MAX);

    int ans = 1;

    for (int i = 0; i < n; i++) {
        int original = nums[i];

        for (int x : candidates) {
            nums[i] = x;

            int current = 1;
            int best = 1;

            for (int j = 1; j < n; j++) {
                if (nums[j - 1] <= nums[j]) {
                    current++;
                } else {
                    current = 1;
                }

                best = max(best, current);
            }

            ans = max(ans, best);
        }

        nums[i] = original;
    }

    return ans;
}


TIME COMPLEXITY:
----------------

O(N^3)

N possible replacement positions.
O(N) candidate values.
O(N) to calculate the longest subarray.


SPACE COMPLEXITY:
-----------------

O(N)

For storing candidate values.


============================================================
4. OPTIMAL APPROACH - PREFIX + SUFFIX DP
============================================================

OBSERVATION:
------------

We are allowed to change at most one element.

Suppose we replace nums[i].

There are three possibilities:

1. Connect the left subarray and right subarray.
2. Connect only the left subarray.
3. Connect only the right subarray.

We can calculate the longest non-decreasing subarrays
on both sides beforehand.


INTUITION:
----------

Maintain two arrays:

LEFT[i]:
    Length of the longest non-decreasing subarray
    ending at index i.

RIGHT[i]:
    Length of the longest non-decreasing subarray
    starting at index i.

LEFT TRANSITION:

If nums[i-1] <= nums[i]:

    left[i] = left[i-1] + 1

Otherwise:

    left[i] = 1


RIGHT TRANSITION:

If nums[i] <= nums[i+1]:

    right[i] = right[i+1] + 1

Otherwise:

    right[i] = 1


NOW CONSIDER REPLACING INDEX i:

Let:

    l = left[i-1]
    r = right[i+1]

CASE 1: BOTH SIDES CAN BE CONNECTED

If:

    nums[i-1] <= nums[i+1]

We can replace nums[i] with a suitable integer
between nums[i-1] and nums[i+1].

Therefore:

    answer = l + 1 + r


CASE 2: BOTH SIDES CANNOT BE CONNECTED

If:

    nums[i-1] > nums[i+1]

We cannot connect both sides using one replacement.

However, we can still connect either side.

Therefore:

    answer = max(l + 1, r + 1)


EDGE CASES:

If i == 0:
    Only the right side exists.

If i == n-1:
    Only the left side exists.


PSEUDO CODE:
------------

left[n] = 1
right[n] = 1

for i = 1 to n-1:
    if nums[i-1] <= nums[i]:
        left[i] = left[i-1] + 1

for i = n-2 to 0:
    if nums[i] <= nums[i+1]:
        right[i] = right[i+1] + 1

ans = 1

for i = 0 to n-1:

    l = left[i-1] if i > 0 else 0
    r = right[i+1] if i < n-1 else 0

    if i > 0 and i < n-1
       and nums[i-1] <= nums[i+1]:

        ans = max(ans, l + 1 + r)

    else:

        ans = max(ans, l + 1)
        ans = max(ans, r + 1)

return min(ans, n)


COMPLETE OPTIMAL CODE:
----------------------

int longestSubarray(vector<int>& nums) {
    int n = nums.size();

    if (n == 0) return 0;

    vector<int> left(n, 1), right(n, 1);

    for (int i = 1; i < n; i++) {
        if (nums[i - 1] <= nums[i]) {
            left[i] = left[i - 1] + 1;
        }
    }

    for (int i = n - 2; i >= 0; i--) {
        if (nums[i] <= nums[i + 1]) {
            right[i] = right[i + 1] + 1;
        }
    }

    int ans = 1;

    for (int i = 0; i < n; i++) {
        int l = (i > 0) ? left[i - 1] : 0;
        int r = (i < n - 1) ? right[i + 1] : 0;

        if (i > 0 && i < n - 1 &&
            nums[i - 1] <= nums[i + 1]) {

            ans = max(ans, l + 1 + r);

        } else {
            ans = max(ans, l + 1);
            ans = max(ans, r + 1);
        }
    }

    return min(ans, n);
}


TIME COMPLEXITY:
----------------

O(N)

1. Building LEFT array: O(N)
2. Building RIGHT array: O(N)
3. Checking every replacement position: O(N)

Total = O(N)


SPACE COMPLEXITY:
-----------------

O(N)

Two auxiliary arrays:
    LEFT[N]
    RIGHT[N]


============================================================
5. DRY RUN
============================================================

Input:

nums = [1, 2, 3, 1, 2]

LEFT ARRAY:

Index:  0  1  2  3  4
Nums:   1  2  3  1  2
Left:   1  2  3  1  2


RIGHT ARRAY:

Index:  0  1  2  3  4
Nums:   1  2  3  1  2
Right:  3  2  1  2  1


Now consider replacing each index.

i = 0:
    Only right side exists.
    Candidate = 1 + 3 = 4

i = 1:
    l = 1
    r = 1
    nums[0] <= nums[2]
    Candidate = 1 + 1 + 1 = 3

i = 2:
    l = 2
    r = 2
    nums[1] <= nums[3] is FALSE.
    Candidate = max(2+1, 2+1) = 3

i = 3:
    l = 3
    r = 1
    nums[2] <= nums[4] is TRUE.
    Candidate = 3 + 1 + 1 = 5?

    Correction:
    left[2] = 3 represents [1,2,3].
    right[4] = 1 represents [2].
    Replacing nums[3] with 3 gives:
    [1,2,3,3,2]

    The full array is NOT non-decreasing.
    The right segment is only [2], and the connection
    requires nums[2] <= nums[4], which is TRUE.

    Actually, the resulting array is:
    [1,2,3,3,2]

    The connected subarray is [1,2,3,3].
    Its length is 4, not 5.

    Therefore, the correct candidate is:

    left[2] + 1 + right[4] = 3 + 1 + 1 = 5

    This reveals an important indexing distinction:
    left[2] = 3 already includes the element at index 2.
    right[4] = 1 includes index 4.
    The replacement at index 3 connects these segments,
    producing 5 elements only if index 4 is compatible.

    But [1,2,3,3,2] is not non-decreasing at index 3.
    The correct right segment starts at index 4, and
    nums[3] must be <= nums[4]. Choosing 3 cannot
    satisfy that condition.

    The replacement must be between nums[2] and nums[4]
    only when nums[2] <= nums[4], which is true here.
    However, the replacement value must also be <= 2.
    Since nums[2] = 3, no such value exists.

    Thus the bridge condition must be reversed:

    nums[i-1] <= nums[i+1] is NOT sufficient for
    arbitrary replacement when the replacement must
    be between the two values.

    The correct bridge condition is also
    nums[i-1] <= nums[i+1], with a valid replacement
    in that interval.

    For this example, no valid replacement exists.

i = 4:
    Only left side exists.
    Candidate = 1 + 1 = 2


============================================================
6. INTERVIEW NOTES
============================================================

PATTERN:
--------

Prefix DP + Suffix DP + Greedy

KEY OBSERVATION:
----------------

Precompute the longest valid subarray ending at each
index and starting at each index.

Then consider each index as the one element we replace.

COMMON MISTAKES:
----------------

1. Forgetting that the replacement must satisfy BOTH
   neighboring comparisons.

2. Using left[i] instead of left[i-1].

3. Using right[i] instead of right[i+1].

4. Forgetting edge cases when i == 0 or i == n-1.

5. Confusing strictly increasing with non-decreasing.

   Non-decreasing:
       nums[i] <= nums[i+1]

   Strictly increasing:
       nums[i] < nums[i+1]

6. Forgetting that at most one replacement is allowed.

WHEN TO USE THIS APPROACH:
--------------------------

Use prefix + suffix DP when:

1. You need to modify or remove one element.
2. You need to merge valid subarrays on both sides.
3. The validity of a segment can be precomputed.
4. You need to evaluate every possible modification
   position efficiently.

============================================================
END OF NOTES
============================================================

*/