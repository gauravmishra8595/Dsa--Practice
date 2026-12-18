#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    typedef long long ll;

    int n;
    vector<ll> prefixNums, prefixCost;
    vector<ll> dp;

    ll solve(int l)
    {

        if (l == n)
            return 0;

        if (dp[l] != -1)
            return dp[l];

        ll best = LLONG_MAX;

        ll costBeforeStart = prefixCost[l];

        ll remainingCostSum = prefixCost[n] - costBeforeStart;

        for (int r = l; r < n; r++)
        {

            ll subarrayCostSum = prefixCost[r + 1] - costBeforeStart;

            ll currCost =
                (prefixNums[r + 1] * subarrayCostSum) +
                (1LL * kValue * remainingCostSum);

            best = min(best, currCost + solve(r + 1));
        }

        return dp[l] = best;
    }

    int kValue;

    long long minimumCost(vector<int> &nums, vector<int> &cost, int k)
    {

        n = nums.size();
        kValue = k;

        prefixNums.assign(n + 1, 0);
        prefixCost.assign(n + 1, 0);

        for (int i = 0; i < n; i++)
        {
            prefixNums[i + 1] = prefixNums[i] + nums[i];
            prefixCost[i + 1] = prefixCost[i] + cost[i];
        }

        dp.assign(n, -1);

        return solve(0);
    }
};

int main()
{

    Solution sol;

    vector<int> nums = {3, 1, 4};
    vector<int> cost = {4, 6, 6};

    int k = 1;

    cout << sol.minimumCost(nums, cost, k) << endl;

    return 0;
}

/*
====================================================================
       LEETCODE 3500 - MINIMUM COST TO DIVIDE ARRAY INTO SUBARRAYS
====================================================================

PROBLEM STATEMENT:

Given two arrays nums and cost of equal length and an integer k.

We have to divide nums into multiple contiguous, non-empty subarrays.

The cost of the ith subarray nums[l...r] is:

    (prefixSumNums[r] + k * i) * subarrayCostSum

Where:
    i = 1 for first subarray
    i = 2 for second subarray
    i = 3 for third subarray

Return the minimum possible total cost.

--------------------------------------------------------------------
EXAMPLE:
--------------------------------------------------------------------

Input:

nums = [3, 1, 4]
cost = [4, 6, 6]
k = 1

Output:

110

Explanation:

Optimal partition:

Subarray 1 = [3, 1]
Subarray 2 = [4]

Cost of first subarray:

    (3 + 1 + 1 * 1) * (4 + 6)
    = 5 * 10
    = 50

Cost of second subarray:

    (3 + 1 + 4 + 1 * 2) * 6
    = 10 * 6
    = 60

Total cost:

    50 + 60 = 110


====================================================================
BRUTE FORCE APPROACH:
====================================================================

1. IDEA:

Try every possible way of partitioning the array.

At every index, try making the current subarray end at every
possible position.

Maintain the current subarray number because the cost depends
on the order of the subarray.

For every partition:

    Current Cost =
    (prefixNums[r] + k * segmentNumber)
    * (prefixCost[r] - prefixCost[l])

Recursively calculate the remaining cost.

Return the minimum among all possible partitions.


2. PSEUDO CODE:

    solve(l, segmentNumber):

        if l == n:
            return 0

        ans = infinity

        for r from l to n-1:

            subarrayCost =
                (prefixNums[r+1] + k * segmentNumber)
                * (prefixCost[r+1] - prefixCost[l])

            ans = min(ans,
                subarrayCost + solve(r+1, segmentNumber+1))

        return ans


3. COMPLETE BRUTE FORCE CODE:

    long long bruteForce(
        int l,
        int segmentNumber,
        int n,
        int k,
        vector<long long>& prefixNums,
        vector<long long>& prefixCost
    ) {

        if (l == n) return 0;

        long long ans = LLONG_MAX;

        for (int r = l; r < n; r++) {

            long long subarrayCost =
                (prefixNums[r+1] + 1LL*k*segmentNumber) *
                (prefixCost[r+1] - prefixCost[l]);

            ans = min(ans,
                subarrayCost +
                bruteForce(
                    r+1,
                    segmentNumber+1,
                    n,
                    k,
                    prefixNums,
                    prefixCost
                )
            );
        }

        return ans;
    }


4. TIME COMPLEXITY:

    O(2^n)

There are exponentially many possible partitions.


5. SPACE COMPLEXITY:

    O(n)

Recursion stack in the worst case.


====================================================================
OPTIMAL APPROACH:
====================================================================

1. OBSERVATION:

The original cost of the ith subarray [l...r] is:

    (prefixNums[r+1] + k*i)
    * (prefixCost[r+1] - prefixCost[l])

Expanding:

    prefixNums[r+1] * subarrayCostSum
    +
    k*i * subarrayCostSum

The important observation is:

Instead of calculating k*i for every subarray, we can
distribute this extra cost differently.

Whenever a new subarray starts at index l, add:

    k * (totalCost - prefixCost[l])

Why does this work?

Suppose we have 3 subarrays.

An element belonging to the first subarray contributes
to the extra k term once.

An element belonging to the second subarray contributes
twice.

An element belonging to the third subarray contributes
three times.

By adding:

    k * suffixCostSum

whenever a new subarray starts, every element automatically
gets charged exactly k times its subarray number.


2. INTUITION:

Define:

    dp[l] = Minimum cost to divide the suffix starting
            from index l.

At index l, try every possible ending index r.

The current subarray is [l...r].

Its transformed cost is:

    currCost =
        prefixNums[r+1] * subarrayCostSum
        +
        k * remainingCostSum

Where:

    subarrayCostSum =
        prefixCost[r+1] - prefixCost[l]

    remainingCostSum =
        prefixCost[n] - prefixCost[l]

After selecting [l...r], the remaining problem starts
from r+1.

Therefore:

    dp[l] = min(
        currCost + dp[r+1]
    )

Base case:

    dp[n] = 0

We use memoization to avoid solving the same suffix again.


3. PSEUDO CODE:

    solve(l):

        if l == n:
            return 0

        if dp[l] != -1:
            return dp[l]

        best = infinity

        costBeforeStart = prefixCost[l]

        remainingCostSum =
            prefixCost[n] - costBeforeStart

        for r from l to n-1:

            subarrayCostSum =
                prefixCost[r+1] - costBeforeStart

            currCost =
                prefixNums[r+1] * subarrayCostSum
                + k * remainingCostSum

            best = min(
                best,
                currCost + solve(r+1)
            )

        return dp[l] = best


4. COMPLETE OPTIMAL CODE:

    class Solution {
    public:
        typedef long long ll;

        int n, kValue;
        vector<ll> prefixNums, prefixCost, dp;

        ll solve(int l) {

            if (l == n) return 0;

            if (dp[l] != -1) return dp[l];

            ll best = LLONG_MAX;

            ll costBeforeStart = prefixCost[l];

            ll remainingCostSum =
                prefixCost[n] - costBeforeStart;

            for (int r = l; r < n; r++) {

                ll subarrayCostSum =
                    prefixCost[r+1] - costBeforeStart;

                ll currCost =
                    prefixNums[r+1] * subarrayCostSum +
                    1LL * kValue * remainingCostSum;

                best = min(
                    best,
                    currCost + solve(r+1)
                );
            }

            return dp[l] = best;
        }

        long long minimumCost(
            vector<int>& nums,
            vector<int>& cost,
            int k
        ) {

            n = nums.size();
            kValue = k;

            prefixNums.assign(n+1, 0);
            prefixCost.assign(n+1, 0);

            for (int i = 0; i < n; i++) {

                prefixNums[i+1] =
                    prefixNums[i] + nums[i];

                prefixCost[i+1] =
                    prefixCost[i] + cost[i];
            }

            dp.assign(n, -1);

            return solve(0);
        }
    };


5. TIME COMPLEXITY:

    O(n^2)

There are n possible DP states.

For every state, we iterate over all possible ending
indices.

Total = O(n * n) = O(n^2)


6. SPACE COMPLEXITY:

    O(n)

    PrefixNums  = O(n)
    PrefixCost  = O(n)
    DP array     = O(n)
    Recursion    = O(n)

Overall auxiliary space = O(n)


====================================================================
DRY RUN:
====================================================================

Input:

    nums = [3, 1, 4]
    cost = [4, 6, 6]
    k = 1

Prefix sums:

    prefixNums = [0, 3, 4, 8]
    prefixCost = [0, 4, 10, 16]

Total cost sum = 16


STEP 1: solve(0)

    costBeforeStart = 0
    remainingCostSum = 16

Try r = 0:

    subarrayCostSum = 4

    currCost = (3 * 4) + (1 * 16)
             = 28

    Total = 28 + solve(1)


Try r = 1:

    subarrayCostSum = 10

    currCost = (4 * 10) + (1 * 16)
             = 56

    Total = 56 + solve(2)


Try r = 2:

    subarrayCostSum = 16

    currCost = (8 * 16) + (1 * 16)
             = 144

    Total = 144 + solve(3)


STEP 2: solve(2)

    costBeforeStart = 10
    remainingCostSum = 6

Only r = 2:

    subarrayCostSum = 6

    currCost = (8 * 6) + (1 * 6)
             = 54

    solve(3) = 0

Therefore:

    dp[2] = 54


STEP 3: solve(1)

    costBeforeStart = 4
    remainingCostSum = 12

Try r = 1:

    subarrayCostSum = 6

    currCost = (4 * 6) + (1 * 12)
             = 36

    Total = 36 + solve(2)
          = 36 + 54
          = 90


Try r = 2:

    subarrayCostSum = 12

    currCost = (8 * 12) + (1 * 12)
             = 108

    Total = 108


Therefore:

    dp[1] = 90


STEP 4: solve(0)

Compare:

    r = 0: 28 + 90  = 118

    r = 1: 56 + 54  = 110

    r = 2: 144      = 144

Minimum:

    dp[0] = 110


FINAL ANSWER:

    110


====================================================================
INTERVIEW NOTES:
====================================================================

1. PATTERN:

    Dynamic Programming
    + Partition DP
    + Prefix Sum
    + Memoization

2. KEY OBSERVATION:

    The k * segmentNumber term can be distributed
    across suffix cost sums.

    This removes the need to maintain the segment number
    as an additional DP state.

    Without this observation, we would need an additional
    dimension to track the number of subarrays.

3. COMMON MISTAKES:

    - Forgetting the base case l == n.
    - Using int instead of long long.
    - Forgetting that prefix sums are exclusive at index l.
    - Using prefixCost[r] instead of prefixCost[r+1].
    - Forgetting the k * remainingCostSum contribution.
    - Using the original segment number in the optimized
      recurrence.
    - Forgetting memoization.
    - Incorrectly calculating suffix cost sums.

4. WHEN TO USE THIS APPROACH:

    Use this pattern when:

    - An array must be partitioned into contiguous subarrays.
    - Every partition contributes some independent cost.
    - You need to minimize or maximize total partition cost.
    - Prefix sums can calculate segment costs in O(1).
    - A partition-count-dependent term can be redistributed
      across suffixes or prefixes.

    Remember:

        Partition DP:
            dp[l] = min over all r
                    (cost(l,r) + dp[r+1])

        Prefix Sum:
            sum(l,r) = prefix[r+1] - prefix[l]

        Memoization:
            Each starting index is solved only once.

====================================================================
                         END OF NOTES
====================================================================
*/