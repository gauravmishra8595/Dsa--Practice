#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> pos;
        for (int i = 0; i < nums.size(); i++) {
            pos[nums[i]] = i;
        }
        for (auto &op : operations) {
            int x = op[0];
            int y = op[1];

            int idx = pos[x];

            nums[idx] = y;

            pos.erase(x);
            pos[y] = idx;
        }

        return nums;
    }
};

int main() {
    Solution sol;

    vector<int> nums = {1, 2, 4, 6};

    vector<vector<int>> operations = {
        {1, 3},
        {4, 7},
        {6, 1}
    };

    vector<int> ans = sol.arrayChange(nums, operations);

    cout << "Final Array: ";
    for (int x : ans) {
        cout << x << " ";
    }
    cout << endl;

    return 0;
}

/*
============================================================
                LEETCODE 2295
             REPLACE ELEMENTS IN AN ARRAY
============================================================

1. PROBLEM STATEMENT
--------------------

You are given a 0-indexed array nums consisting of distinct
integers.

You are also given a 2D integer array operations where
operations[i] = [x, y].

For each operation:
- Find the element x in nums.
- Replace x with y.

Return the final array after performing all operations.

It is guaranteed that:
- Every x exists in nums.
- Every y does not exist in nums before the operation.

------------------------------------------------------------
2. EXAMPLE
------------------------------------------------------------

Input:
nums = [1, 2, 4, 6]

operations = [[1, 3], [4, 7], [6, 1]]

Output:
[3, 2, 7, 1]

Explanation:

Operation 1: Replace 1 with 3
[1, 2, 4, 6] -> [3, 2, 4, 6]

Operation 2: Replace 4 with 7
[3, 2, 4, 6] -> [3, 2, 7, 6]

Operation 3: Replace 6 with 1
[3, 2, 7, 6] -> [3, 2, 7, 1]

------------------------------------------------------------
3. BRUTE FORCE APPROACH
------------------------------------------------------------

IDEA:
-----

For every operation [x, y]:

1. Traverse the entire array.
2. Find the position of x.
3. Replace x with y.
4. Continue with the next operation.

This directly simulates the problem.

PSEUDO CODE:
------------

function arrayChange(nums, operations):

    for each operation [x, y]:

        for i from 0 to n-1:

            if nums[i] == x:
                nums[i] = y
                break

    return nums


COMPLETE BRUTE FORCE CODE:
--------------------------

    vector<int> arrayChange(vector<int>& nums,
                            vector<vector<int>>& operations) {

        for (auto &op : operations) {

            int x = op[0];
            int y = op[1];

            for (int i = 0; i < nums.size(); i++) {

                if (nums[i] == x) {
                    nums[i] = y;
                    break;
                }
            }
        }

        return nums;
    }


TIME COMPLEXITY:
----------------

Let:
n = size of nums
m = number of operations

For every operation, we may traverse the entire array.

Time Complexity = O(n * m)


SPACE COMPLEXITY:
-----------------

O(1) auxiliary space.

No extra data structure is used.


------------------------------------------------------------
4. OPTIMAL APPROACH
------------------------------------------------------------

OBSERVATION:
------------

We need to find the position of x quickly for every operation.

Searching the array linearly takes O(n).

Instead, we can maintain a HashMap:

number -> index

This allows us to find the position of any number in
O(1) average time.


INTUITION:
----------

Initially, store the position of every element in an
unordered_map.

Example:

nums = [1, 2, 4, 6]

pos = {
    1 : 0,
    2 : 1,
    4 : 2,
    6 : 3
}

Consider operation [1, 3]:

1. Find the index of 1 using pos[1].
2. Replace nums[index] with 3.
3. Remove the old mapping for 1.
4. Add the new mapping 3 -> index.

Updated:

nums = [3, 2, 4, 6]

pos = {
    3 : 0,
    2 : 1,
    4 : 2,
    6 : 3
}

Repeat this process for all operations.

The array positions never change, only the values change.


PSEUDO CODE:
------------

function arrayChange(nums, operations):

    create hashmap pos

    for i from 0 to n-1:
        pos[nums[i]] = i

    for each operation [x, y]:

        idx = pos[x]

        nums[idx] = y

        erase pos[x]

        pos[y] = idx

    return nums


COMPLETE OPTIMAL CODE:
----------------------

    vector<int> arrayChange(vector<int>& nums,
                            vector<vector<int>>& operations) {

        unordered_map<int, int> pos;

        for (int i = 0; i < nums.size(); i++) {
            pos[nums[i]] = i;
        }

        for (auto &op : operations) {

            int x = op[0];
            int y = op[1];

            int idx = pos[x];

            nums[idx] = y;

            pos.erase(x);
            pos[y] = idx;
        }

        return nums;
    }


TIME COMPLEXITY:
----------------

Building the hashmap: O(n)

Processing each operation: O(1) average

For m operations: O(m) average

Total Time Complexity:

O(n + m) average


SPACE COMPLEXITY:
-----------------

HashMap stores n elements.

Space Complexity = O(n)


------------------------------------------------------------
5. DRY RUN WITH EXAMPLE
------------------------------------------------------------

Initial:

nums = [1, 2, 4, 6]

HashMap:

1 -> 0
2 -> 1
4 -> 2
6 -> 3


OPERATION 1: [1, 3]
------------------

x = 1
y = 3

idx = pos[1] = 0

nums[0] = 3

Remove 1 from hashmap.
Insert 3 -> 0.

Array:
[3, 2, 4, 6]

HashMap:
3 -> 0
2 -> 1
4 -> 2
6 -> 3


OPERATION 2: [4, 7]
------------------

x = 4
y = 7

idx = pos[4] = 2

nums[2] = 7

Remove 4 from hashmap.
Insert 7 -> 2.

Array:
[3, 2, 7, 6]

HashMap:
3 -> 0
2 -> 1
7 -> 2
6 -> 3


OPERATION 3: [6, 1]
------------------

x = 6
y = 1

idx = pos[6] = 3

nums[3] = 1

Remove 6 from hashmap.
Insert 1 -> 3.

Array:
[3, 2, 7, 1]

HashMap:
3 -> 0
2 -> 1
7 -> 2
1 -> 3


FINAL ANSWER:
-------------

[3, 2, 7, 1]


------------------------------------------------------------
6. INTERVIEW NOTES
------------------------------------------------------------

PATTERN:
--------

Hashing + Array Simulation

KEY OBSERVATION:
----------------

The positions of elements never change.

Only their values change.

Therefore, maintain a mapping:

value -> index

This avoids repeatedly searching the array.


COMMON MISTAKES:
----------------

1. Forgetting to update the hashmap after replacement.

2. Forgetting to erase the old value x.

3. Updating the hashmap but forgetting to update nums.

4. Using a linear search for every operation,
   resulting in O(n * m) complexity.

5. Assuming the index changes after replacement.
   The index remains the same.


WHEN TO USE THIS APPROACH:
--------------------------

Use HashMap + Array when:

1. You repeatedly need to find an element's position.
2. Array elements are distinct.
3. Elements are replaced or updated frequently.
4. You need fast average O(1) lookups.

Similar patterns appear in problems involving:

- Dynamic value replacement
- Maintaining value-to-index mappings
- Frequent lookup and update operations
- Array simulation with hashing

============================================================
FINAL COMPLEXITY
============================================================

Brute Force:
Time  : O(n * m)
Space : O(1)

Optimal:
Time  : O(n + m) average
Space : O(n)

============================================================
                    END OF NOTES
============================================================
*/