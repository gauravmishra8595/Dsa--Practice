#include <bits/stdc++.h>
using namespace std;
class Solution
{
public:
    string replaceDigits(string s)
    {
        for (int i = 1; i < s.size(); i += 2)
        {
            s[i] = s[i - 1] + (s[i] - '0');
        }
        return s;
    }
};
int main()
{
    Solution sol;
    string s = "a1c1e1";
    cout << sol.replaceDigits(s) << endl;
    return 0;
}
/*
============================================================
                LEETCODE 1844
        Replace All Digits with Characters
============================================================

1. PROBLEM STATEMENT

Given a string s containing lowercase English letters
and digits.

For every digit at an even index (0-based indexing),
replace it with the character obtained by shifting the
previous character forward by that digit.

The shift is performed using the next characters in
the alphabet.

Return the modified string.

------------------------------------------------------------
2. EXAMPLE

Input:
s = "a1c1e1"

Output:
"abcdef"

Explanation:

a + 1 = b
c + 1 = d
e + 1 = f

Final string = "abcdef"

------------------------------------------------------------
3. BRUTE FORCE APPROACH

Idea:
- Traverse the string from left to right.
- Whenever a digit is encountered, convert it into
  an integer.
- Add that integer to the ASCII value of the previous
  character.
- Replace the digit with the resulting character.

Pseudo Code:

function replaceDigits(s):
    for i = 1 to n-1:
        if s[i] is a digit:
            shift = s[i] - '0'
            s[i] = s[i-1] + shift

    return s

Complete Brute Force Code:

    class Solution {
    public:
        string replaceDigits(string s) {
            for (int i = 1; i < s.size(); i++) {
                if (isdigit(s[i])) {
                    int shift = s[i] - '0';
                    s[i] = s[i - 1] + shift;
                }
            }
            return s;
        }
    };

Time Complexity:
O(n)

Space Complexity:
O(1)

Note:
This approach is called brute force here for
comparison, although it is already optimal in
time and auxiliary space.

------------------------------------------------------------
4. OPTIMAL APPROACH

Observation:
- Characters are present at even indices.
- Digits are present at odd indices.
- Each digit is replaced using the character
  immediately before it.
- We can directly modify the string.

Intuition:
ASCII values of lowercase English letters are
consecutive.

Therefore:

New Character = Previous Character + Digit

For example:

'a' + 1 = 'b'
'c' + 2 = 'e'
'd' + 3 = 'g'

We convert the digit into an integer using:

s[i] - '0'

Then update:

s[i] = s[i-1] + (s[i] - '0');

Pseudo Code:

function replaceDigits(s):
    for i = 1 to n-1, increment i by 2:
        s[i] = s[i-1] + (s[i] - '0')

    return s

Complete Optimal Code:

    class Solution {
    public:
        string replaceDigits(string s) {
            for (int i = 1; i < s.size(); i += 2) {
                s[i] = s[i - 1] + (s[i] - '0');
            }
            return s;
        }
    };

Time Complexity:
O(n)

We visit approximately n/2 positions.
Ignoring constants, complexity is O(n).

Space Complexity:
O(1)

The string is modified in-place.
No additional data structure is used.

------------------------------------------------------------
5. DRY RUN

Input:
s = "a1c1e1"

Initial:
Index:  0 1 2 3 4 5
String: a 1 c 1 e 1

Iteration 1:
i = 1
Previous character = 'a'
Digit = 1

'a' + 1 = 'b'

String = "abc1e1"

Iteration 2:
i = 3
Previous character = 'c'
Digit = 1

'c' + 1 = 'd'

String = "abcde1"

Iteration 3:
i = 5
Previous character = 'e'
Digit = 1

'e' + 1 = 'f'

String = "abcdef"

Final Output:
"abcdef"

------------------------------------------------------------
6. INTERVIEW NOTES

Pattern:
- String Manipulation
- In-place Modification
- ASCII Arithmetic

Key Observation:
A digit can be converted into an integer by subtracting
'0' from its ASCII value.

Common Mistakes:
1. Forgetting to subtract '0' from the digit.
2. Using the wrong previous index.
3. Modifying the wrong positions.
4. Forgetting that indexing starts from 0.
5. Using i++ instead of i += 2 when following
   the alternating letter-digit pattern.

When to Use This Approach:
- When a string contains alternating characters
  and digits.
- When each element depends only on its previous
  element.
- When direct in-place modification is possible.
- When ASCII arithmetic can simplify character shifts.

------------------------------------------------------------
7. FINAL COMPLEXITY

Time Complexity: O(n)
Space Complexity: O(1)

------------------------------------------------------------
8. LEETCODE DETAILS

Problem Number: 1844
Problem Name: Replace All Digits with Characters
Difficulty: Easy
Topic: String

============================================================
*/