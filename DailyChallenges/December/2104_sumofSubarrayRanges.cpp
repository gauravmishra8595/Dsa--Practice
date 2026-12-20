#include <bits/stdc++.h>
using namespace std;
class Solution
{
public:
    long long subArrayRanges(vector<int> &nums)
    {
        int n = nums.size();

        vector<int> nse(n), pse(n), nge(n), pge(n);
        stack<int> st;

        // Previous Smaller Element (strictly smaller)
        for (int i = 0; i < n; i++)
        {
            while (!st.empty() && nums[st.top()] >= nums[i])
            {
                st.pop();
            }

            pse[i] = st.empty() ? -1 : st.top();
            st.push(i);
        }

        while (!st.empty())
            st.pop();

        // Next Smaller Element (smaller or equal)
        for (int i = n - 1; i >= 0; i--)
        {
            while (!st.empty() && nums[st.top()] > nums[i])
            {
                st.pop();
            }

            nse[i] = st.empty() ? n : st.top();
            st.push(i);
        }

        while (!st.empty())
            st.pop();

        // Previous Greater Element (strictly greater)
        for (int i = 0; i < n; i++)
        {
            while (!st.empty() && nums[st.top()] <= nums[i])
            {
                st.pop();
            }

            pge[i] = st.empty() ? -1 : st.top();
            st.push(i);
        }

        while (!st.empty())
            st.pop();

        // Next Greater Element (greater or equal)
        for (int i = n - 1; i >= 0; i--)
        {
            while (!st.empty() && nums[st.top()] < nums[i])
            {
                st.pop();
            }

            nge[i] = st.empty() ? n : st.top();
            st.push(i);
        }

        long long sumMax = 0;
        long long sumMin = 0;

        for (int i = 0; i < n; i++)
        {
            long long leftMin = i - pse[i];
            long long rightMin = nse[i] - i;

            long long leftMax = i - pge[i];
            long long rightMax = nge[i] - i;

            sumMin += (long long)nums[i] * leftMin * rightMin;
            sumMax += (long long)nums[i] * leftMax * rightMax;
        }

        return sumMax - sumMin;
    }
};

int main()
{
    Solution sol;

    vector<int> nums = {1, 2, 3};

    cout << sol.subArrayRanges(nums) << endl;

    return 0;
}

/*
============================================================
          LEETCODE 2104: SUM OF SUBARRAY RANGES
============================================================

PROBLEM STATEMENT:

Given an integer array nums, find the sum of the ranges
of all possible non-empty subarrays.

Range of a subarray =
Maximum element - Minimum element.

Return the sum of all subarray ranges.

------------------------------------------------------------
EXAMPLE:

Input:
nums = [1, 2, 3]

Output:
4

Explanation:

Subarrays:

[1]       -> 1 - 1 = 0
[2]       -> 2 - 2 = 0
[3]       -> 3 - 3 = 0
[1,2]     -> 2 - 1 = 1
[2,3]     -> 3 - 2 = 1
[1,2,3]   -> 3 - 1 = 2

Total = 0 + 0 + 0 + 1 + 1 + 2 = 4

------------------------------------------------------------
BRUTE FORCE APPROACH:

IDEA:

Generate every possible subarray.

For each starting index:
1. Initialize minimum and maximum with nums[i].
2. Extend the subarray using another loop.
3. Update minimum and maximum.
4. Add maximum - minimum to the answer.

PSEUDO CODE:

sum = 0

for i = 0 to n-1:

    mn = nums[i]
    mx = nums[i]

    for j = i to n-1:

        mn = min(mn, nums[j])
        mx = max(mx, nums[j])

        sum += mx - mn

return sum

COMPLETE BRUTE FORCE CODE:

    long long subArrayRanges(vector<int>& nums) {

        int n = nums.size();
        long long sum = 0;

        for (int i = 0; i < n; i++) {

            int mn = nums[i];
            int mx = nums[i];

            for (int j = i; j < n; j++) {

                mn = min(mn, nums[j]);
                mx = max(mx, nums[j]);

                sum += (long long)mx - mn;
            }
        }

        return sum;
    }

TIME COMPLEXITY:

O(n^2)

Two nested loops.

SPACE COMPLEXITY:

O(1)

------------------------------------------------------------
OPTIMAL APPROACH:

MONOTONIC STACK + CONTRIBUTION TECHNIQUE

OBSERVATION:

Instead of calculating the range of every subarray,
calculate:

Sum of all subarray maximums -
Sum of all subarray minimums.

Answer = SumMax - SumMin.

INTUITION:

Consider an element nums[i].

We calculate how many subarrays have nums[i] as
their minimum and how many have it as their maximum.

For minimum contribution:

Previous Smaller Element (PSE)
Next Smaller Element (NSE)

For maximum contribution:

Previous Greater Element (PGE)
Next Greater Element (NGE)

If an element is the minimum of:

left choices = i - PSE[i]
right choices = NSE[i] - i

Number of subarrays =
left choices * right choices

Minimum contribution =
nums[i] * left choices * right choices

Similarly, maximum contribution =
nums[i] * left choices * right choices

Finally:

Answer = SumMax - SumMin.

IMPORTANT DUPLICATE HANDLING:

To avoid counting subarrays more than once:

For minimum:
- Previous strictly smaller: pop >= current.
- Next smaller or equal: pop > current.

For maximum:
- Previous strictly greater: pop <= current.
- Next greater or equal: pop < current.

This asymmetric comparison handles duplicates correctly.

------------------------------------------------------------
PSEUDO CODE:

Find PSE using monotonic increasing stack.

Find NSE using monotonic increasing stack.

Find PGE using monotonic decreasing stack.

Find NGE using monotonic decreasing stack.

sumMin = 0
sumMax = 0

for i = 0 to n-1:

    leftMin = i - PSE[i]
    rightMin = NSE[i] - i

    leftMax = i - PGE[i]
    rightMax = NGE[i] - i

    sumMin += nums[i] * leftMin * rightMin

    sumMax += nums[i] * leftMax * rightMax

return sumMax - sumMin

------------------------------------------------------------
COMPLETE OPTIMAL CODE:

    long long subArrayRanges(vector<int>& nums) {

        int n = nums.size();

        vector<int> nse(n), pse(n), nge(n), pge(n);
        stack<int> st;

        // Previous Smaller
        for (int i = 0; i < n; i++) {

            while (!st.empty() &&
                   nums[st.top()] >= nums[i]) {
                st.pop();
            }

            pse[i] = st.empty() ? -1 : st.top();
            st.push(i);
        }

        while (!st.empty()) st.pop();

        // Next Smaller or Equal
        for (int i = n-1; i >= 0; i--) {

            while (!st.empty() &&
                   nums[st.top()] > nums[i]) {
                st.pop();
            }

            nse[i] = st.empty() ? n : st.top();
            st.push(i);
        }

        while (!st.empty()) st.pop();

        // Previous Greater
        for (int i = 0; i < n; i++) {

            while (!st.empty() &&
                   nums[st.top()] <= nums[i]) {
                st.pop();
            }

            pge[i] = st.empty() ? -1 : st.top();
            st.push(i);
        }

        while (!st.empty()) st.pop();

        // Next Greater or Equal
        for (int i = n-1; i >= 0; i--) {

            while (!st.empty() &&
                   nums[st.top()] < nums[i]) {
                st.pop();
            }

            nge[i] = st.empty() ? n : st.top();
            st.push(i);
        }

        long long sumMin = 0;
        long long sumMax = 0;

        for (int i = 0; i < n; i++) {

            long long leftMin = i - pse[i];
            long long rightMin = nse[i] - i;

            long long leftMax = i - pge[i];
            long long rightMax = nge[i] - i;

            sumMin += (long long)nums[i] *
                      leftMin * rightMin;

            sumMax += (long long)nums[i] *
                      leftMax * rightMax;
        }

        return sumMax - sumMin;
    }

TIME COMPLEXITY:

O(n)

- PSE calculation: O(n)
- NSE calculation: O(n)
- PGE calculation: O(n)
- NGE calculation: O(n)
- Contribution calculation: O(n)

Every element is pushed and popped at most once
per stack traversal.

SPACE COMPLEXITY:

O(n)

Four boundary arrays and one monotonic stack.

------------------------------------------------------------
DRY RUN WITH EXAMPLE:

nums = [1, 2, 3]

For minimum contributions:

Element = 1
PSE = -1, NSE = 3
Left = 1, Right = 3
Contribution = 1 * 1 * 3 = 3

Element = 2
PSE = 0, NSE = 3
Left = 1, Right = 2
Contribution = 2 * 1 * 2 = 4

Element = 3
PSE = 1, NSE = 3
Left = 1, Right = 1
Contribution = 3 * 1 * 1 = 3

SumMin = 3 + 4 + 3 = 10

For maximum contributions:

Element = 1
PGE = -1, NGE = 1
Left = 1, Right = 1
Contribution = 1

Element = 2
PGE = -1, NGE = 2
Left = 2, Right = 1
Contribution = 4

Element = 3
PGE = -1, NGE = 3
Left = 3, Right = 1
Contribution = 9

SumMax = 1 + 4 + 9 = 14

FINAL ANSWER:

SumMax - SumMin
= 14 - 10
= 4

------------------------------------------------------------
INTERVIEW NOTES:

PATTERN:

Monotonic Stack + Contribution Technique.

KEY OBSERVATION:

Sum of subarray ranges =
Sum of subarray maximums -
Sum of subarray minimums.

Instead of enumerating all subarrays, count how many
subarrays each element contributes to.

COMMON MISTAKES:

1. Using int instead of long long for the answer.

2. Incorrectly handling duplicate elements.

3. Mixing up previous and next boundary conditions.

4. Forgetting to clear the stack between traversals.

5. Using the wrong contribution formula.

6. Forgetting that boundary indices are:
   -1 for missing previous elements.
   n for missing next elements.

WHEN TO USE THIS APPROACH:

Use Monotonic Stack + Contribution Technique when:

- You need sum of subarray minimums or maximums.
- You need to find previous/next greater or smaller.
- Each element contributes to multiple subarrays.
- You want to optimize nested-loop subarray problems.

FINAL COMPLEXITY:

Time  : O(n)
Space : O(n)

============================================================
*/