#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int firstBadVersion(int n) {

        int left = 1;
        int right = n;

        while (left < right) {

            int mid = left + (right - left) / 2;

            if (isBadVersion(mid)) {
                right = mid;
            }
            else {
                left = mid + 1;
            }
        }

        return left;
    }

    // Mock API for local VS Code testing
    int badVersion;

    bool isBadVersion(int version) {
        return version >= badVersion;
    }
};

int main() {

    Solution obj;

    obj.badVersion = 4;
    cout << obj.firstBadVersion(5) << endl; // 4

    obj.badVersion = 1;
    cout << obj.firstBadVersion(1) << endl; // 1

    obj.badVersion = 7;
    cout << obj.firstBadVersion(10) << endl; // 7

    return 0;
}

/*
============================================================
       LEETCODE 278: FIRST BAD VERSION
============================================================

PROBLEM STATEMENT:

You are a product manager and currently leading a team
to develop a new product.

Unfortunately, the latest version of your product fails
the quality check.

Since each version is developed based on the previous
version, all versions after a bad version are also bad.

You are given n versions [1, 2, ..., n].

Find the first bad version.

You can call the API:

isBadVersion(version)

It returns:
    true  -> Version is bad.
    false -> Version is good.

Minimize the number of API calls.

EXAMPLE:

Input:
n = 5
bad = 4

Output:
4

Explanation:

Version 1, 2 and 3 are good.
Version 4 and 5 are bad.

Therefore, the first bad version is 4.


============================================================
BRUTE FORCE APPROACH
============================================================

IDEA:

Check every version starting from version 1.

For each version:

1. Call isBadVersion(i).
2. If it returns true, return i.
3. Otherwise, continue checking.

The first version returning true is the answer.

PSEUDO CODE:

1. For i from 1 to n:
      If isBadVersion(i) is true:
          Return i.

2. Return -1 if no bad version exists.

COMPLETE BRUTE FORCE CODE:

class Solution {
public:
    int firstBadVersion(int n) {

        for (int i = 1; i <= n; i++) {

            if (isBadVersion(i)) {
                return i;
            }
        }

        return -1;
    }

    int badVersion;

    bool isBadVersion(int version) {
        return version >= badVersion;
    }
};


TIME COMPLEXITY:

O(n)

In the worst case, all n versions are checked.

SPACE COMPLEXITY:

O(1)

No additional data structure is used.


============================================================
OPTIMAL APPROACH: BINARY SEARCH
============================================================

OBSERVATION:

Versions follow a monotonic pattern:

Good Good Good Bad Bad Bad

Once a version becomes bad, every later version
is also bad.

This monotonic property allows Binary Search.

INTUITION:

Instead of checking every version, check the middle
version.

There are two possible cases:

CASE 1: Middle version is BAD.

This means the first bad version is either mid
or somewhere before mid.

Therefore:

right = mid

CASE 2: Middle version is GOOD.

This means the first bad version must be after mid.

Therefore:

left = mid + 1

Continue until:

left == right

That position is the first bad version.

PSEUDO CODE:

1. Initialize:
      left = 1
      right = n

2. While left < right:

      mid = left + (right - left) / 2

      If isBadVersion(mid):
          right = mid

      Else:
          left = mid + 1

3. Return left.


COMPLETE OPTIMAL CODE:

class Solution {
public:
    int firstBadVersion(int n) {

        int left = 1;
        int right = n;

        while (left < right) {

            int mid = left + (right - left) / 2;

            if (isBadVersion(mid)) {
                right = mid;
            }
            else {
                left = mid + 1;
            }
        }

        return left;
    }
};


TIME COMPLEXITY:

O(log n)

The search space is divided approximately in half
after every API call.

SPACE COMPLEXITY:

O(1)

Only a few variables are used.


============================================================
DRY RUN
============================================================

INPUT:

n = 5
First bad version = 4

Initial:

left = 1
right = 5

ITERATION 1:

mid = 1 + (5 - 1) / 2
mid = 3

isBadVersion(3) = false

Version 3 is GOOD.

Update:

left = mid + 1
left = 4

Current range:

[4, 5]

ITERATION 2:

mid = 4 + (5 - 4) / 2
mid = 4

isBadVersion(4) = true

Version 4 is BAD.

Update:

right = mid
right = 4

Current range:

[4, 4]

LOOP TERMINATES:

left == right == 4

FINAL OUTPUT:

4


============================================================
INTERVIEW NOTES
============================================================

PATTERN:

Binary Search on Answer / Monotonic Binary Search.

KEY OBSERVATIONS:

1. All versions before the first bad version are good.

2. All versions from the first bad version onward
   are bad.

3. The condition is monotonic.

4. We need the FIRST position satisfying the condition.

5. Use left < right to avoid unnecessary iterations.

6. Use:
   mid = left + (right - left) / 2

   This avoids potential integer overflow.

COMMON MISTAKES:

1. Using right = mid - 1 when mid is bad.

   This may discard the first bad version itself.

2. Using left = mid instead of mid + 1 when mid
   is good.

   This can cause an infinite loop.

3. Using (left + right) / 2, which can overflow
   for large values.

4. Forgetting that the answer can be version 1.

5. Making unnecessary API calls.

WHEN TO USE THIS APPROACH:

Use Binary Search when:

1. Data follows a sorted or monotonic property.
2. You need the first or last occurrence of a condition.
3. The search space can be divided into two parts.
4. Linear checking is too expensive.

RELATED PROBLEMS:

- LeetCode 35: Search Insert Position
- LeetCode 34: Find First and Last Position
- LeetCode 704: Binary Search
- LeetCode 153: Find Minimum in Rotated Sorted Array
- LeetCode 374: Guess Number Higher or Lower

FINAL TAKEAWAY:

The problem is not about checking every version.

It is about finding the FIRST bad position in
a monotonic sequence.

Binary Search reduces the API calls from O(n)
to O(log n).

Time Complexity: O(log n)
Space Complexity: O(1)

============================================================
*/
