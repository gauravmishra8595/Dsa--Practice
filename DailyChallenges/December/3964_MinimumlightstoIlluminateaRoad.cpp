#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();

        vector<int> diff(n, 0);

        // Mark coverage using difference array
        for (int i = 0; i < n; i++) {
            int v = lights[i];

            if (v > 0) {
                int l = max(0, i - v);
                int r = min(n - 1, i + v);

                diff[l]++;

                if (r + 1 < n) {
                    diff[r + 1]--;
                }
            }
        }

        int coverage = 0;
        int cnt = 0;
        int ans = 0;

        // Find consecutive uncovered positions
        for (int i = 0; i < n; i++) {
            coverage += diff[i];

            if (coverage == 0) {
                cnt++;
            } 
            else {
                ans += (cnt + 2) / 3;
                cnt = 0;
            }
        }

        ans += (cnt + 2) / 3;

        return ans;
    }
};

int main() {
    Solution obj;

    vector<int> lights1 = {0, 0, 0, 0};
    vector<int> lights2 = {0, 0, 0, 2, 0};
    vector<int> lights3 = {1, 0, 0, 0, 1};

    cout << obj.minLights(lights1) << endl; // 2
    cout << obj.minLights(lights2) << endl; // 1
    cout << obj.minLights(lights3) << endl; // 1

    return 0;
}

/*
============================================================
  LEETCODE 3964: MINIMUM LIGHTS TO ILLUMINATE A ROAD
============================================================

PROBLEM STATEMENT:

You are given an integer array lights of length n.

Positions range from 0 to n-1.

For every position i:

1. If lights[i] = v and v > 0:
   A working bulb exists at position i.

   It illuminates:
   [max(0, i-v), min(n-1, i+v)]

2. If lights[i] = 0:
   No working bulb exists at position i.

You can install additional bulbs at any position j.

Each additional bulb illuminates:
[max(0, j-1), min(n-1, j+1)]

Return the minimum number of additional bulbs required
to illuminate every position.

CONSTRAINTS:

1 <= n <= 10^5
0 <= lights[i] <= n


EXAMPLE:

Input:
lights = [0, 0, 0, 0]

Output:
2

Explanation:

Install an additional bulb at position 1:
Illuminates positions [0, 1, 2].

Install another bulb at position 3:
Illuminates positions [2, 3].

All positions become illuminated.

Answer = 2.


============================================================
BRUTE FORCE APPROACH
============================================================

IDEA:

Maintain an array representing whether each position
is illuminated.

For every existing bulb:

1. Calculate its left boundary.
2. Calculate its right boundary.
3. Mark every position in that range as illuminated.

After processing all existing bulbs:

Find consecutive uncovered positions.

Each additional bulb can illuminate at most 3 consecutive
positions.

Therefore, for a consecutive uncovered segment of length k,
the minimum number of additional bulbs is:

ceil(k / 3)

Using integer arithmetic:

(k + 2) / 3

PSEUDO CODE:

1. Create covered[n] initialized with false.

2. For every position i:
      If lights[i] > 0:
          l = max(0, i - lights[i])
          r = min(n-1, i + lights[i])

          For j from l to r:
              covered[j] = true

3. Initialize ans = 0 and cnt = 0.

4. Traverse covered:
      If covered[i] == false:
          cnt++
      Else:
          ans += (cnt + 2) / 3
          cnt = 0

5. Add remaining uncovered segment:
      ans += (cnt + 2) / 3

6. Return ans.


COMPLETE BRUTE FORCE CODE:

class Solution {
public:
    int minLights(vector<int>& lights) {

        int n = lights.size();

        vector<bool> covered(n, false);

        for (int i = 0; i < n; i++) {

            int v = lights[i];

            if (v > 0) {

                int l = max(0, i - v);
                int r = min(n - 1, i + v);

                for (int j = l; j <= r; j++) {
                    covered[j] = true;
                }
            }
        }

        int ans = 0;
        int cnt = 0;

        for (int i = 0; i < n; i++) {

            if (!covered[i]) {
                cnt++;
            }
            else {
                ans += (cnt + 2) / 3;
                cnt = 0;
            }
        }

        ans += (cnt + 2) / 3;

        return ans;
    }
};


TIME COMPLEXITY:

O(n^2)

In the worst case, every existing bulb can illuminate
O(n) positions.

SPACE COMPLEXITY:

O(n)

For storing the covered array.


============================================================
OPTIMAL APPROACH
============================================================

OBSERVATION:

Every existing bulb illuminates a continuous range.

For a bulb at position i with radius v:

Left boundary  = max(0, i-v)
Right boundary = min(n-1, i+v)

We need to efficiently determine which positions
are illuminated.

Instead of marking every position individually,
use a DIFFERENCE ARRAY.

IMPORTANT OBSERVATION:

For every uncovered position, an additional bulb can
cover at most 3 consecutive positions.

Therefore, if a continuous uncovered segment has length k:

Minimum additional bulbs = ceil(k/3)

Integer formula:

(k + 2) / 3


INTUITION:

PART 1: DIFFERENCE ARRAY

For every existing bulb covering [l, r]:

diff[l]++;

if (r+1 < n)
    diff[r+1]--;

This records the beginning and ending of a coverage range.

PART 2: PREFIX SUM

Calculate the running prefix sum:

coverage += diff[i];

If coverage > 0:
Position i is illuminated.

If coverage == 0:
Position i is uncovered.

PART 3: GREEDY

Count consecutive uncovered positions.

Suppose:

Uncovered segment = [0, 1, 2, 3, 4]

Length = 5

One additional bulb covers at most 3 positions.

Required bulbs:

ceil(5/3) = 2

Formula:

(k + 2) / 3

Add this result whenever an illuminated position
ends the uncovered segment.

Finally, process the remaining segment.


PSEUDO CODE:

1. n = lights.size()

2. Create diff[n] initialized with 0.

3. For i from 0 to n-1:

      If lights[i] > 0:

          l = max(0, i-lights[i])
          r = min(n-1, i+lights[i])

          diff[l]++

          If r+1 < n:
              diff[r+1]--

4. Initialize:
      coverage = 0
      cnt = 0
      ans = 0

5. Traverse positions:

      coverage += diff[i]

      If coverage == 0:
          cnt++
      Else:
          ans += (cnt+2)/3
          cnt = 0

6. Process remaining uncovered positions:

      ans += (cnt+2)/3

7. Return ans.


COMPLETE OPTIMAL CODE:

class Solution {
public:
    int minLights(vector<int>& lights) {

        int n = lights.size();

        vector<int> diff(n, 0);

        for (int i = 0; i < n; i++) {

            int v = lights[i];

            if (v > 0) {

                int l = max(0, i - v);
                int r = min(n - 1, i + v);

                diff[l]++;

                if (r + 1 < n) {
                    diff[r + 1]--;
                }
            }
        }

        int coverage = 0;
        int cnt = 0;
        int ans = 0;

        for (int i = 0; i < n; i++) {

            coverage += diff[i];

            if (coverage == 0) {
                cnt++;
            }
            else {
                ans += (cnt + 2) / 3;
                cnt = 0;
            }
        }

        ans += (cnt + 2) / 3;

        return ans;
    }
};


TIME COMPLEXITY:

O(n)

1. Difference array construction: O(n)
2. Prefix sum traversal: O(n)
3. Counting uncovered segments: O(n)

Total = O(n)

SPACE COMPLEXITY:

O(n)

Difference array requires O(n) extra space.


============================================================
DRY RUN WITH EXAMPLE
============================================================

Input:

lights = [0, 0, 0, 2, 0]

n = 5

STEP 1: PROCESS EXISTING BULBS

Position 0:
lights[0] = 0
No bulb.

Position 1:
lights[1] = 0
No bulb.

Position 2:
lights[2] = 0
No bulb.

Position 3:
lights[3] = 2

Left boundary:
max(0, 3-2) = 1

Right boundary:
min(4, 3+2) = 4

Existing bulb covers:

[1, 2, 3, 4]

Update:

diff[1]++
diff[5]-- is outside the array, so ignore it.

STEP 2: DIFFERENCE ARRAY

Initial diff:

[0, 0, 0, 0, 0]

After update:

[0, 1, 0, 0, 0]

STEP 3: PREFIX SUM

Position     diff[i]     coverage     Status

0               0            0         Uncovered
1               1            1         Covered
2               0            1         Covered
3               0            1         Covered
4               0            1         Covered

Uncovered positions:

[0]

STEP 4: GREEDY

Uncovered segment length:

k = 1

Additional bulbs required:

(k + 2) / 3

= (1 + 2) / 3

= 1

FINAL ANSWER:

1


============================================================
ANOTHER DRY RUN
============================================================

Input:

lights = [0, 0, 0, 0]

No existing working bulbs.

All positions are uncovered:

[0, 1, 2, 3]

Uncovered segment length:

k = 4

Required additional bulbs:

(k + 2) / 3

= (4 + 2) / 3

= 2

Output:

2


============================================================
INTERVIEW NOTES
============================================================

PATTERN:

Difference Array + Prefix Sum + Greedy.

KEY OBSERVATION:

1. Existing bulbs illuminate continuous ranges.
2. Difference arrays efficiently represent range updates.
3. Prefix sum determines whether a position is covered.
4. Every additional bulb covers at most 3 consecutive
   uncovered positions.
5. A segment of length k requires:

   (k + 2) / 3

COMMON MISTAKES:

1. Forgetting to clamp the left boundary to 0.
2. Forgetting to clamp the right boundary to n-1.
3. Using diff[r]-- instead of diff[r+1]--.
4. Accessing diff[n] when r = n-1.
5. Forgetting to process the final uncovered segment.
6. Counting covered positions as uncovered.
7. Using floating-point ceil instead of integer formula.
8. Forgetting that additional bulbs illuminate 3 positions,
   not 1 position.

WHEN TO USE THIS APPROACH:

Use Difference Array + Prefix Sum when:

1. Multiple range updates are given.
2. You need to know the final coverage at every index.
3. Directly updating every element is too expensive.
4. The array size is large.
5. The problem contains continuous intervals.

Use Greedy when:

1. You need to cover consecutive uncovered positions.
2. Each additional operation covers a fixed maximum
   number of consecutive positions.
3. You want the minimum number of operations.

RELATED LEETCODE PATTERNS:

- Difference Array
- Prefix Sum
- Range Updates
- Greedy
- Interval Coverage

FINAL TAKEAWAY:

Existing bulbs:
Difference Array + Prefix Sum

Missing coverage:
Greedy

For every uncovered segment of length k:

Minimum additional bulbs = (k + 2) / 3

FINAL COMPLEXITY:

Time: O(n)
Space: O(n)

============================================================
*/
