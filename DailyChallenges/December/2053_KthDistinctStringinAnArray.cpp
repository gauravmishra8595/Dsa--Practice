#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {

        unordered_map<string, int> freq;

        // Count frequency of every string
        for (string& s : arr) {
            freq[s]++;
        }

        // Find kth distinct string in original order
        for (string& s : arr) {

            if (freq[s] == 1) {
                k--;

                if (k == 0) {
                    return s;
                }
            }
        }

        return "";
    }
};

int main() {
    Solution obj;

    vector<string> arr1 = {"d", "b", "c", "b", "c", "a"};
    cout << obj.kthDistinct(arr1, 2) << endl;  // a

    vector<string> arr2 = {"aaa", "aa", "a"};
    cout << obj.kthDistinct(arr2, 1) << endl;  // aaa

    vector<string> arr3 = {"a", "b", "a"};
    cout << obj.kthDistinct(arr3, 3) << endl;  // ""

    vector<string> arr4 = {"apple", "banana", "apple", "cat"};
    cout << obj.kthDistinct(arr4, 2) << endl;  // cat

    return 0;
}

/*
============================================================
  LEETCODE 2053: KTH DISTINCT STRING IN AN ARRAY
============================================================

PROBLEM STATEMENT:

You are given an array of strings arr and an integer k.

A distinct string is a string that appears exactly once
in the entire array.

Return the kth distinct string in the order in which
the strings appear in the original array.

If fewer than k distinct strings exist, return "".

IMPORTANT:
Order must be maintained according to the original array.

EXAMPLE:

Input:
arr = ["d", "b", "c", "b", "c", "a"]
k = 2

Output:
"a"

Explanation:

String    Frequency    Status

d            1         Distinct
b            2         Not Distinct
c            2         Not Distinct
a            1         Distinct

Distinct strings in original order:

[d, a]

1st distinct = d
2nd distinct = a

Answer = "a"


============================================================
BRUTE FORCE APPROACH
============================================================

IDEA:

For every string, traverse the complete array and count
how many times that string occurs.

If its frequency is exactly 1, it is a distinct string.

Maintain a counter for distinct strings.

When the counter reaches k, return that string.

PSEUDO CODE:

1. Traverse array using index i.
2. Initialize count = 0.
3. Traverse entire array using index j.
4. If arr[i] == arr[j]:
      count++
5. If count == 1:
      k--
6. If k == 0:
      Return arr[i].
7. If traversal completes:
      Return "".

COMPLETE BRUTE FORCE CODE:

class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {

        int n = arr.size();

        for (int i = 0; i < n; i++) {

            int count = 0;

            for (int j = 0; j < n; j++) {

                if (arr[i] == arr[j]) {
                    count++;
                }
            }

            if (count == 1) {

                k--;

                if (k == 0) {
                    return arr[i];
                }
            }
        }

        return "";
    }
};


TIME COMPLEXITY:

O(n^2 * L)

n = Number of strings.
L = Maximum string length.

For every string, we compare it with all other strings.

SPACE COMPLEXITY:

O(1) auxiliary space.


============================================================
OPTIMAL APPROACH
============================================================

OBSERVATION:

A string is distinct if and only if its frequency
in the complete array is exactly 1.

We need two things:

1. Frequency of every string.
2. Original ordering of strings.

An unordered_map efficiently stores the frequency
of every string.

INTUITION:

STEP 1: FREQUENCY COUNTING

Create:

unordered_map<string, int> freq;

Traverse the array:

freq[s]++;

This stores the frequency of each string.

STEP 2: FIND KTH DISTINCT STRING

Traverse the original array again.

For every string:

If freq[s] == 1:

    k--;

    If k == 0:
        Return s.

STEP 3: HANDLE NOT FOUND

If the loop completes without finding the kth
distinct string:

Return "".


PSEUDO CODE:

1. Create an unordered_map freq.

2. Traverse every string s in arr:

      freq[s]++

3. Traverse arr again from left to right:

      If freq[s] == 1:

          k--

          If k == 0:
              Return s

4. Return "".


COMPLETE OPTIMAL CODE:

class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {

        unordered_map<string, int> freq;

        for (string& s : arr) {
            freq[s]++;
        }

        for (string& s : arr) {

            if (freq[s] == 1) {

                k--;

                if (k == 0) {
                    return s;
                }
            }
        }

        return "";
    }
};


TIME COMPLEXITY:

O(n * L) average

1. Frequency counting: O(n * L)
2. Second traversal: O(n * L)

Hash map operations take O(1) average time,
excluding string hashing and comparison costs.

SPACE COMPLEXITY:

O(n * L)

For storing distinct string keys in the hash map.

============================================================
DRY RUN WITH EXAMPLE
============================================================

INPUT:

arr = ["d", "b", "c", "b", "c", "a"]
k = 2

STEP 1: CREATE FREQUENCY MAP

Traverse the array:

d -> 1
b -> 1
c -> 1
b -> 2
c -> 2
a -> 1

Final frequency map:

d -> 1
b -> 2
c -> 2
a -> 1


STEP 2: SECOND TRAVERSAL

Initial k = 2

Index 0:
String = d

freq[d] = 1

Distinct string found.

k = 2 - 1 = 1

Index 1:
String = b

freq[b] = 2

Not distinct.

Skip.

Index 2:
String = c

freq[c] = 2

Not distinct.

Skip.

Index 3:
String = b

Not distinct.

Skip.

Index 4:
String = c

Not distinct.

Skip.

Index 5:
String = a

freq[a] = 1

Distinct string found.

k = 1 - 1 = 0

Condition satisfied.

Return "a".


FINAL OUTPUT:

"a"


============================================================
ANOTHER DRY RUN
============================================================

INPUT:

arr = ["a", "b", "a"]
k = 3

FREQUENCY:

a -> 2
b -> 1

Distinct strings:

[b]

k = 3

First distinct string:
b

k = 2

No more distinct strings available.

Return:

""


============================================================
INTERVIEW NOTES
============================================================

PATTERN:

Hash Map + Frequency Counting + Array Traversal.

KEY OBSERVATIONS:

1. Distinct means frequency exactly equal to 1.

2. Frequency must be calculated using the entire array.

3. The second traversal must follow original array order.

4. unordered_map provides average O(1) frequency lookup.

5. Decrement k only when a distinct string is found.

6. Return empty string if kth distinct element does not
   exist.

COMMON MISTAKES:

1. Treating every different string as distinct.

   Example:
   ["a", "b", "a"]

   Here only "b" is distinct.

2. Returning the kth unique key from unordered_map.

   unordered_map does not preserve insertion order.

3. Sorting the array.

   Sorting changes the original order.

4. Decrementing k for duplicate strings.

5. Checking frequency before counting the entire array.

6. Forgetting to return "" when fewer than k distinct
   strings exist.

WHEN TO USE THIS APPROACH:

Use Hash Map + Frequency Counting when:

1. You need occurrence counts of elements.
2. You need to identify unique elements.
3. You need to detect duplicates efficiently.
4. You need to preserve original array order.
5. You need average O(n) traversal instead of O(n^2).

RELATED CONCEPTS:

- Hash Map
- Frequency Counting
- String
- Array Traversal
- Unique Elements
- Hashing

FINAL TAKEAWAY:

FIRST PASS:
Count frequencies.

SECOND PASS:
Find distinct strings in original order.

CONDITION:
freq[s] == 1

KTH ELEMENT:
Decrement k and return when k == 0.

FINAL COMPLEXITY:

Time: O(n * L) average
Space: O(n * L)

============================================================
*/
