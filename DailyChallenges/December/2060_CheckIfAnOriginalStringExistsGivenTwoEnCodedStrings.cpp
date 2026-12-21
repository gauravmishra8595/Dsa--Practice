#include <bits/stdc++.h>
using namespace std;
class Solution
{
public:
    int dp[41][41][2001];

    bool dfs(int i, int j, int diff, string &s1, string &s2)
    {

        if (i == s1.size() && j == s2.size())
        {
            return diff == 0;
        }

        if (dp[i][j][diff + 1000] != -1)
        {
            return dp[i][j][diff + 1000];
        }

        // Process number from s1
        if (i < s1.size() && isdigit(s1[i]))
        {
            int num = 0;

            for (int k = i; k < s1.size() &&
                            k < i + 3 && isdigit(s1[k]);
                 k++)
            {

                num = num * 10 + (s1[k] - '0');

                if (dfs(k + 1, j, diff + num, s1, s2))
                {
                    return dp[i][j][diff + 1000] = true;
                }
            }
        }

        // Process number from s2
        if (j < s2.size() && isdigit(s2[j]))
        {
            int num = 0;

            for (int k = j; k < s2.size() &&
                            k < j + 3 && isdigit(s2[k]);
                 k++)
            {

                num = num * 10 + (s2[k] - '0');

                if (dfs(i, k + 1, diff - num, s1, s2))
                {
                    return dp[i][j][diff + 1000] = true;
                }
            }
        }

        // Consume character from s2
        if (diff > 0 && j < s2.size() && isalpha(s2[j]))
        {
            if (dfs(i, j + 1, diff - 1, s1, s2))
            {
                return dp[i][j][diff + 1000] = true;
            }
        }

        // Consume character from s1
        if (diff < 0 && i < s1.size() && isalpha(s1[i]))
        {
            if (dfs(i + 1, j, diff + 1, s1, s2))
            {
                return dp[i][j][diff + 1000] = true;
            }
        }

        // Match literal characters
        if (diff == 0 && i < s1.size() &&
            j < s2.size() && s1[i] == s2[j] &&
            isalpha(s1[i]))
        {

            if (dfs(i + 1, j + 1, diff, s1, s2))
            {
                return dp[i][j][diff + 1000] = true;
            }
        }

        return dp[i][j][diff + 1000] = false;
    }

    bool possiblyEquals(string s1, string s2)
    {
        memset(dp, -1, sizeof(dp));
        return dfs(0, 0, 0, s1, s2);
    }
};

int main()
{
    Solution sol;

    vector<pair<string, string>> tests = {
        {"internationalization", "i18n"},
        {"l123e", "44"},
        {"a5b", "c5b"},
        {"112s", "g841"},
        {"ab", "a2"}};

    for (auto &[s1, s2] : tests)
    {
        cout << "s1 = " << s1
             << ", s2 = " << s2
             << " -> "
             << (sol.possiblyEquals(s1, s2) ? "true" : "false")
             << '\n';
    }

    return 0;
}

/*
====================================================================
             LEETCODE 2060 - CHECK IF AN ORIGINAL STRING EXISTS
====================================================================

PROBLEM STATEMENT:
------------------
Two encoded strings s1 and s2 are given.

Each encoded string contains:
1. Lowercase English letters.
2. Numbers representing the length of an unknown sequence of
   lowercase English letters.

A number can be split into multiple consecutive numbers.

For example:
    "123" can represent 123, 1+23, 12+3, or 1+2+3.

Determine whether s1 and s2 can represent the same original string.

EXAMPLE:
--------
Input:
    s1 = "internationalization"
    s2 = "i18n"

Output:
    true

Explanation:
    "i18n" represents:
    i + 18 wildcard characters + n.

    Both strings can represent the same original string.


====================================================================
BRUTE FORCE APPROACH
====================================================================

IDEA:
-----
Generate all possible original strings represented by s1 and s2.

For every consecutive digit sequence:
    - Try every possible partition into numbers.
    - Replace each number with that many wildcard characters.
    - Generate possible original strings.

Compare the generated possibilities of both strings.

For example:
    "123" can be partitioned as:

    123
    1 + 23
    12 + 3
    1 + 2 + 3

Each partition generates a different wildcard length.

PSEUDO CODE:
------------
function generate(index, currentString):
    if index == length:
        store currentString
        return

    if current[index] is a letter:
        append letter
        generate(index + 1)
        return

    num = 0

    for every possible digit partition:
        num = num * 10 + digit
        append num wildcard characters
        generate(nextIndex)
        remove appended characters

function solve(s1, s2):
    generate all possibilities of s1
    generate all possibilities of s2

    return whether both sets intersect


COMPLETE BRUTE FORCE CODE:
--------------------------
    // Kept only for revision.

    class BruteForce {
    public:
        unordered_set<string> st;

        void generate(int i, string& s, string cur) {

            if (i == s.size()) {
                st.insert(cur);
                return;
            }

            if (isalpha(s[i])) {
                generate(i + 1, s, cur + s[i]);
                return;
            }

            int num = 0;

            for (int k = i; k < s.size() &&
                 k < i + 3 && isdigit(s[k]); k++) {

                num = num * 10 + s[k] - '0';

                generate(k + 1, s,
                         cur + string(num, '*'));
            }
        }

        bool possiblyEquals(string s1, string s2) {

            unordered_set<string> first, second;

            st.clear();
            generate(0, s1, "");
            first = st;

            st.clear();
            generate(0, s2, "");
            second = st;

            for (auto& x : first) {
                if (second.count(x)) return true;
            }

            return false;
        }
    };

NOTE:
-----
This brute force approach can generate exponentially many strings.
It also requires substantial memory.

TIME COMPLEXITY:
----------------
Exponential in the number of digit partitions and generated strings.

SPACE COMPLEXITY:
-----------------
Exponential due to storing all generated possibilities.


====================================================================
OPTIMAL APPROACH - DFS + MEMOIZATION
====================================================================

OBSERVATION:
------------
We do not need to generate the actual original strings.

Instead, maintain three variables:

    i    = Current index in s1
    j    = Current index in s2
    diff = Difference between unmatched wildcard lengths

Define:

    diff > 0:
        s1 has extra unmatched wildcard characters.

    diff < 0:
        s2 has extra unmatched wildcard characters.

    diff == 0:
        Both strings are currently aligned.

INTUITION:
----------
Whenever we encounter a number:

    Number in s1:
        diff += number

    Number in s2:
        diff -= number

Whenever we encounter a literal character:

    If diff > 0:
        Consume one character from s2.
        diff -= 1

    If diff < 0:
        Consume one character from s1.
        diff += 1

    If diff == 0:
        Both current characters must match.
        Consume both characters.

IMPORTANT:
----------
A consecutive digit sequence can be partitioned in multiple ways.

For example:

    "123"

Possible values:

    1, 12, 123
    1 + 23
    12 + 3
    1 + 2 + 3

Therefore, try all possible one-, two-, and three-digit
prefixes whenever a number is encountered.

MEMOIZATION STATE:
------------------
    dp[i][j][diff + 1000]

Each state represents one unique combination of:

    - Position in s1
    - Position in s2
    - Unmatched wildcard difference

Store:
    -1 = Not calculated
     0 = False
     1 = True

PSEUDO CODE:
------------
function dfs(i, j, diff):

    if i == n and j == m:
        return diff == 0

    if dp[i][j][diff] is calculated:
        return dp[i][j][diff]

    if s1[i] is digit:
        try all 1, 2, 3 digit prefixes:
            parse number
            dfs(next_i, j, diff + number)

    if s2[j] is digit:
        try all 1, 2, 3 digit prefixes:
            parse number
            dfs(i, next_j, diff - number)

    if diff > 0:
        consume character from s2
        dfs(i, j + 1, diff - 1)

    if diff < 0:
        consume character from s1
        dfs(i + 1, j, diff + 1)

    if diff == 0:
        if current characters match:
            dfs(i + 1, j + 1, diff)

    return false

COMPLETE OPTIMAL CODE:
----------------------
    class Solution {
    public:
        int dp[41][41][2001];

        bool dfs(int i, int j, int diff,
                 string& s1, string& s2) {

            if (i == s1.size() && j == s2.size())
                return diff == 0;

            if (dp[i][j][diff + 1000] != -1)
                return dp[i][j][diff + 1000];

            if (i < s1.size() && isdigit(s1[i])) {

                int num = 0;

                for (int k = i; k < s1.size() &&
                     k < i + 3 && isdigit(s1[k]); k++) {

                    num = num * 10 + s1[k] - '0';

                    if (dfs(k + 1, j, diff + num, s1, s2))
                        return dp[i][j][diff + 1000] = 1;
                }
            }

            if (j < s2.size() && isdigit(s2[j])) {

                int num = 0;

                for (int k = j; k < s2.size() &&
                     k < j + 3 && isdigit(s2[k]); k++) {

                    num = num * 10 + s2[k] - '0';

                    if (dfs(i, k + 1, diff - num, s1, s2))
                        return dp[i][j][diff + 1000] = 1;
                }
            }

            if (diff > 0 && j < s2.size() &&
                isalpha(s2[j])) {

                if (dfs(i, j + 1, diff - 1, s1, s2))
                    return dp[i][j][diff + 1000] = 1;
            }

            if (diff < 0 && i < s1.size() &&
                isalpha(s1[i])) {

                if (dfs(i + 1, j, diff + 1, s1, s2))
                    return dp[i][j][diff + 1000] = 1;
            }

            if (diff == 0 && i < s1.size() &&
                j < s2.size() && s1[i] == s2[j] &&
                isalpha(s1[i])) {

                if (dfs(i + 1, j + 1, diff, s1, s2))
                    return dp[i][j][diff + 1000] = 1;
            }

            return dp[i][j][diff + 1000] = 0;
        }

        bool possiblyEquals(string s1, string s2) {
            memset(dp, -1, sizeof(dp));
            return dfs(0, 0, 0, s1, s2);
        }
    };

TIME COMPLEXITY:
----------------
Let n = length of s1 and m = length of s2.

There are:
    O(n * m) possible index combinations.

The difference has a bounded range:
    O(n + m) for the given constraints.

Each state tries at most:
    - 3 digit partitions from s1
    - 3 digit partitions from s2
    - 1 character consumption from s1
    - 1 character consumption from s2
    - 1 literal character match

Therefore:

    Time Complexity: O(n * m * (n + m))

SPACE COMPLEXITY:
-----------------
    O(n * m * (n + m))

For memoization, plus recursion stack:

    O(n + m)


====================================================================
DRY RUN WITH EXAMPLE
====================================================================

Input:
    s1 = "a5b"
    s2 = "c5b"

Initial state:

    dfs(0, 0, 0)

Step 1:
-------
    s1[0] = 'a'
    s2[0] = 'c'

    diff = 0

    'a' != 'c'

    No valid transition.

    Therefore, result = false.

A more illustrative example:

    s1 = "internationalization"
    s2 = "i18n"

Initial:
    i = 0, j = 0, diff = 0

Step 1:
-------
    s1[0] = 'i'
    s2[0] = 'i'

    Characters match.

    i = 1, j = 1, diff = 0

Step 2:
-------
    s2[1] = '1'

    Process number from s2.

    diff = 0 - 1 = -1

Step 3:
-------
    s2[2] = '8'

    Process number from s2.

    diff = -1 - 8 = -9

Step 4:
-------
    s2[3] = 'n'

    s1 has extra unmatched characters.

    Consume one character from s1 for each unmatched position.

    Eventually, the wildcard region is aligned.

Step 5:
-------
    Remaining literal characters are matched.

    Both strings finish with:

        i == s1.size()
        j == s2.size()
        diff == 0

    Answer = true.


====================================================================
INTERVIEW NOTES
====================================================================

PATTERN:
--------
    DFS + Memoization
    3D Dynamic Programming
    State Compression
    String Matching

KEY OBSERVATION:
----------------
Never construct the actual expanded strings.

Track only the difference between unmatched wildcard lengths.

This reduces an exponential string-generation problem
to a polynomial number of DP states.

COMMON MISTAKES:
----------------
1. Writing diff = 0 instead of diff == 0.

2. Increasing diff when processing a number from s2.
   Correct operation:
       diff -= num

3. Advancing i instead of j when processing s2 digits.

4. Forgetting to try every possible digit partition.

5. Consuming a character from the wrong string.

6. Matching literal characters when diff != 0.

7. Forgetting to check that both strings are completely
   consumed and diff == 0.

8. Using an insufficient DP offset or array size.

9. Forgetting that digit parsing is limited to three digits
   under the problem constraints.

WHEN TO USE THIS APPROACH:
--------------------------
Use this technique when:

1. Two encoded strings must represent the same original string.

2. Expanding encoded strings explicitly would be expensive.

3. The matching process can be represented using a balance
   or difference variable.

4. Multiple parsing possibilities lead to repeated states.

5. DFS explores choices and memoization eliminates
   repeated subproblems.

FINAL TAKEAWAY:
---------------
    Do not expand.
    Track the difference.
    Explore digit partitions.
    Memoize (i, j, diff).

    DFS + 3D DP = Optimal Solution.

====================================================================
*/