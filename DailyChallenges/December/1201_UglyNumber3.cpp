#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    using ll = long long;

    ll lcmSafe(ll a, ll b)
    {
        return (a / gcd(a, b)) * b;
    }

    ll countUgly(ll x, ll a, ll b, ll c,
                 ll ab, ll bc, ll ac, ll abc)
    {

        return x / a + x / b + x / c - x / ab - x / bc - x / ac + x / abc;
    }

    int nthUglyNumber(int n, int a, int b, int c)
    {
        ll ab = lcmSafe(a, b);
        ll bc = lcmSafe(b, c);
        ll ac = lcmSafe(a, c);
        ll abc = lcmSafe(ab, c);

        ll low = 1, high = 2e9;

        while (low < high)
        {
            ll mid = low + (high - low) / 2;

            if (countUgly(mid, a, b, c,
                          ab, bc, ac, abc) >= n)
            {
                high = mid;
            }
            else
            {
                low = mid + 1;
            }
        }

        return (int)low;
    }
};

int main()
{
    Solution sol;

    int n = 3;
    int a = 2, b = 3, c = 5;

    cout << sol.nthUglyNumber(n, a, b, c) << endl;

    return 0;
}

/*

============================================================
                LEETCODE 1201 - UGLY NUMBER III
============================================================

PROBLEM STATEMENT:

Given four integers n, a, b, c, return the nth positive
integer that is divisible by at least one of a, b, or c.

An integer is called ugly if it is divisible by a, b, or c.

------------------------------------------------------------
EXAMPLE:
------------------------------------------------------------

Input:
n = 3, a = 2, b = 3, c = 5

Output:
4

Explanation:

Positive integers divisible by 2, 3, or 5:

2, 3, 4, 5, 6, 8, 9, 10, ...

The 3rd ugly number is 4.

============================================================
BRUTE FORCE APPROACH
============================================================

1. IDEA:

Start checking every positive integer from 1.

If a number is divisible by a, b, or c, increment
the counter.

When the counter reaches n, return that number.

2. PSEUDO CODE:

count = 0

for i = 1 to infinity:

    if i % a == 0 OR i % b == 0 OR i % c == 0:

        count++

    if count == n:
        return i

3. COMPLETE BRUTE FORCE CODE:

class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {

        int count = 0;

        for (int i = 1; ; i++) {

            if (i % a == 0 ||
                i % b == 0 ||
                i % c == 0) {

                count++;
            }

            if (count == n)
                return i;
        }
    }
};

4. TIME COMPLEXITY:

O(Answer)

We check every integer until the nth valid number.

5. SPACE COMPLEXITY:

O(1)

============================================================
OPTIMAL APPROACH
============================================================

1. OBSERVATION:

We need the nth number divisible by at least one of
a, b, or c.

Instead of generating every number, we can count how
many valid numbers exist up to a given number x.

This allows us to apply Binary Search on Answer.

2. INTUITION:

For a given x:

Numbers divisible by a = x / a

Numbers divisible by b = x / b

Numbers divisible by c = x / c

Using simple addition causes duplicate counting.

We use the INCLUSION-EXCLUSION PRINCIPLE.

Count(x) =

    x/a + x/b + x/c
    - x/LCM(a,b)
    - x/LCM(b,c)
    - x/LCM(a,c)
    + x/LCM(a,b,c)

Why?

- Add all individual multiples.
- Subtract pairwise common multiples.
- Add triple common multiples back.

Now binary search for the smallest x such that:

Count(x) >= n

If Count(mid) >= n:
    Answer might be smaller.
    high = mid

Otherwise:
    Answer must be larger.
    low = mid + 1

3. PSEUDO CODE:

Calculate:

ab = LCM(a, b)
bc = LCM(b, c)
ac = LCM(a, c)
abc = LCM(ab, c)

low = 1
high = 2 * 10^9

while low < high:

    mid = low + (high - low) / 2

    count = mid/a + mid/b + mid/c
            - mid/ab - mid/bc - mid/ac
            + mid/abc

    if count >= n:
        high = mid
    else:
        low = mid + 1

return low

4. COMPLETE OPTIMAL CODE:

class Solution {
public:
    using ll = long long;

    ll lcmSafe(ll a, ll b) {
        return (a / gcd(a, b)) * b;
    }

    ll countUgly(ll x, ll a, ll b, ll c,
                 ll ab, ll bc, ll ac, ll abc) {

        return x / a + x / b + x / c
             - x / ab - x / bc - x / ac
             + x / abc;
    }

    int nthUglyNumber(int n, int a, int b, int c) {

        ll ab = lcmSafe(a, b);
        ll bc = lcmSafe(b, c);
        ll ac = lcmSafe(a, c);
        ll abc = lcmSafe(ab, c);

        ll low = 1, high = 2e9;

        while (low < high) {

            ll mid = low + (high - low) / 2;

            if (countUgly(mid, a, b, c,
                          ab, bc, ac, abc) >= n) {

                high = mid;
            }
            else {
                low = mid + 1;
            }
        }

        return (int)low;
    }
};

5. TIME COMPLEXITY:

O(log(2 * 10^9))

Each binary search iteration performs constant
number of arithmetic operations.

6. SPACE COMPLEXITY:

O(1)

Only a fixed number of variables are used.

============================================================
DRY RUN WITH EXAMPLE
============================================================

Input:

n = 3
a = 2, b = 3, c = 5

Calculate LCM:

ab  = LCM(2, 3) = 6
bc  = LCM(3, 5) = 15
ac  = LCM(2, 5) = 10
abc = LCM(6, 5) = 30

Counting formula:

Count(x) = x/2 + x/3 + x/5
           - x/6 - x/15 - x/10
           + x/30

Binary Search:

low = 1
high = 2000000000

Consider x = 4:

Count(4) = 4/2 + 4/3 + 4/5
           - 4/6 - 4/15 - 4/10
           + 4/30

         = 2 + 1 + 0 - 0 - 0 - 0 + 0

         = 3

Since Count(4) >= 3:

high = 4

Consider x = 2:

Count(2) = 2/2 + 2/3 + 2/5
           - 2/6 - 2/15 - 2/10
           + 2/30

         = 1

Since Count(2) < 3:

low = 3

Consider x = 3:

Count(3) = 3/2 + 3/3 + 3/5
           - 3/6 - 3/15 - 3/10
           + 3/30

         = 1 + 1 + 0 - 0 - 0 - 0 + 0

         = 2

Since Count(3) < 3:

low = 4

Now:

low = high = 4

Answer = 4

============================================================
INTERVIEW NOTES
============================================================

1. PATTERN:

Binary Search on Answer
+
Inclusion-Exclusion Principle
+
LCM / GCD

2. KEY OBSERVATION:

Whenever we need the nth number satisfying a divisibility
condition, think about counting valid numbers up to x.

If counting is possible in O(1), binary search may
give an efficient solution.

3. COMMON MISTAKES:

- Forgetting to subtract pairwise LCM intersections.
- Forgetting to add the triple LCM intersection.
- Using normal int for intermediate LCM calculations.
- Using if instead of correctly handling all intersections.
- Updating binary search boundaries incorrectly.
- Using an unnecessarily large or insufficient search range.

4. WHEN TO USE THIS APPROACH:

Use Binary Search on Answer when:

- The answer lies in a monotonic search space.
- You can efficiently check whether a candidate answer
  is valid.
- You need the minimum value satisfying a condition.

Use Inclusion-Exclusion when:

- Counting elements belonging to multiple sets.
- Duplicate counting occurs due to overlapping conditions.
- Divisibility and common multiples are involved.

============================================================
FINAL REVISION:
============================================================

BRUTE FORCE:
Generate every number and check divisibility.

OPTIMAL:
Binary Search + Inclusion-Exclusion + LCM.

TIME:
O(log(2 * 10^9))

SPACE:
O(1)

============================================================

*/
