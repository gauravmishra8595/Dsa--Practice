#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        string temp = "";
        for (string &word : words) {
            temp += word;
            if (temp == s) {
                return true;
            }
            if (temp.size() >= s.size()) {
                return false;
            }
        }
        return false;
    }
};
int main() {
    Solution sol;
    string s = "iloveleetcode";
    vector<string> words = {"i", "love", "leetcode", "apples"};
    cout << (sol.isPrefixString(s, words) ? "true" : "false") << endl;
    return 0;
}
/*
============================================================
                LEETCODE 1961
       CHECK IF STRING IS A PREFIX OF ARRAY
============================================================

1. PROBLEM STATEMENT
--------------------
Given a string s and an array of strings words,
determine whether s is a prefix string of words.

A string s is a prefix string of words if:

s = words[0] + words[1] + ... + words[k]

For some valid index k.

In other words, s must be formed by concatenating
the first k + 1 words of the array.

Return true if possible, otherwise return false.


2. EXAMPLE
----------
Input:
s = "iloveleetcode"
words = ["i", "love", "leetcode", "apples"]

Output:
true

Explanation:
words[0] + words[1] + words[2]

= "i" + "love" + "leetcode"

= "iloveleetcode"

This is exactly equal to s.


============================================================
3. BRUTE FORCE APPROACH
============================================================

IDEA:
-----
Generate concatenated strings using the first k words.

For every possible prefix of the words array:
1. Concatenate the words.
2. Check whether the generated string equals s.
3. If equal, return true.
4. Otherwise continue.

PSEUDO CODE:
------------
temp = ""

FOR each word in words:
    temp = temp + word

    IF temp == s:
        RETURN true

RETURN false


COMPLETE BRUTE FORCE CODE:
--------------------------
(This code is for revision only.)

class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {

        for (int i = 0; i < words.size(); i++) {

            string temp = "";

            for (int j = 0; j <= i; j++) {
                temp += words[j];
            }

            if (temp == s) {
                return true;
            }
        }

        return false;
    }
};


TIME COMPLEXITY:
----------------
Let:
n = number of words
L = length of s

Repeated concatenation and comparison can take
O(n * L) in the worst case when total input length
is bounded by L.

SPACE COMPLEXITY:
-----------------
O(L) for the temporary concatenated string.


============================================================
4. OPTIMAL APPROACH
============================================================

OBSERVATION:
------------
We only need to check whether s is equal to the
concatenation of consecutive words starting from
words[0].

There is no need to generate every possible prefix
from scratch.

INTUITION:
----------
1. Maintain a temporary string.
2. Traverse words from left to right.
3. Append each word to temp.
4. If temp equals s, return true.
5. If temp becomes longer than or equal to s
   without matching, return false.
6. If all words are exhausted, return false.

Why stop early?

Once temp becomes longer than s, adding more
characters can never make it equal to s.


PSEUDO CODE:
------------
temp = ""

FOR each word in words:

    temp += word

    IF temp == s:
        RETURN true

    IF length(temp) >= length(s):
        RETURN false

RETURN false


COMPLETE OPTIMAL CODE:
----------------------
(This code is for revision only.)

class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {

        string temp = "";

        for (string &word : words) {

            temp += word;

            if (temp == s) {
                return true;
            }

            if (temp.size() >= s.size()) {
                return false;
            }
        }

        return false;
    }
};


TIME COMPLEXITY:
----------------
O(L)

L = length of s.

Each character is appended and processed at most once
before the algorithm terminates.

SPACE COMPLEXITY:
-----------------
O(L)

For storing the concatenated temporary string.


============================================================
5. DRY RUN WITH EXAMPLE
============================================================

Input:
s = "iloveleetcode"

words = ["i", "love", "leetcode", "apples"]

Initially:
temp = ""

ITERATION 1:
------------
word = "i"

temp = "i"

temp != s

Continue.


ITERATION 2:
------------
word = "love"

temp = "ilove"

temp != s

Continue.


ITERATION 3:
------------
word = "leetcode"

temp = "iloveleetcode"

temp == s

Return true.


FINAL OUTPUT:
-------------
true


============================================================
6. INTERVIEW NOTES
============================================================

PATTERN:
--------
String + Array Traversal + Prefix Matching


KEY OBSERVATION:
----------------
A prefix string must be formed using consecutive
elements starting from index 0.

We cannot skip any word.

COMMON MISTAKES:
----------------
1. Starting concatenation from an index other than 0.
2. Skipping words while constructing the string.
3. Returning true just because s starts with a word.
4. Forgetting to check exact equality.
5. Not stopping when the concatenated string becomes
   longer than s.
6. Forgetting the case where all words are processed
   but s is still not formed.

WHEN TO USE THIS APPROACH:
--------------------------
Use this approach when:
1. A string must be constructed from array elements.
2. Elements must be taken in their original order.
3. Only a prefix of the array is allowed.
4. Exact string matching is required.

RELATED CONCEPTS:
-----------------
- String Concatenation
- Prefix Matching
- Array Traversal
- Two Pointers
- Greedy String Construction

============================================================
                 END OF NOTES
============================================================
*/