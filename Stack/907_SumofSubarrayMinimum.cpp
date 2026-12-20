#include <bits/stdc++.h>
using namespace std;
class Solution
{
public:
    int sumSubarrayMins(vector<int> &arr)
    {
        int n = arr.size();
        const int MOD = 1e9 + 7;
        vector<int> nse(n), pse(n);
        stack<int> st;
        // Previous Smaller Element (strictly smaller)
        for (int i = 0; i < n; i++)
        {
            while (!st.empty() && arr[st.top()] >= arr[i])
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
            while (!st.empty() && arr[st.top()] > arr[i])
            {
                st.pop();
            }

            nse[i] = st.empty() ? n : st.top();
            st.push(i);
        }

        long long ans = 0;

        for (int i = 0; i < n; i++)
        {
            long long left = i - pse[i];
            long long right = nse[i] - i;

            ans = (ans + (long long)arr[i] * left * right) % MOD;
        }

        return ans;
    }
};

int main()
{
    Solution sol;

    vector<int> arr = {3, 1, 2, 4};

    cout << sol.sumSubarrayMins(arr) << endl;

    return 0;
}

/*
============================================================
       LEETCODE 907: SUM OF SUBARRAY MINIMUMS
============================================================

PROBLEM STATEMENT:

Given an array of integers arr, find the sum of the
minimum element of every non-empty contiguous subarray.

Return the answer modulo 10^9 + 7.

------------------------------------------------------------
EXAMPLE:

Input:
arr = [3,1,2,4]

Output:
17

Explanation:

Subarrays:

[3]       -> 3
[1]       -> 1
[2]       -> 2
[4]       -> 4
[3,1]     -> 1
[1,2]     -> 1
[2,4]     -> 2
[3,1,2]   -> 1
[1,2,4]   -> 1
[3,1,2,4] -> 1

Total = 17

------------------------------------------------------------
BRUTE FORCE APPROACH:

IDEA:

Generate every possible subarray.

Maintain the minimum element while extending each
subarray and add it to the answer.

PSEUDO CODE:

ans = 0

for i = 0 to n-1:

    mn = infinity

    for j = i to n-1:

        mn = min(mn, arr[j])

        ans += mn

return ans % MOD

COMPLETE BRUTE FORCE CODE:

    int sumSubarrayMins(vector<int>& arr) {

        int n = arr.size();
        long long ans = 0;
        const int MOD = 1e9 + 7;

        for (int i = 0; i < n; i++) {

            int mn = INT_MAX;

            for (int j = i; j < n; j++) {

                mn = min(mn, arr[j]);

                ans = (ans + mn) % MOD;
            }
        }

        return ans;
    }

TIME COMPLEXITY:

O(n^2)

SPACE COMPLEXITY:

O(1)

------------------------------------------------------------
OPTIMAL APPROACH:

MONOTONIC INCREASING STACK + CONTRIBUTION TECHNIQUE

OBSERVATION:

Instead of generating every subarray, calculate how many
subarrays consider each element as their minimum.

For every arr[i], find:

1. Previous Smaller Element (PSE)
2. Next Smaller Element (NSE)

INTUITION:

Suppose arr[i] is the minimum element.

Number of choices on the left:

left = i - PSE[i]

Number of choices on the right:

right = NSE[i] - i

Number of subarrays where arr[i] is minimum:

left * right

Contribution of arr[i]:

arr[i] * left * right

Final answer:

Sum of all contributions modulo 10^9 + 7.

DUPLICATE HANDLING:

Use asymmetric comparisons to avoid counting the same
subarray multiple times.

Previous Smaller:
Pop while arr[st.top()] >= arr[i].

Next Smaller:
Pop while arr[st.top()] > arr[i].

This assigns duplicate minimums consistently.

------------------------------------------------------------
PSEUDO CODE:

Calculate PSE:

for i = 0 to n-1:

    while stack not empty and arr[top] >= arr[i]:
        pop

    pse[i] = stack empty ? -1 : top

    push i

Calculate NSE:

for i = n-1 to 0:

    while stack not empty and arr[top] > arr[i]:
        pop

    nse[i] = stack empty ? n : top

    push i

Calculate contribution:

ans = 0

for i = 0 to n-1:

    left = i - pse[i]
    right = nse[i] - i

    ans += arr[i] * left * right

return ans % MOD

------------------------------------------------------------
COMPLETE OPTIMAL CODE:

    int sumSubarrayMins(vector<int>& arr) {

        int n = arr.size();
        const int MOD = 1e9 + 7;

        vector<int> pse(n), nse(n);
        stack<int> st;

        for (int i = 0; i < n; i++) {

            while (!st.empty() &&
                   arr[st.top()] >= arr[i]) {
                st.pop();
            }

            pse[i] = st.empty() ? -1 : st.top();

            st.push(i);
        }

        while (!st.empty()) st.pop();

        for (int i = n - 1; i >= 0; i--) {

            while (!st.empty() &&
                   arr[st.top()] > arr[i]) {
                st.pop();
            }

            nse[i] = st.empty() ? n : st.top();

            st.push(i);
        }

        long long ans = 0;

        for (int i = 0; i < n; i++) {

            long long left = i - pse[i];
            long long right = nse[i] - i;

            ans = (ans +
                  (long long)arr[i] * left * right) % MOD;
        }

        return ans;
    }

TIME COMPLEXITY:

O(n)

- PSE calculation: O(n)
- NSE calculation: O(n)
- Contribution calculation: O(n)

SPACE COMPLEXITY:

O(n)

For two boundary arrays and the stack.

------------------------------------------------------------
DRY RUN:

arr = [3,1,2,4]

PSE:

[-1, -1, 1, 2]

NSE:

[1, 4, 4, 4]

Contribution calculation:

i = 0, arr[i] = 3

left = 0 - (-1) = 1
right = 1 - 0 = 1

Contribution = 3 * 1 * 1 = 3

i = 1, arr[i] = 1

left = 1 - (-1) = 2
right = 4 - 1 = 3

Contribution = 1 * 2 * 3 = 6

i = 2, arr[i] = 2

left = 2 - 1 = 1
right = 4 - 2 = 2

Contribution = 2 * 1 * 2 = 4

i = 3, arr[i] = 4

left = 3 - 2 = 1
right = 4 - 3 = 1

Contribution = 4 * 1 * 1 = 4

FINAL ANSWER:

3 + 6 + 4 + 4 = 17

------------------------------------------------------------
INTERVIEW NOTES:

PATTERN:

Monotonic Increasing Stack +
Previous/Next Smaller Element +
Contribution Technique.

KEY OBSERVATION:

Each element can be the minimum of multiple subarrays.

Count those subarrays instead of explicitly generating
them.

COMMON MISTAKES:

1. Forgetting modulo 10^9 + 7.

2. Using int for intermediate multiplication.

3. Incorrect duplicate handling.

4. Forgetting to clear the stack between traversals.

5. Using the wrong boundary comparison.

6. Forgetting that missing boundaries are:
   Previous = -1
   Next = n

WHEN TO USE THIS APPROACH:

Use this approach when:

- Finding the sum of minimums of all subarrays.
- Finding previous/next smaller elements.
- Each array element contributes to multiple subarrays.
- An O(n^2) subarray solution needs optimization.

FINAL COMPLEXITY:

Time  : O(n)
Space : O(n)

============================================================
*/