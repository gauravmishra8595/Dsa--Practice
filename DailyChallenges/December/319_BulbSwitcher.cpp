#include <bits/stdc++.h>
using namespace std;
class Solution
{
public:
    int bulbSwitch(int n)
    {
        return sqrt(n);
    }
};

int main()
{
    Solution sol;

    int n = 10;

    cout << sol.bulbSwitch(n) << endl;

    return 0;
}

/*
============================================================
                LEETCODE 319 - BULB SWITCHER
============================================================

PROBLEM STATEMENT:
------------------
There are n bulbs that are initially OFF.

You make n rounds:
- In round 1, toggle every bulb.
- In round 2, toggle every 2nd bulb.
- In round 3, toggle every 3rd bulb.
- Continue until round n, toggling every nth bulb.

Return the number of bulbs that are ON after n rounds.

------------------------------------------------------------
EXAMPLE:
------------------------------------------------------------

Input:
n = 10

Output:
3

Explanation:
Bulbs at positions 1, 4, and 9 remain ON.

------------------------------------------------------------
BRUTE FORCE APPROACH:
------------------------------------------------------------

1. IDEA:
--------
Simulate all n rounds.

For every round i:
    Toggle every bulb whose position is divisible by i.

Finally, count the bulbs that are ON.

2. PSEUDO CODE:
---------------
Create an array of n bulbs initialized to OFF.

For i = 1 to n:
    For j = i to n, increment j by i:
        Toggle bulb[j].

Count all bulbs that are ON.

Return the count.

3. COMPLETE BRUTE FORCE CODE:
------------------------------

    class Solution {
    public:
        int bulbSwitch(int n) {
            vector<bool> bulbs(n + 1, false);

            for (int i = 1; i <= n; i++) {
                for (int j = i; j <= n; j += i) {
                    bulbs[j] = !bulbs[j];
                }
            }

            int count = 0;

            for (int i = 1; i <= n; i++) {
                if (bulbs[i]) {
                    count++;
                }
            }

            return count;
        }
    };

4. TIME COMPLEXITY:
-------------------
O(n log n)

Each bulb gets toggled once for every divisor.

5. SPACE COMPLEXITY:
--------------------
O(n)

Extra boolean array of size n.

------------------------------------------------------------
OPTIMAL APPROACH:
------------------------------------------------------------

1. OBSERVATION:
---------------
A bulb at position k is toggled once for every divisor of k.

For example:

Position 6:
Divisors = 1, 2, 3, 6
Total toggles = 4 (Even)
Final state = OFF

Position 9:
Divisors = 1, 3, 9
Total toggles = 3 (Odd)
Final state = ON

A bulb remains ON only when it has an ODD number
of divisors.

Normally, divisors occur in pairs:

For 12:
(1,12), (2,6), (3,4)

Therefore, the number of divisors is even.

However, perfect squares have one unpaired divisor.

For 9:
(1,9), (3,3)

The divisor 3 is paired with itself.

Hence, perfect squares have an odd number of divisors.

2. INTUITION:
-------------
Only perfect square positions remain ON.

Perfect squares up to n are:

1, 4, 9, 16, 25, ...

We need to count how many perfect squares are
less than or equal to n.

The count is:

floor(sqrt(n))

Therefore, the answer is sqrt(n).

3. PSEUDO CODE:
---------------
function bulbSwitch(n):
    return floor(sqrt(n))

4. COMPLETE OPTIMAL CODE:
-------------------------

    class Solution {
    public:
        int bulbSwitch(int n) {
            return sqrt(n);
        }
    };

5. TIME COMPLEXITY:
-------------------
O(1)

Square root calculation takes constant time
for the fixed-width integer constraints.

6. SPACE COMPLEXITY:
--------------------
O(1)

No extra data structure is used.

------------------------------------------------------------
DRY RUN:
------------------------------------------------------------

Input:
n = 10

Perfect square positions:

1  -> ON
4  -> ON
9  -> ON

Other positions:

2, 3, 5, 6, 7, 8, 10 -> OFF

Number of bulbs ON = 3

Calculation:

floor(sqrt(10))
= floor(3.162...)
= 3

Output:
3

------------------------------------------------------------
INTERVIEW NOTES:
------------------------------------------------------------

1. PATTERN:
-----------
Mathematical Observation / Number Theory

2. KEY OBSERVATION:
-------------------
A number has an odd number of divisors if and only
if it is a perfect square.

Only perfect square numbered bulbs remain ON.

Answer = floor(sqrt(n))

3. COMMON MISTAKES:
-------------------
- Simulating all rounds unnecessarily.
- Assuming every bulb is toggled only once.
- Forgetting that perfect squares have an odd
  number of divisors.
- Returning sqrt(n) without considering the
  integer floor.
- Using O(n) space when a mathematical solution
  exists.

4. WHEN TO USE THIS APPROACH:
-----------------------------
Use this approach when:
- A problem involves toggling based on divisors.
- Elements are affected by their factors.
- You need to identify numbers with odd divisor
  counts.
- Perfect squares appear in a divisor-counting
  problem.

============================================================
FINAL FORMULA:

              ANSWER = floor(sqrt(n))

============================================================
*/