#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int m = s.size(), n = t.size();
        if (m > n) return false;

        int i = 0; // Match without replacement
        int j = 0; // Match with at most one replacement

        for (char c : t) {

            // Try matching using the replacement-allowed pointer
            if (j < m && s[j] == c) {
                j++;
            }

            // Ensure one position is reserved for replacement
            j = max(j, i + 1);

            // Normal subsequence matching
            if (i < m && s[i] == c) {
                i++;
            }
        }

        return j >= m;
    }
};

int main() {
    Solution sol;

    string s1 = "cat";
    string t1 = "chat";

    string s2 = "plane";
    string t2 = "apple";

    cout << boolalpha;

    cout << sol.canMakeSubsequence(s1, t1) << endl;
    cout << sol.canMakeSubsequence(s2, t2) << endl;

    return 0;
}

/*

============================================================
          LEETCODE 3983 - SUBSEQUENCE AFTER ONE REPLACEMENT
============================================================

PROBLEM STATEMENT:
------------------
Given two strings s and t consisting of lowercase English
letters.

We can choose at most one index in s and replace its
character with any lowercase English letter.

Return true if we can make s a subsequence of t.

EXAMPLE:
--------
Input:
s = "cat"
t = "chat"

Output:
true

Explanation:
Replace s[1] = 'a' with 'h'.

New s = "cht"

"cht" is a subsequence of "chat".

------------------------------------------------------------
1. BRUTE FORCE APPROACH
------------------------------------------------------------

IDEA:
-----
Try every possible index in s.

For each index:
1. Try replacing its character with every letter from 'a'
   to 'z'.
2. Check whether the modified string is a subsequence of t.
3. If any replacement works, return true.

Also check the original string because replacement is optional.

PSEUDO CODE:
------------
function isSubsequence(s, t):
    i = 0

    for character in t:
        if i < length(s) and s[i] == character:
            i++

    return i == length(s)


function canMakeSubsequence(s, t):

    if isSubsequence(s, t):
        return true

    for i from 0 to length(s)-1:

        original = s[i]

        for c from 'a' to 'z':

            s[i] = c

            if isSubsequence(s, t):
                return true

        s[i] = original

    return false


COMPLETE BRUTE FORCE CODE:
--------------------------
class Solution {
public:

    bool isSubsequence(string s, string t) {
        int i = 0;

        for (char c : t) {
            if (i < s.size() && s[i] == c) {
                i++;
            }
        }

        return i == s.size();
    }

    bool canMakeSubsequence(string s, string t) {

        if (s.size() > t.size()) return false;

        if (isSubsequence(s, t)) return true;

        for (int i = 0; i < s.size(); i++) {

            char original = s[i];

            for (char c = 'a'; c <= 'z'; c++) {

                s[i] = c;

                if (isSubsequence(s, t)) {
                    return true;
                }
            }

            s[i] = original;
        }

        return false;
    }
};


TIME COMPLEXITY:
----------------
Let m = length(s), n = length(t).

Checking subsequence takes O(n).

We try 26 replacements at each of m positions.

Total = O(26 * m * n)

Since 26 is constant:

O(m * n)


SPACE COMPLEXITY:
-----------------
O(1) auxiliary space.

------------------------------------------------------------
2. OPTIMAL APPROACH - TWO POINTERS
------------------------------------------------------------

OBSERVATION:
------------
We can replace at most ONE character in s.

Therefore, we need to match:
- Characters normally.
- One character using the replacement.

We maintain two pointers:

i = Number of characters matched without replacement.

j = Number of characters matched when replacement is allowed.

Both pointers move from left to right.

INTUITION:
----------
For every character c in t:

1. First try to match s[j] with c.
   This advances the replacement-allowed pointer.

2. Ensure j is at least i + 1.
   This represents using one position for replacement
   if necessary.

3. Try normal matching using s[i].

At the end:

If j >= m, all characters of s can be matched using
at most one replacement.

Return true.

Otherwise return false.


PSEUDO CODE:
------------
function canMakeSubsequence(s, t):

    m = length(s)
    n = length(t)

    if m > n:
        return false

    i = 0
    j = 0

    for c in t:

        if j < m AND s[j] == c:
            j++

        j = max(j, i + 1)

        if i < m AND s[i] == c:
            i++

    return j >= m


COMPLETE OPTIMAL CODE:
----------------------
class Solution {
public:

    bool canMakeSubsequence(string s, string t) {

        int m = s.size();
        int n = t.size();

        if (m > n) return false;

        int i = 0;
        int j = 0;

        for (char c : t) {

            if (j < m && s[j] == c) {
                j++;
            }

            j = max(j, i + 1);

            if (i < m && s[i] == c) {
                i++;
            }
        }

        return j >= m;
    }
};


TIME COMPLEXITY:
----------------
We traverse t exactly once.

Each iteration performs constant-time operations.

O(n)

SPACE COMPLEXITY:
-----------------
Only two integer pointers are used.

O(1)


------------------------------------------------------------
3. DRY RUN WITH EXAMPLE
------------------------------------------------------------

Input:
s = "cat"
t = "chat"

m = 3
n = 4

Initially:
i = 0
j = 0


Character 1: c = 'c'

s[j] == 'c'
j = 1

j = max(1, 0 + 1) = 1

s[i] == 'c'
i = 1

Current:
i = 1, j = 1


Character 2: c = 'h'

s[j] = 'a'
Mismatch.

j = max(1, 1 + 1) = 2

s[i] = 'a'
Mismatch.

Current:
i = 1, j = 2

The replacement is effectively used for 'h'.


Character 3: c = 'a'

s[j] = 't'
Mismatch.

j = max(2, 1 + 1) = 2

s[i] = 'a'
Match.

i = 2

Current:
i = 2, j = 2


Character 4: c = 't'

s[j] == 't'
j = 3

j = max(3, 2 + 1) = 3

s[i] == 't'
i = 3

Current:
i = 3, j = 3


Final:
j = 3
m = 3

j >= m

Answer = TRUE


------------------------------------------------------------
4. INTERVIEW NOTES
------------------------------------------------------------

PATTERN:
--------
Two Pointers + Greedy

KEY OBSERVATION:
----------------
Only one character can be replaced.

Instead of trying all 26 characters at every index,
maintain two subsequence-matching states.

One tracks normal matching, and the other tracks
matching with one replacement available.

COMMON MISTAKES:
----------------
1. Forgetting that replacement is optional.

2. Trying all 26 letters at every position, resulting
   in an inefficient solution.

3. Forgetting the condition j < m before accessing s[j].

4. Returning false immediately after a mismatch.
   Characters in t can always be skipped.

5. Updating the pointers in the wrong order.

6. Forgetting the case where s is longer than t.

WHEN TO USE THIS APPROACH:
--------------------------
Use this pattern when:
- Matching one string as a subsequence of another.
- At most one mismatch or replacement is allowed.
- You need a linear-time greedy solution.
- You can maintain two different matching states.

------------------------------------------------------------
FINAL COMPLEXITY:
------------------------------------------------------------

Brute Force:
Time  = O(26 * m * n)
Space = O(1)

Optimal:
Time  = O(n)
Space = O(1)

============================================================
                    END OF NOTES
============================================================

*/