#include <bits/stdc++.h>
using namespace std;

// Mock LeetCode API for VS Code testing
int BAD_VERSION = 4;

bool isBadVersion(int version) {
    return version >= BAD_VERSION;
}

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

int main() {

    Solution obj;

    BAD_VERSION = 4;
    cout << obj.firstBadVersion(5) << endl;  // 4

    BAD_VERSION = 1;
    cout << obj.firstBadVersion(1) << endl;  // 1

    BAD_VERSION = 7;
    cout << obj.firstBadVersion(10) << endl; // 7

    BAD_VERSION = 10;
    cout << obj.firstBadVersion(10) << endl; // 10

    BAD_VERSION = 2;
    cout << obj.firstBadVersion(2) << endl;  // 2

    return 0;
}

/*
============================================================
          LEETCODE 278: FIRST BAD VERSION
============================================================

PROBLEM STATEMENT:

You are given n versions numbered from 1 to n.

One version is bad, and all versions after that
version are also bad.

You need to find the first bad version.

You can use the API:

isBadVersion(version)

Returns:
true  -> Version is bad.
false -> Version is good.

Find the first bad version while minimizing API calls.


EXAMPLE:

Input:
n = 5
First bad version = 4

Output:
4

Explanation:

Version 1 -> Good
Version 2 -> Good
Version 3 -> Good
Version 4 -> Bad
Version 5 -> Bad

The first bad version is 4.


============================================================
BRUTE FORCE APPROACH
============================================================

IDEA:

Check every version starting from 1.

If isBadVersion(i) returns true,
return that version immediately.

PSEUDOCODE:

1. Run a loop from i = 1 to n.

2. Check isBadVersion(i).

3. If true:
      Return i.

4. If no bad version is found:
      Return -1.


COMPLETE BRUTE FORCE CODE:

int firstBadVersion(int n) {

    for (int i = 1; i <= n; i++) {

        if (isBadVersion(i)) {
            return i;
        }
    }

    return -1;
}


TIME COMPLEXITY:

O(n)

In the worst case, all versions are checked.

SPACE COMPLEXITY:

O(1)

No additional data structure is required.


============================================================
OPTIMAL APPROACH: BINARY SEARCH
============================================================

OBSERVATION:

Versions follow a monotonic pattern:

GOOD GOOD GOOD BAD BAD BAD

Once a version becomes bad, all subsequent versions
are also bad.

Therefore, Binary Search can be applied.


INTUITION:

Instead of checking every version, check the middle
version.

There are two possible cases:

CASE 1: MIDDLE VERSION IS BAD

If isBadVersion(mid) returns true:

The first bad version can be mid itself
or somewhere before mid.

Therefore:

right = mid;


CASE 2: MIDDLE VERSION IS GOOD

If isBadVersion(mid) returns false:

The first bad version must be after mid.

Therefore:

left = mid + 1;


Continue until:

left == right

That position is the first bad version.


PSEUDOCODE:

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


TIME COMPLEXITY:

O(log n)

The search space becomes approximately half
after every iteration.

SPACE COMPLEXITY:

O(1)

Only a few variables are used.


============================================================
DRY RUN
============================================================

INPUT:

n = 5
First bad version = 4

INITIAL:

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


TERMINATION:

left == right

left = 4

FINAL OUTPUT:

4


============================================================
INTERVIEW NOTES
============================================================

PATTERN:

Binary Search on Answer
Monotonic Binary Search
First True / Lower Bound


KEY OBSERVATIONS:

1. All versions before the first bad version are good.

2. All versions from the first bad version onward
   are bad.

3. The condition is monotonic.

4. We need the first position where the condition
   becomes true.

5. Binary Search reduces API calls from O(n)
   to O(log n).


COMMON MISTAKES:

1. Using right = mid - 1 when mid is bad.

   This can skip the actual first bad version.

2. Using left = mid when mid is good.

   This can cause an infinite loop.

3. Using (left + right) / 2.

   It can cause integer overflow.

4. Defining isBadVersion() again in LeetCode.

   LeetCode already provides this API.

5. Forgetting that the first version itself
   can be bad.


WHEN TO USE:

Use this approach when:

1. The search condition is monotonic.
2. You need the first occurrence of a condition.
3. The search space can be divided into two parts.
4. Linear searching is too expensive.


RELATED LEETCODE PROBLEMS:

- 35: Search Insert Position
- 34: Find First and Last Position
- 704: Binary Search
- 374: Guess Number Higher or Lower
- 153: Find Minimum in Rotated Sorted Array


IMPORTANT SUBMISSION DIFFERENCE:

FOR VS CODE:

Use:
- #include<bits/stdc++.h>
- Global mock isBadVersion()
- Solution class
- main()

FOR LEETCODE:

Submit only the Solution class.

Do not include:
- BAD_VERSION
- Mock isBadVersion()
- main()

FINAL COMPLEXITY:

Time Complexity: O(log n)
Space Complexity: O(1)

============================================================
*/
