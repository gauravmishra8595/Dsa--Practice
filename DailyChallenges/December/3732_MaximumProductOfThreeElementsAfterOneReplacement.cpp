#include <bits/stdc++.h>
using namespace std;
class Solution
{
public:
    long long maxProduct(vector<int> &nums)
    {
        long long max1 = 0, max2 = 0;
        for (int num : nums)
        {
            long long x = abs((long long)num);
            if (x >= max1)
            {
                max2 = max1;
                max1 = x;
            }
            else if (x > max2)
            {
                max2 = x;
            }
        }
        return max1 * max2 * 100000LL;
    }
};
int main()
{
    Solution sol;
    vector<int> nums = {-5, 7, 0};
    cout << sol.maxProduct(nums) << endl;
    return 0;
}
/*
============================================================
             LEETCODE 3732
    MAXIMUM PRODUCT OF THREE ELEMENTS
          AFTER ONE REPLACEMENT
============================================================

1. PROBLEM STATEMENT
--------------------

Given an integer array nums.

We must replace EXACTLY one element with any integer
in the range [-10^5, 10^5].

After replacement, select three elements at distinct
indices such that their product is maximum.

Return the maximum possible product.

Example:

Input:
nums = [-5, 7, 0]

Output:
3500000

Explanation:
Replace 0 with -100000.

Product = (-5) * 7 * (-100000)
        = 3500000


============================================================
2. BRUTE FORCE APPROACH
============================================================

IDEA:
-----

1. Try replacing every index.
2. For each index, try both extreme values:
   +100000 and -100000.
3. Calculate the product of every possible triplet.
4. Update the maximum answer.

Why only extreme values?

The product is linear with respect to the replaced
element when the other two elements are fixed.

Therefore, an optimal replacement can be chosen
from either -100000 or +100000.

PSEUDO CODE:
------------

ans = -infinity

for replacementIndex = 0 to n-1:

    original = nums[replacementIndex]

    for replacementValue in {-100000, +100000}:

        nums[replacementIndex] = replacementValue

        for i = 0 to n-1:
            for j = i+1 to n-1:
                for k = j+1 to n-1:

                    product = nums[i] * nums[j] * nums[k]

                    ans = max(ans, product)

        nums[replacementIndex] = original

return ans


COMPLETE BRUTE FORCE CODE:
--------------------------

class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        int n = nums.size();

        long long ans = LLONG_MIN;

        for (int idx = 0; idx < n; idx++) {

            int original = nums[idx];

            for (int val : {-100000, 100000}) {

                nums[idx] = val;

                for (int i = 0; i < n; i++) {
                    for (int j = i + 1; j < n; j++) {
                        for (int k = j + 1; k < n; k++) {

                            long long product =
                                1LL * nums[i] *
                                nums[j] * nums[k];

                            ans = max(ans, product);
                        }
                    }
                }
            }

            nums[idx] = original;
        }

        return ans;
    }
};


TIME COMPLEXITY:
----------------

O(n^4)

n replacement indices * O(n^3) triplets.

SPACE COMPLEXITY:
-----------------

O(1)

Only constant extra variables are used.


============================================================
3. OPTIMAL APPROACH
============================================================

OBSERVATION:
------------

We can replace exactly one element with either:

+100000 or -100000.

To maximize the product, we need to select the
TWO elements having the maximum absolute values.

Suppose the two selected elements are:

a and b

We can choose the sign of the replacement to make
the final product positive.

Therefore:

Answer = |a| * |b| * 100000


INTUITION:
----------

Consider:

nums = [-5, 7, 0]

Absolute values:

5, 7, 0

Two maximum absolute values:

7 and 5

We can replace the third element with -100000.

Product:

7 * (-5) * (-100000)

= 3500000

Notice that we do not need sorting.

We only need to maintain the two largest absolute
values while traversing the array.

Maintain:

max1 = Largest absolute value

max2 = Second largest absolute value

For every element:

1. Calculate its absolute value.
2. If it is >= max1:
      max2 = max1
      max1 = current

3. Otherwise, if it is > max2:
      max2 = current

Finally:

return max1 * max2 * 100000


PSEUDO CODE:
------------

max1 = 0
max2 = 0

for each num in nums:

    x = abs(num)

    if x >= max1:

        max2 = max1
        max1 = x

    else if x > max2:

        max2 = x

return max1 * max2 * 100000


COMPLETE OPTIMAL CODE:
----------------------

class Solution {
public:
    long long maxProduct(vector<int>& nums) {

        long long max1 = 0;
        long long max2 = 0;

        for (int num : nums) {

            long long x = abs((long long)num);

            if (x >= max1) {

                max2 = max1;
                max1 = x;

            }
            else if (x > max2) {

                max2 = x;
            }
        }

        return max1 * max2 * 100000LL;
    }
};


TIME COMPLEXITY:
----------------

O(n)

Only one traversal of the array.

SPACE COMPLEXITY:
-----------------

O(1)

Only two variables are maintained.


============================================================
4. DRY RUN WITH EXAMPLE
============================================================

Input:

nums = [-5, 7, 0]

Initially:

max1 = 0
max2 = 0

--------------------------------

Iteration 1:

num = -5

x = abs(-5) = 5

5 >= max1

max2 = 0
max1 = 5

Current:

max1 = 5
max2 = 0

--------------------------------

Iteration 2:

num = 7

x = abs(7) = 7

7 >= max1

max2 = 5
max1 = 7

Current:

max1 = 7
max2 = 5

--------------------------------

Iteration 3:

num = 0

x = abs(0) = 0

0 is neither greater than max1
nor greater than max2.

No update.

Final:

max1 = 7
max2 = 5

--------------------------------

Calculate Answer:

ans = max1 * max2 * 100000

ans = 7 * 5 * 100000

ans = 3500000

OUTPUT:

3500000


============================================================
5. INTERVIEW NOTES
============================================================

PATTERN:
--------

Greedy + Array Traversal + Top K Elements

KEY OBSERVATION:
----------------

The maximum product can always be obtained by
taking the two largest absolute values and
multiplying them by 100000.

The replacement sign can always be selected
to make the product positive.

We do not need to consider every triplet.

We do not even need sorting.

COMMON MISTAKES:
----------------

1. Using int instead of long long.

   Product can exceed the int range.

2. Considering only the two largest positive
   elements.

   Negative values can have larger absolute values.

3. Forgetting to use abs().

4. Sorting unnecessarily.

   Two maximum absolute values can be found
   in a single traversal.

5. Using >= incorrectly as > when updating max1.

   Using >= correctly handles duplicate maximum
   absolute values.

6. Forgetting that exactly one replacement is
   required.

   Since n >= 3, we can always choose a third
   distinct index for replacement.

WHEN TO USE THIS APPROACH:
--------------------------

Use this approach when:

1. You need the largest or smallest K elements.
2. Sorting is unnecessary and only a few extrema
   are required.
3. The answer depends on absolute values.
4. You can maintain top K elements in one pass.
5. A greedy choice can be justified mathematically.

============================================================
FINAL COMPLEXITY
============================================================

Approach       Time          Space

Brute Force    O(n^4)        O(1)

Optimal        O(n)          O(1)

============================================================
PATTERN TO REMEMBER:

TOP 2 ABSOLUTE VALUES + GREEDY + ONE PASS

============================================================
*/