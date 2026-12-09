#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    bool matchReplacement(string s, string sub, vector<vector<char>> &mappings)
    {
        unordered_map<char, unordered_set<char>> mp;

        for (auto &v : mappings)
        {
            mp[v[0]].insert(v[1]);
        }

        int n = s.size();
        int m = sub.size();

        for (int i = 0; i <= n - m; i++)
        {
            bool match = true;

            for (int j = 0; j < m; j++)
            {
                if (s[i + j] == sub[j])
                {
                    continue;
                }

                if (!mp[sub[j]].count(s[i + j]))
                {
                    match = false;
                    break;
                }
            }

            if (match)
            {
                return true;
            }
        }

        return false;
    }
};

int main()
{
    Solution sol;

    string s = "fool3e7bar";
    string sub = "leet";

    vector<vector<char>> mappings = {
        {'e', '3'},
        {'t', '7'},
        {'t', '8'}};

    cout << boolalpha << sol.matchReplacement(s, sub, mappings) << endl;

    return 0;
}

/*
============================================================
                LEETCODE 2301
          MATCH SUBSTRING AFTER REPLACEMENT
============================================================

1. PROBLEM STATEMENT

Given two strings s and sub, and a 2D character array mappings,
where mappings[i] = [old, new] means that character old in sub
can be replaced by character new.

We need to determine whether sub can match any substring of s
after performing zero or more allowed replacements.

Rules:
- A character can be replaced only according to mappings.
- A character can be replaced at most once.
- Original characters can remain unchanged.
- Return true if a valid matching substring exists.

------------------------------------------------------------
2. EXAMPLE

Input:
s = "fool3e7bar"
sub = "leet"

mappings = {
    {'e', '3'},
    {'t', '7'},
    {'t', '8'}
}

Output:
true

Explanation:

Consider substring "l3e7" of s.

Original sub = "leet"

Character matching:
l -> l (same)
e -> 3 (allowed)
e -> e (same)
t -> 7 (allowed)

Therefore, sub can match the substring "l3e7".

------------------------------------------------------------
3. BRUTE FORCE APPROACH

IDEA:

Try every possible substring of s having the same length
as sub.

For every starting position:
- Compare characters of sub with the selected substring.
- If characters are equal, continue.
- Otherwise, check whether the replacement is allowed.
- If all characters match, return true.

Use a mapping table to check allowed replacements.

PSEUDO CODE:

function matchReplacement(s, sub, mappings):

    Build replacement map

    for i from 0 to s.length - sub.length:

        match = true

        for j from 0 to sub.length - 1:

            if s[i+j] == sub[j]:
                continue

            if replacement is not allowed:
                match = false
                break

        if match:
            return true

    return false


COMPLETE BRUTE FORCE CODE:

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool matchReplacement(string s, string sub,
                          vector<vector<char>>& mappings) {

        int n = s.size();
        int m = sub.size();

        unordered_map<char, unordered_set<char>> mp;

        for (auto &v : mappings) {
            mp[v[0]].insert(v[1]);
        }

        for (int i = 0; i <= n - m; i++) {

            bool match = true;

            for (int j = 0; j < m; j++) {

                if (s[i+j] == sub[j]) {
                    continue;
                }

                if (mp[sub[j]].find(s[i+j]) == mp[sub[j]].end()) {
                    match = false;
                    break;
                }
            }

            if (match) {
                return true;
            }
        }

        return false;
    }
};


TIME COMPLEXITY:

Let:
n = length of s
m = length of sub
k = number of mappings

Building map: O(k)

Checking all possible substrings:
O((n - m + 1) * m)

Total:
O(k + n * m)

SPACE COMPLEXITY:

O(k)

For storing allowed replacement characters.


------------------------------------------------------------
4. OPTIMAL APPROACH

OBSERVATION:

For every character in sub, we only need to know:

Can this character match the corresponding character in s?

There are only two possibilities:

1. Both characters are equal.
2. The replacement is allowed by mappings.

We can store all allowed replacements in an unordered_map
of unordered_sets.

This gives average O(1) replacement lookup.

INTUITION:

Instead of actually modifying sub, simply verify whether
each character can match the corresponding character in
the current substring.

We do not need to generate modified strings.

For every possible starting position in s:
- Check all characters.
- Stop immediately if a mismatch is not allowed.
- Return true if every character matches.

This avoids generating all possible replacement combinations.

PSEUDO CODE:

function matchReplacement(s, sub, mappings):

    Create unordered_map<char, unordered_set<char>>

    for each mapping [old, new]:
        mp[old].insert(new)

    n = length of s
    m = length of sub

    for i from 0 to n-m:

        match = true

        for j from 0 to m-1:

            if s[i+j] == sub[j]:
                continue

            if s[i+j] is not in mp[sub[j]]:
                match = false
                break

        if match:
            return true

    return false


COMPLETE OPTIMAL CODE:

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool matchReplacement(string s, string sub,
                          vector<vector<char>>& mappings) {

        unordered_map<char, unordered_set<char>> mp;

        for (auto &v : mappings) {
            mp[v[0]].insert(v[1]);
        }

        int n = s.size();
        int m = sub.size();

        for (int i = 0; i <= n - m; i++) {

            bool match = true;

            for (int j = 0; j < m; j++) {

                if (s[i+j] == sub[j]) {
                    continue;
                }

                if (!mp[sub[j]].count(s[i+j])) {
                    match = false;
                    break;
                }
            }

            if (match) {
                return true;
            }
        }

        return false;
    }
};


TIME COMPLEXITY:

Let:
n = length of s
m = length of sub
k = number of mappings

Building replacement map:
O(k)

Checking all possible starting positions:
O((n - m + 1) * m)

Total Time Complexity:
O(k + n * m)

SPACE COMPLEXITY:

O(k)

For storing the replacement mapping.

Note:
Hash map and hash set operations take O(1) average time.


------------------------------------------------------------
5. DRY RUN WITH EXAMPLE

Input:

s = "fool3e7bar"
sub = "leet"

mappings = {
    {'e', '3'},
    {'t', '7'},
    {'t', '8'}
}

Step 1: Build replacement map.

e -> {3}
t -> {7, 8}

Step 2: Check substrings of length 4.

Starting index = 0

Substring = "fool"

Compare:

sub[0] = l, s[0] = f
Mismatch.
l cannot be replaced by f.

Result: Not a match.

Starting index = 1

Substring = "ool3"

Compare:

sub[0] = l, s[1] = o
Mismatch.
Not allowed.

Result: Not a match.

Starting index = 2

Substring = "ol3e"

Compare:

sub[0] = l, s[2] = o
Mismatch.
Not allowed.

Result: Not a match.

Starting index = 3

Substring = "l3e7"

Compare:

sub[0] = l, s[3] = l
Same character. Valid.

sub[1] = e, s[4] = 3
e -> 3 is allowed. Valid.

sub[2] = e, s[5] = e
Same character. Valid.

sub[3] = t, s[6] = 7
t -> 7 is allowed. Valid.

All characters matched!

Output:

true


------------------------------------------------------------
6. INTERVIEW NOTES

PATTERN:

String Matching + Hashing + Sliding Window

KEY OBSERVATION:

We don't need to actually perform replacements.

We only need to check whether each character in sub can
match the corresponding character in a substring of s.

Use:

unordered_map<char, unordered_set<char>>

for efficient replacement lookup.

COMMON MISTAKES:

1. Checking only direct character equality.
   Always check allowed replacements too.

2. Reversing the mapping direction.
   If mappings = [old, new], then old is the character
   in sub and new is the character in s.

3. Generating all possible modified strings.
   This is unnecessary and can be extremely expensive.

4. Forgetting that unchanged characters are always valid.

5. Using incorrect loop boundaries.
   The outer loop must be:

   i <= n - m

6. Checking replacements in the wrong direction.
   Use:

   mp[sub[j]].count(s[i+j])

WHEN TO USE THIS APPROACH:

Use this technique when:

1. A pattern must match a substring.
2. Certain character substitutions are permitted.
3. Replacement rules are independent for each character.
4. We only need to verify a match, not construct a new string.
5. Fast membership checking is possible using hashing.

RELATED CONCEPTS:

- Pattern Matching
- Sliding Window
- Hash Map
- Hash Set
- Character Mapping

============================================================
                    END OF NOTES
============================================================
*/