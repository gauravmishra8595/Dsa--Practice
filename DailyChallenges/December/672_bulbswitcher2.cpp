#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int flipLights(int n, int presses) {
        set<string> states;

        for (int mask = 0; mask < 16; mask++) {
            int cnt = __builtin_popcount(mask);

            if (cnt <= presses && (presses - cnt) % 2 == 0) {
                string s = "";

                for (int i = 1; i <= min(n, 6); i++) {
                    int bulb = 1;

                    if (mask & 1) bulb ^= 1;          // All bulbs
                    if ((mask & 2) && i % 2 == 0)
                        bulb ^= 1;                    // Even bulbs
                    if ((mask & 4) && i % 2 == 1)
                        bulb ^= 1;                    // Odd bulbs
                    if ((mask & 8) && (i - 1) % 3 == 0)
                        bulb ^= 1;                    // Every 3rd bulb

                    s += to_string(bulb);
                }

                states.insert(s);
            }
        }

        return states.size();
    }
};

int main() {
    Solution obj;

    cout << obj.flipLights(1, 1) << endl;  // 2
    cout << obj.flipLights(2, 1) << endl;  // 3
    cout << obj.flipLights(3, 1) << endl;  // 4
    cout << obj.flipLights(3, 2) << endl;  // 7

    return 0;
}

/*
============================================================
                LEETCODE 672: BULB SWITCHER II
============================================================

PROBLEM STATEMENT:

There are n bulbs, initially turned ON.

There are 4 buttons:

1. Button 1: Flip all bulbs.
2. Button 2: Flip bulbs at even positions.
3. Button 3: Flip bulbs at odd positions.
4. Button 4: Flip bulbs at positions 1, 4, 7, 10, ...

You must press exactly 'presses' buttons.

Find the number of different possible configurations
of the n bulbs after all button presses.

EXAMPLE:

Input:
n = 3, presses = 1

Output:
4

Explanation:

Initially: 111

Press button 1: 000
Press button 2: 101
Press button 3: 010
Press button 4: 011

Total distinct configurations = 4.


============================================================
BRUTE FORCE APPROACH
============================================================

IDEA:

Simulate every possible button press.

Use BFS to explore all configurations level by level.

Each configuration is represented as a binary string.

For every configuration, generate 4 new configurations
by applying the 4 available buttons.

Use unordered_set to avoid duplicate configurations.

After exactly 'presses' levels, count distinct states.


PSEUDO CODE:

1. Create initial state consisting of n ones.
2. Insert it into current set.
3. Repeat presses times:
      Create an empty next set.
      For every state:
          Apply button 1.
          Apply button 2.
          Apply button 3.
          Apply button 4.
          Insert resulting states into next set.
      Update current set = next set.
4. Return size of current set.


COMPLETE BRUTE FORCE CODE:

class Solution {
public:
    int flipLights(int n, int presses) {

        unordered_set<string> current;
        current.insert(string(n, '1'));

        for (int p = 0; p < presses; p++) {

            unordered_set<string> next;

            for (string s : current) {

                // Button 1: Flip all bulbs
                string a = s;
                for (int i = 0; i < n; i++)
                    a[i] = (a[i] == '1' ? '0' : '1');
                next.insert(a);

                // Button 2: Flip even bulbs
                string b = s;
                for (int i = 1; i < n; i += 2)
                    b[i] = (b[i] == '1' ? '0' : '1');
                next.insert(b);

                // Button 3: Flip odd bulbs
                string c = s;
                for (int i = 0; i < n; i += 2)
                    c[i] = (c[i] == '1' ? '0' : '1');
                next.insert(c);

                // Button 4: Flip every 3rd bulb
                string d = s;
                for (int i = 0; i < n; i += 3)
                    d[i] = (d[i] == '1' ? '0' : '1');
                next.insert(d);
            }

            current = next;
        }

        return current.size();
    }
};


TIME COMPLEXITY:

O(presses * 4 * 2^n * n)

There can be at most 2^n configurations.
Each configuration generates 4 transitions.
Each transition takes O(n) time.

SPACE COMPLEXITY:

O(2^n * n)

For storing distinct binary string configurations.


============================================================
OPTIMAL APPROACH
============================================================

OBSERVATION:

Every bulb's final state depends on the parity of presses
of the four buttons.

Pressing the same button twice cancels its effect.

Therefore, each button needs to be considered only:
0 times or 1 time.

There are only:

2^4 = 16 possible button combinations.

IMPORTANT KEY OBSERVATION:

For n >= 6, checking the first 6 bulbs is sufficient.

The bulb patterns repeat after every 6 positions because
the button operations depend on:

- Odd/even positions (period 2).
- Positions divisible by 3 (period 3).

LCM(2, 3) = 6.

For smaller n, check all n bulbs.


INTUITION:

Represent the four buttons using a 4-bit mask.

Bit 0 -> Button 1
Bit 1 -> Button 2
Bit 2 -> Button 3
Bit 3 -> Button 4

For every mask from 0 to 15:

1. Count the selected buttons using popcount().
2. Check whether selected presses are possible.
3. Generate the resulting bulb configuration.
4. Insert it into a set.
5. Return the number of unique configurations.

VALIDITY CONDITION:

Let cnt = number of selected buttons.

We need:

cnt <= presses

AND

(presses - cnt) % 2 == 0

WHY?

Every additional pair of presses can be performed by
pressing the same button twice.

Two identical presses cancel each other.

Thus, the total number of presses must have the same
parity as the number of selected buttons.


PSEUDO CODE:

1. Initialize an empty set of strings.
2. Iterate mask from 0 to 15.
3. Calculate cnt = popcount(mask).
4. If cnt > presses, skip.
5. If (presses - cnt) is odd, skip.
6. Generate the bulb configuration:
      Check positions from 1 to min(n, 6).
      Initially every bulb is ON.
      Apply selected button operations.
7. Insert configuration into the set.
8. Return set.size().


COMPLETE OPTIMAL CODE:

class Solution {
public:
    int flipLights(int n, int presses) {

        set<string> states;

        for (int mask = 0; mask < 16; mask++) {

            int cnt = __builtin_popcount(mask);

            if (cnt <= presses &&
                (presses - cnt) % 2 == 0) {

                string s = "";

                for (int i = 1; i <= min(n, 6); i++) {

                    int bulb = 1;

                    if (mask & 1)
                        bulb ^= 1;

                    if ((mask & 2) && i % 2 == 0)
                        bulb ^= 1;

                    if ((mask & 4) && i % 2 == 1)
                        bulb ^= 1;

                    if ((mask & 8) && (i - 1) % 3 == 0)
                        bulb ^= 1;

                    s += to_string(bulb);
                }

                states.insert(s);
            }
        }

        return states.size();
    }
};


TIME COMPLEXITY:

O(16 * 6)

= O(1)

There are only 16 masks.
For every valid mask, at most 6 bulbs are checked.

SPACE COMPLEXITY:

O(16 * 6)

= O(1)

At most 16 configurations of length 6 are stored.

OVERALL:

Time Complexity: O(1)
Space Complexity: O(1)


============================================================
DRY RUN WITH EXAMPLE
============================================================

Input:
n = 3
presses = 2

Initially:
111

We consider all valid button combinations.

Since presses = 2:

cnt <= 2
(2 - cnt) % 2 == 0

Therefore, valid combinations have:

cnt = 0 or cnt = 2.

VALID CONFIGURATIONS:

1. No button selected:
   111

2. Button 1 + Button 2:
   010

3. Button 1 + Button 3:
   101

4. Button 1 + Button 4:
   100

5. Button 2 + Button 3:
   000

6. Button 2 + Button 4:
   110

7. Button 3 + Button 4:
   011

Distinct configurations:

111
010
101
100
000
110
011

Total = 7

Output:
7


============================================================
INTERVIEW NOTES
============================================================

PATTERN:

Bitmasking + State Enumeration + Mathematical Observation.

KEY OBSERVATION:

1. Every button is either pressed an odd or even number
   of times.
2. Pressing the same button twice cancels its effect.
3. Only 16 button combinations exist.
4. First 6 bulbs are sufficient because the pattern
   repeats after LCM(2, 3) = 6.
5. Exact press count is handled using the parity condition.

COMMON MISTAKES:

1. Checking all n bulbs instead of only min(n, 6).
2. Forgetting that exactly presses operations are required.
3. Checking only cnt <= presses and ignoring parity.
4. Counting duplicate configurations multiple times.
5. Confusing 1-based bulb positions with 0-based string
   indices.
6. Forgetting that every third bulb means positions
   1, 4, 7, 10, ...

WHEN TO USE THIS APPROACH:

Use bitmasking and state enumeration when:

1. The number of operations is very small.
2. Each operation has only two relevant states:
   selected or not selected.
3. Repeated operations cancel each other.
4. The final state depends only on operation parity.
5. Periodicity allows a large input to be reduced
   to a small fixed number of positions.

FINAL TAKEAWAY:

Instead of simulating an enormous number of button presses,
reduce the problem to 16 possible combinations.

Bitmasking + Parity + Periodicity = O(1) Solution.

============================================================
*/
