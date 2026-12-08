#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        long long totalSum = 0;
        for (int x : nums) {
            totalSum += x;
        }
        long long leftSum = 0;
        long long minDiff = LLONG_MAX;
        int ans = 0;
        for (int i = 0; i < n; i++) {
            leftSum += nums[i];
            long long leftAvg = leftSum / (i + 1);
            long long rightAvg = 0;
            if (i != n - 1) {
                rightAvg = (totalSum - leftSum) / (n - i - 1);
            }
            long long diff = abs(leftAvg - rightAvg);
            if (diff < minDiff) {
                minDiff = diff;
                ans = i;
            }
        }
        return ans;
    }
};
int main() {
    Solution sol;
    vector<int> nums = {2, 5, 3, 9, 5, 3};
    cout << sol.minimumAverageDifference(nums) << endl;
    return 0;
}
/*
============================================================
                LEETCODE 2256
          MINIMUM AVERAGE DIFFERENCE
============================================================

1. PROBLEM STATEMENT
--------------------

Given an integer array nums of length n.

For every index i, calculate:

Left Average:
    Average of nums[0 ... i]

Right Average:
    Average of nums[i+1 ... n-1]

If the right subarray is empty, its average is 0.

All averages use integer division (floor division).

Find the index having the minimum absolute difference
between the left average and right average.

If multiple indices have the same minimum difference,
return the smallest index.


2. EXAMPLE
----------

Input:
nums = [2, 5, 3, 9, 5, 3]

Output:
3

Explanation:

Index 0:
Left Avg  = 2
Right Avg = 5
Difference = 3

Index 1:
Left Avg  = 3
Right Avg = 5
Difference = 2

Index 2:
Left Avg  = 3
Right Avg = 5
Difference = 2

Index 3:
Left Avg  = 4
Right Avg = 4
Difference = 0

Index 4:
Left Avg  = 4
Right Avg = 3
Difference = 1

Index 5:
Left Avg  = 4
Right Avg = 0
Difference = 4

Minimum difference = 0
Answer = 3


============================================================
3. BRUTE FORCE APPROACH
============================================================

IDEA:
-----

For every index i:

1. Calculate the left subarray sum.
2. Calculate the left average.
3. Calculate the right subarray sum.
4. Calculate the right average.
5. Find their absolute difference.
6. Update the answer if the difference is smaller.

Repeat for every index.


PSEUDO CODE:
------------

ans = 0
minDiff = infinity

for i from 0 to n-1:

    leftSum = 0
    rightSum = 0

    for j from 0 to i:
        leftSum += nums[j]

    for j from i+1 to n-1:
        rightSum += nums[j]

    leftAvg = leftSum / (i+1)

    if i == n-1:
        rightAvg = 0
    else:
        rightAvg = rightSum / (n-i-1)

    diff = abs(leftAvg - rightAvg)

    if diff < minDiff:
        minDiff = diff
        ans = i

return ans


COMPLETE BRUTE FORCE CODE:
--------------------------

class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();

        long long minDiff = LLONG_MAX;
        int ans = 0;

        for (int i = 0; i < n; i++) {

            long long leftSum = 0;
            long long rightSum = 0;

            for (int j = 0; j <= i; j++) {
                leftSum += nums[j];
            }

            for (int j = i + 1; j < n; j++) {
                rightSum += nums[j];
            }

            long long leftAvg = leftSum / (i + 1);

            long long rightAvg = 0;

            if (i != n - 1) {
                rightAvg = rightSum / (n - i - 1);
            }

            long long diff = abs(leftAvg - rightAvg);

            if (diff < minDiff) {
                minDiff = diff;
                ans = i;
            }
        }

        return ans;
    }
};


TIME COMPLEXITY:
----------------
O(N^2)

For every index, we traverse the left and right subarrays.

SPACE COMPLEXITY:
-----------------
O(1)

No extra data structure is used.


============================================================
4. OPTIMAL APPROACH
============================================================

OBSERVATION:
------------

The total sum of the array can be calculated once.

For any index i:

Left Sum = Sum of elements from 0 to i

Right Sum = Total Sum - Left Sum

Therefore, we do not need to calculate the right
subarray sum again and again.


INTUITION:
----------

Use a running prefix sum.

1. Calculate totalSum before starting the loop.
2. Maintain leftSum while traversing the array.
3. At every index:

   leftSum += nums[i]

   rightSum = totalSum - leftSum

4. Calculate both averages.
5. Calculate their absolute difference.
6. Update the minimum difference and answer.

Since we traverse only once, the solution is O(N).


PSEUDO CODE:
------------

totalSum = sum(nums)

leftSum = 0
minDiff = infinity
ans = 0

for i from 0 to n-1:

    leftSum += nums[i]

    rightSum = totalSum - leftSum

    leftAvg = leftSum / (i+1)

    if i == n-1:
        rightAvg = 0
    else:
        rightAvg = rightSum / (n-i-1)

    diff = abs(leftAvg - rightAvg)

    if diff < minDiff:
        minDiff = diff
        ans = i

return ans


COMPLETE OPTIMAL CODE:
----------------------

class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();

        long long totalSum = 0;

        for (int x : nums) {
            totalSum += x;
        }

        long long leftSum = 0;
        long long minDiff = LLONG_MAX;

        int ans = 0;

        for (int i = 0; i < n; i++) {

            leftSum += nums[i];

            long long rightSum = totalSum - leftSum;

            long long leftAvg = leftSum / (i + 1);

            long long rightAvg = 0;

            if (i != n - 1) {
                rightAvg = rightSum / (n - i - 1);
            }

            long long diff = abs(leftAvg - rightAvg);

            if (diff < minDiff) {
                minDiff = diff;
                ans = i;
            }
        }

        return ans;
    }
}


TIME COMPLEXITY:
----------------
O(N)

1. Calculating total sum: O(N)
2. Traversing the array: O(N)

Overall: O(N)


SPACE COMPLEXITY:
-----------------
O(1)

Only a few variables are used.


============================================================
5. DRY RUN WITH EXAMPLE
============================================================

Input:
nums = [2, 5, 3, 9, 5, 3]

Total Sum = 27

Initially:
leftSum = 0
minDiff = infinity
ans = 0


i = 0:

leftSum = 2
rightSum = 27 - 2 = 25

leftAvg = 2 / 1 = 2
rightAvg = 25 / 5 = 5

diff = |2 - 5| = 3

minDiff = 3
ans = 0


i = 1:

leftSum = 7
rightSum = 27 - 7 = 20

leftAvg = 7 / 2 = 3
rightAvg = 20 / 4 = 5

diff = |3 - 5| = 2

minDiff = 2
ans = 1


i = 2:

leftSum = 10
rightSum = 27 - 10 = 17

leftAvg = 10 / 3 = 3
rightAvg = 17 / 3 = 5

diff = |3 - 5| = 2

No update because diff == minDiff.


i = 3:

leftSum = 19
rightSum = 27 - 19 = 8

leftAvg = 19 / 4 = 4
rightAvg = 8 / 2 = 4

diff = |4 - 4| = 0

minDiff = 0
ans = 3


i = 4:

leftSum = 24
rightSum = 27 - 24 = 3

leftAvg = 24 / 5 = 4
rightAvg = 3 / 1 = 3

diff = |4 - 3| = 1

No update.


i = 5:

leftSum = 27
rightSum = 0

leftAvg = 27 / 6 = 4
rightAvg = 0

diff = |4 - 0| = 4

No update.


FINAL ANSWER:
-------------

3


============================================================
6. INTERVIEW NOTES
============================================================

PATTERN:
--------

Prefix Sum + Running Sum + Greedy Minimum Tracking


KEY OBSERVATION:
----------------

Right Sum = Total Sum - Left Sum

Precomputing the total sum avoids repeatedly
traversing the right subarray.


COMMON MISTAKES:
----------------

1. Forgetting that averages use integer division.

2. Forgetting that the right average is 0 when
   the right subarray is empty.

3. Using int for sums instead of long long.

4. Updating the answer using <= instead of <.

   Use < to preserve the smallest index when
   multiple indices have the same difference.

5. Incorrectly calculating the right subarray size.

   Right Size = n - i - 1

6. Forgetting to include the current element in
   leftSum before calculating the averages.


WHEN TO USE THIS APPROACH:
--------------------------

Use this technique when:

1. You need to compare prefix and suffix subarrays.
2. You need repeated subarray sum calculations.
3. The array is traversed from left to right.
4. One side's sum can be derived from the total sum.
5. You need an O(N) solution instead of O(N^2).

RELATED PATTERNS:
-----------------

- Prefix Sum
- Suffix Sum
- Running Sum
- Array Traversal
- Minimum Difference

============================================================
                  END OF NOTES
============================================================
*/