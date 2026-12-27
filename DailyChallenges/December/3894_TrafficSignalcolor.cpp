#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    string trafficSignal(int timer) {

        if (timer == 0)
            return "Green";

        if (timer == 30)
            return "Orange";

        if (timer > 30 && timer <= 90)
            return "Red";

        return "Invalid";
    }
};

int main() {
    Solution obj;

    cout << obj.trafficSignal(60) << endl;   // Red
    cout << obj.trafficSignal(5) << endl;    // Invalid
    cout << obj.trafficSignal(0) << endl;    // Green
    cout << obj.trafficSignal(30) << endl;   // Orange
    cout << obj.trafficSignal(90) << endl;   // Red
    cout << obj.trafficSignal(91) << endl;   // Invalid

    return 0;
}

/*
============================================================
             LEETCODE 3894: TRAFFIC SIGNAL COLOR
============================================================

PROBLEM STATEMENT:

You are given an integer timer representing the remaining
time in seconds on a traffic signal.

Rules:

1. If timer == 0, return "Green".
2. If timer == 30, return "Orange".
3. If 30 < timer <= 90, return "Red".
4. Otherwise, return "Invalid".

EXAMPLE:

Input:
timer = 60

Output:
"Red"

Explanation:
60 > 30 and 60 <= 90.

Therefore, the signal is Red.


============================================================
BRUTE FORCE APPROACH
============================================================

IDEA:

Check every possible timer value from 0 to 1000 and
compare it with the given timer.

If a matching value is found, determine its corresponding
signal color.

This approach is unnecessary because the conditions
can be checked directly.

PSEUDO CODE:

1. Traverse values from 0 to 1000.
2. If current value equals timer:
      Check signal conditions.
3. Return corresponding color.
4. If no condition matches, return "Invalid".

COMPLETE BRUTE FORCE CODE:

class Solution {
public:
    string trafficSignal(int timer) {

        for (int i = 0; i <= 1000; i++) {

            if (i == timer) {

                if (i == 0)
                    return "Green";

                else if (i == 30)
                    return "Orange";

                else if (i > 30 && i <= 90)
                    return "Red";

                else
                    return "Invalid";
            }
        }

        return "Invalid";
    }
};

TIME COMPLEXITY:

O(1000) = O(1)

SPACE COMPLEXITY:

O(1)


============================================================
OPTIMAL APPROACH
============================================================

OBSERVATION:

The problem provides only three valid conditions.

There is no need for loops or additional data structures.

We can directly check the given timer using if-else
conditions.

INTUITION:

Check the exact values first:

timer == 0  -> Green
timer == 30 -> Orange

Then check the valid range:

30 < timer <= 90 -> Red

If none of these conditions match:

Return Invalid.

PSEUDO CODE:

1. If timer == 0:
      Return "Green".

2. If timer == 30:
      Return "Orange".

3. If timer > 30 AND timer <= 90:
      Return "Red".

4. Otherwise:
      Return "Invalid".


COMPLETE OPTIMAL CODE:

class Solution {
public:
    string trafficSignal(int timer) {

        if (timer == 0)
            return "Green";

        if (timer == 30)
            return "Orange";

        if (timer > 30 && timer <= 90)
            return "Red";

        return "Invalid";
    }
};

TIME COMPLEXITY:

O(1)

Only a fixed number of conditional comparisons.

SPACE COMPLEXITY:

O(1)

No extra data structures are used.


============================================================
DRY RUN WITH EXAMPLE
============================================================

Input:
timer = 60

STEP 1:

Check:
timer == 0

60 == 0 -> FALSE

STEP 2:

Check:
timer == 30

60 == 30 -> FALSE

STEP 3:

Check:
timer > 30 && timer <= 90

60 > 30  -> TRUE
60 <= 90 -> TRUE

Both conditions are TRUE.

Therefore:
Return "Red".

OUTPUT:
Red


============================================================
EDGE CASES
============================================================

timer = 0  -> Green
timer = 1  -> Invalid
timer = 29 -> Invalid
timer = 30 -> Orange
timer = 31 -> Red
timer = 90 -> Red
timer = 91 -> Invalid
timer = 1000 -> Invalid


============================================================
INTERVIEW NOTES
============================================================

PATTERN:

Conditional Statements + Range Checking + Simulation.

KEY OBSERVATION:

Only three conditions determine the answer.

A direct if-else implementation is sufficient.

COMMON MISTAKES:

1. Using timer >= 30 instead of timer > 30.
2. Forgetting that 30 returns Orange.
3. Using timer < 90 instead of timer <= 90.
4. Forgetting the Invalid condition.
5. Returning incorrect capitalization in strings.

WHEN TO USE THIS APPROACH:

Use direct conditional checking when:

1. Input follows clearly defined rules.
2. Only a few ranges or exact values matter.
3. No iteration or data structure is required.
4. The answer can be determined using comparisons.

FINAL TAKEAWAY:

Exact Match + Range Checking + Default Case.

Time Complexity: O(1)
Space Complexity: O(1)

============================================================
*/
