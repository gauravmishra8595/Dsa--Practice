#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        vector<int> state(101, 0);

        for (int x : bulbs) {
            state[x] ^= 1;
        }

        vector<int> ans;

        for (int i = 1; i <= 100; i++) {
            if (state[i] == 1) {
                ans.push_back(i);
            }
        }

        return ans;
    }
};

int main() {
    Solution obj;

    vector<int> bulbs1 = {10, 30, 20, 10};
    vector<int> bulbs2 = {100, 100};
    vector<int> bulbs3 = {5, 5, 5};

    vector<int> ans1 = obj.toggleLightBulbs(bulbs1);
    vector<int> ans2 = obj.toggleLightBulbs(bulbs2);
    vector<int> ans3 = obj.toggleLightBulbs(bulbs3);

    for (int x : ans1) cout << x << " ";
    cout << endl;

    for (int x : ans2) cout << x << " ";
    cout << endl;

    for (int x : ans3) cout << x << " ";
    cout << endl;

    return 0;
}

/*
============================================================
           LEETCODE 3842: TOGGLE LIGHT BULBS
============================================================

PROBLEM STATEMENT:

There are 100 bulbs numbered from 1 to 100.
Initially, all bulbs are OFF.

Given an array bulbs, each element represents a bulb
that must be toggled.

If the bulb is OFF, turn it ON.
If the bulb is ON, turn it OFF.

Return all bulbs that remain ON in ascending order.

EXAMPLE:

Input:
bulbs = [10, 30, 20, 10]

Output:
[20, 30]

Explanation:

10 -> ON
30 -> ON
20 -> ON
10 -> OFF

Remaining ON bulbs = [20, 30]


============================================================
BRUTE FORCE APPROACH
============================================================

IDEA:

Maintain an array representing the state of all 100 bulbs.

For every element, toggle its corresponding bulb.

0 means OFF.
1 means ON.

Finally, traverse the array and collect all ON bulbs.

PSEUDO CODE:

1. Create state array of size 101 initialized with 0.
2. Traverse bulbs.
3. If state[x] == 0, make it 1.
4. Otherwise, make it 0.
5. Traverse indices 1 to 100.
6. Add indices having state 1 to answer.
7. Return answer.

COMPLETE BRUTE FORCE CODE:

class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {

        vector<int> state(101, 0);

        for (int x : bulbs) {

            if (state[x] == 0)
                state[x] = 1;
            else
                state[x] = 0;
        }

        vector<int> ans;

        for (int i = 1; i <= 100; i++) {
            if (state[i] == 1)
                ans.push_back(i);
        }

        return ans;
    }
};

TIME COMPLEXITY:

O(n + 100) = O(n)

SPACE COMPLEXITY:

O(100) = O(1)

============================================================
OPTIMAL APPROACH
============================================================

OBSERVATION:

Every occurrence toggles the bulb.

If a bulb appears:
- Odd number of times -> ON
- Even number of times -> OFF

XOR has exactly this property:

0 ^ 1 = 1
1 ^ 1 = 0

Therefore, state[x] ^= 1 toggles the bulb.

INTUITION:

Initially all bulbs are OFF (0).

For every bulb number x:

state[x] ^= 1;

This automatically switches:
0 -> 1
1 -> 0

After processing the complete array, traverse from
1 to 100.

All indices having state[i] == 1 are the final ON bulbs.

Since traversal is in increasing order, the answer
is automatically sorted.

PSEUDO CODE:

1. Initialize state[101] with zeros.
2. For every x in bulbs:
      state[x] ^= 1
3. Create empty answer vector.
4. For i from 1 to 100:
      If state[i] == 1:
          Add i to answer.
5. Return answer.

COMPLETE OPTIMAL CODE:

class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {

        vector<int> state(101, 0);

        for (int x : bulbs) {
            state[x] ^= 1;
        }

        vector<int> ans;

        for (int i = 1; i <= 100; i++) {
            if (state[i] == 1)
                ans.push_back(i);
        }

        return ans;
    }
};

TIME COMPLEXITY:

O(n + 100) = O(n)

- Processing bulbs takes O(n).
- Traversing 100 bulbs takes O(100).

SPACE COMPLEXITY:

O(100) = O(1)

State array has fixed size 101.

============================================================
DRY RUN WITH EXAMPLE
============================================================

Input:
bulbs = [10, 30, 20, 10]

Initially:
All bulbs OFF.

Step 1:
x = 10
state[10] = 0 ^ 1 = 1
Bulb 10 ON

Step 2:
x = 30
state[30] = 0 ^ 1 = 1
Bulb 30 ON

Step 3:
x = 20
state[20] = 0 ^ 1 = 1
Bulb 20 ON

Step 4:
x = 10
state[10] = 1 ^ 1 = 0
Bulb 10 OFF

FINAL STATE:

Bulb 10 -> 0 (OFF)
Bulb 20 -> 1 (ON)
Bulb 30 -> 1 (ON)

Answer:
[20, 30]

============================================================
INTERVIEW NOTES
============================================================

PATTERN:

Array + Simulation + XOR + Frequency Parity.

KEY OBSERVATION:

A bulb remains ON only if it is toggled an odd number
of times.

XOR efficiently maintains odd/even occurrence parity.

COMMON MISTAKES:

1. Initializing all bulbs with 1 instead of 0.
2. Forgetting that bulbs are numbered from 1 to 100.
3. Returning bulbs in input order instead of sorted order.
4. Using state[x] = 1 instead of toggling with XOR.
5. Traversing from 0 instead of 1.
6. Forgetting that repeated occurrences cancel in pairs.

WHEN TO USE THIS APPROACH:

Use XOR when:
1. Elements occur multiple times.
2. Only odd/even occurrence matters.
3. Repeated operations cancel each other.
4. You need to maintain binary toggle states.

RELATED CONCEPTS:

- XOR
- Frequency Counting
- Hash Table
- Array Simulation
- Parity

FINAL TAKEAWAY:

state[x] ^= 1;

One line performs the complete toggle operation.

Odd occurrences -> ON
Even occurrences -> OFF

============================================================
*/
