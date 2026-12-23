#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    long long appealSum(string s)
    {
        int n = s.size();
        vector<int> lastSeen(26, -1);
        long long currAppeal = 0;
        long long totalAppeal = 0;
        for (int i = 0; i < n; i++)
        {
            int ch = s[i] - 'a';
            currAppeal += i - lastSeen[ch];
            totalAppeal += currAppeal;
            lastSeen[ch] = i;
        }
        return totalAppeal;
    }
};

int main()
{
    Solution sol;

    string s = "abbca";

    cout << sol.appealSum(s) << endl;

    return 0;
}

/*
============================================================
PROBLEM STATEMENT
============================================================

Leetcode 2262: Total Appeal of A String

The appeal of a string is the number of distinct characters
present in that string.

Given a string s, return the sum of the appeal of all
substrings of s.

Example:

Input:
s = "abbca"

Output:
28

Explanation:

All substrings and their appeals:

"a"     -> 1
"b"     -> 1
"b"     -> 1
"c"     -> 1
"a"     -> 1

"ab"    -> 2
"bb"    -> 1
"bc"    -> 2
"ca"    -> 2

"abb"   -> 2
"bbc"   -> 2
"bca"   -> 3

"abbc"  -> 3
"bbca"  -> 3

"abbca" -> 3

Total = 28


============================================================
BRUTE FORCE APPROACH
============================================================

1. IDEA
-------

Generate every possible substring.

For each substring:
- Maintain a frequency array of 26 characters.
- Count the number of distinct characters.
- Add the distinct count to the answer.

2. PSEUDO CODE
--------------

ans = 0

for i = 0 to n-1:

    initialize frequency array

    distinct = 0

    for j = i to n-1:

        if s[j] is appearing for the first time:
            distinct++

        ans += distinct

return ans


3. COMPLETE BRUTE FORCE CODE
----------------------------

class Solution {
public:
    long long appealSum(string s) {

        int n = s.size();
        long long ans = 0;

        for (int i = 0; i < n; i++) {

            vector<int> freq(26, 0);
            int distinct = 0;

            for (int j = i; j < n; j++) {

                int ch = s[j] - 'a';

                if (freq[ch] == 0) {
                    distinct++;
                }

                freq[ch]++;

                ans += distinct;
            }
        }

        return ans;
    }
};


4. TIME COMPLEXITY
------------------

O(N^2)

There are O(N^2) substrings.

Each substring is processed in O(1) incremental time.


5. SPACE COMPLEXITY
-------------------

O(26) = O(1)

Frequency array has a fixed size of 26.


============================================================
OPTIMAL APPROACH
============================================================

1. OBSERVATION
--------------

Instead of calculating the appeal of every substring
individually, calculate the contribution of each character.

For every ending position i:

currAppeal = Sum of distinct characters in all substrings
             ending at index i.

Let:

lastSeen[ch] = Last occurrence of character ch.

Initially:

lastSeen[ch] = -1


2. INTUITION
------------

Consider a character at index i.

Suppose its previous occurrence was at index p.

For all substrings ending at index i:

- Substrings starting from 0 to p already contain this
  character before index i.
- Substrings starting from p+1 to i do not contain it.

Therefore, the number of substrings ending at i that
gain this character is:

i - p

Hence:

currAppeal += i - lastSeen[ch]

Now, currAppeal represents the total appeal of all
substrings ending at the current index.

Add it to the global answer:

totalAppeal += currAppeal

Finally, update:

lastSeen[ch] = i


3. PSEUDO CODE
--------------

initialize lastSeen[26] with -1

currAppeal = 0
totalAppeal = 0

for i = 0 to n-1:

    ch = s[i] - 'a'

    currAppeal += i - lastSeen[ch]

    totalAppeal += currAppeal

    lastSeen[ch] = i

return totalAppeal


4. COMPLETE OPTIMAL CODE
------------------------

class Solution {
public:
    long long appealSum(string s) {

        int n = s.size();

        vector<int> lastSeen(26, -1);

        long long currAppeal = 0;
        long long totalAppeal = 0;

        for (int i = 0; i < n; i++) {

            int ch = s[i] - 'a';

            currAppeal += i - lastSeen[ch];

            totalAppeal += currAppeal;

            lastSeen[ch] = i;
        }

        return totalAppeal;
    }
};


5. TIME COMPLEXITY
------------------

O(N)

We traverse the string exactly once.

Each iteration performs O(1) operations.


6. SPACE COMPLEXITY
-------------------

O(26) = O(1)

Only a fixed-size lastSeen array is maintained.


============================================================
DRY RUN WITH EXAMPLE
============================================================

Input:

s = "abbca"

Initially:

lastSeen = {-1, -1, -1, ...}

currAppeal = 0
totalAppeal = 0


i = 0, s[i] = 'a'

lastSeen['a'] = -1

currAppeal += 0 - (-1)
            = 1

totalAppeal = 1

Update lastSeen['a'] = 0


i = 1, s[i] = 'b'

lastSeen['b'] = -1

currAppeal += 1 - (-1)
            = 2

currAppeal = 3

totalAppeal = 1 + 3 = 4

Update lastSeen['b'] = 1


i = 2, s[i] = 'b'

lastSeen['b'] = 1

currAppeal += 2 - 1
            = 1

currAppeal = 4

totalAppeal = 4 + 4 = 8

Update lastSeen['b'] = 2


i = 3, s[i] = 'c'

lastSeen['c'] = -1

currAppeal += 3 - (-1)
            = 4

currAppeal = 8

totalAppeal = 8 + 8 = 16

Update lastSeen['c'] = 3


i = 4, s[i] = 'a'

lastSeen['a'] = 0

currAppeal += 4 - 0
            = 4

currAppeal = 12

totalAppeal = 16 + 12 = 28

Update lastSeen['a'] = 4


FINAL ANSWER:

28


DRY RUN TABLE
-------------

Index | Char | Previous | Contribution | CurrAppeal | Total
------------------------------------------------------------
  0   |  a   |   -1     |      1       |     1      |  1
  1   |  b   |   -1     |      2       |     3      |  4
  2   |  b   |    1     |      1       |     4      |  8
  3   |  c   |   -1     |      4       |     8      | 16
  4   |  a   |    0     |      4       |    12      | 28


============================================================
INTERVIEW NOTES
============================================================

1. PATTERN
----------

Contribution Technique + Last Occurrence Tracking

Also related to:
- Counting distinct characters in substrings.
- Prefix accumulation.
- Optimizing substring enumeration.


2. KEY OBSERVATION
------------------

For a character at index i, if its previous occurrence
was at index p, then it contributes to exactly:

i - p

substrings ending at index i.

Instead of calculating every substring independently,
calculate the contribution of each new character.


3. COMMON MISTAKES
------------------

1. Forgetting to initialize lastSeen with -1.

2. Using i - lastSeen[ch] incorrectly as the entire
   answer instead of adding it to currAppeal.

3. Forgetting to update lastSeen[ch] after processing
   the current character.

4. Using int instead of long long.

   The answer can exceed the 32-bit integer range.

5. Confusing currAppeal with totalAppeal.

   currAppeal:
   Sum of appeals of substrings ending at current index.

   totalAppeal:
   Sum of appeals of all substrings processed so far.


4. WHEN TO USE THIS APPROACH
----------------------------

Use this technique when:

- You need the sum of a property over all substrings.
- The property depends on distinct characters.
- You can calculate how much a new element contributes.
- Previous occurrence information helps avoid repeated work.

Similar concepts appear in problems involving:

- Distinct character contribution.
- Subarray contribution counting.
- Last occurrence arrays.
- Counting substrings with character constraints.


============================================================
FINAL COMPLEXITY
============================================================

Brute Force:
Time  : O(N^2)
Space : O(1)

Optimal:
Time  : O(N)
Space : O(1)

============================================================
KEY TAKEAWAY
============================================================

Instead of enumerating all substrings, maintain the
total appeal of substrings ending at the current index.

Contribution of current character:

i - lastSeen[ch]

This reduces the solution from O(N^2) to O(N).

============================================================
*/