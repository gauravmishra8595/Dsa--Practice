#include <bits/stdc++.h>
using namespace std;
class Solution
{
public:
    int minDeletion(string s, int k)
    {
        vector<int> freq(26, 0);
        for (char ch : s)
        {
            freq[ch - 'a']++;
        }
        vector<int> counts;
        for (int f : freq)
        {
            if (f > 0)
            {
                counts.push_back(f);
            }
        }

        int distinct = counts.size();
        if (distinct <= k)
        {
            return 0;
        }
        sort(counts.begin(), counts.end());

        int deletions = 0;
        int removeCount = distinct - k;

        for (int i = 0; i < removeCount; i++)
        {
            deletions += counts[i];
        }

        return deletions;
    }
};

int main()
{
    Solution sol;

    string s;
    int k;

    cin >> s >> k;

    cout << sol.minDeletion(s, k) << endl;

    return 0;
}
/*

============================================================
        LEETCODE 3545: MINIMUM DELETIONS FOR AT MOST
                       K DISTINCT CHARACTERS
============================================================

PROBLEM STATEMENT:

Given a string s consisting of lowercase English letters
and an integer k.

Delete some characters (possibly none) such that the
number of distinct characters in the resulting string
is at most k.

Return the minimum number of deletions required.

Example:
Input:  s = "abc", k = 2
Output: 1

Constraints:
1 <= s.length <= 16
1 <= k <= 16
s contains only lowercase English letters.


============================================================
EXAMPLE
============================================================

Example 1:
Input: s = "abc", k = 2
Output: 1

Explanation:
Frequencies:
a = 1
b = 1
c = 1

We need to remove one distinct character.

Delete 'c'.

Remaining string = "ab"
Distinct characters = 2

Answer = 1


Example 2:
Input: s = "aabb", k = 2
Output: 0

Explanation:
a = 2
b = 2

Already contains only 2 distinct characters.

Answer = 0


Example 3:
Input: s = "yyyzz", k = 1
Output: 2

Explanation:
y = 3
z = 2

We need to remove one distinct character.

Delete all occurrences of 'z'.

Remaining string = "yyy"

Answer = 2


============================================================
BRUTE FORCE APPROACH
============================================================

1. IDEA:

Suppose there are m distinct characters.

We need to keep at most k distinct characters.

Try every possible subset of characters that can be
kept in the resulting string.

For each subset:
    1. Calculate how many characters must be deleted.
    2. Calculate the total deletion cost.
    3. Update the minimum answer.

We can represent each subset using a bitmask.

There are 2^m possible subsets.

This approach explores all possible combinations.


2. PSEUDO CODE:

function minDeletion(s, k):

    count frequency of every character

    extract frequencies of distinct characters

    m = number of distinct characters

    answer = infinity

    for mask from 0 to (1 << m) - 1:

        kept = number of set bits in mask

        if kept > k:
            continue

        deletions = 0

        for i from 0 to m-1:

            if character i is not selected:
                deletions += frequency[i]

        answer = min(answer, deletions)

    return answer


3. COMPLETE BRUTE FORCE CODE:

    int bruteForce(string s, int k) {

        vector<int> freq(26, 0);

        for (char ch : s) {
            freq[ch - 'a']++;
        }

        vector<int> counts;

        for (int f : freq) {
            if (f > 0) {
                counts.push_back(f);
            }
        }

        int m = counts.size();
        int ans = INT_MAX;

        // Try every possible subset
        for (int mask = 0; mask < (1 << m); mask++) {

            int kept = __builtin_popcount(mask);

            if (kept > k) {
                continue;
            }

            int deletions = 0;

            for (int i = 0; i < m; i++) {

                // If character is not selected,
                // delete all its occurrences
                if (!(mask & (1 << i))) {
                    deletions += counts[i];
                }
            }

            ans = min(ans, deletions);
        }

        return ans;
    }


4. TIME COMPLEXITY:

Let m = number of distinct characters.

Number of subsets = 2^m.

Checking each subset takes O(m).

Time Complexity = O(n + m * 2^m)

Space Complexity = O(m)

Note:
This approach is exponential and unnecessary.


============================================================
OPTIMAL APPROACH
============================================================

1. OBSERVATION:

The important observation is:

Deleting only some occurrences of a character does not
reduce the number of distinct characters.

To completely remove a distinct character, we must
delete ALL its occurrences.

Therefore:

Cost of removing a character = its frequency.

Our objective is to remove exactly:

    distinct - k

characters.

To minimize deletions, we should remove the characters
having the smallest frequencies.

This is a GREEDY problem.


2. INTUITION:

Example:

s = "aaabbc"
k = 2

Frequency table:

a = 3
b = 2
c = 1

Distinct characters = 3

Allowed distinct characters = 2

Characters to remove = 3 - 2 = 1

Sorted frequencies:

[1, 2, 3]

Remove the smallest frequency:

Delete character 'c'.

Deletions = 1

Remaining string = "aaabb"

Answer = 1

Why is this optimal?

Removing a character with frequency 1 costs less than
removing a character with frequency 2 or 3.

Therefore, always remove the least frequent characters.


3. PSEUDO CODE:

function minDeletion(s, k):

    create frequency array of size 26

    for each character ch in s:
        freq[ch]++

    counts = frequencies of present characters

    distinct = size(counts)

    if distinct <= k:
        return 0

    sort counts in ascending order

    removeCount = distinct - k

    deletions = 0

    for i from 0 to removeCount - 1:
        deletions += counts[i]

    return deletions


4. COMPLETE OPTIMAL CODE:

    class Solution {
    public:

        int minDeletion(string s, int k) {

            vector<int> freq(26, 0);

            for (char ch : s) {
                freq[ch - 'a']++;
            }

            vector<int> counts;

            for (int f : freq) {
                if (f > 0) {
                    counts.push_back(f);
                }
            }

            int distinct = counts.size();

            if (distinct <= k) {
                return 0;
            }

            sort(counts.begin(), counts.end());

            int deletions = 0;

            int removeCount = distinct - k;

            for (int i = 0; i < removeCount; i++) {
                deletions += counts[i];
            }

            return deletions;
        }
    };


5. TIME COMPLEXITY:

Let:
    n = length of string
    m = number of distinct characters
    Sigma = alphabet size (26)

Frequency counting:
    O(n)

Extracting frequencies:
    O(26)

Sorting:
    O(m log m)

Summing smallest frequencies:
    O(m)

Total Time Complexity:

    O(n + m log m)

Since m <= 26:

    O(n) for fixed alphabet size.

Space Complexity:

    O(26) = O(1)

The frequency array and frequency vector require
constant auxiliary space for a fixed alphabet.


============================================================
DRY RUN WITH EXAMPLE
============================================================

Input:

s = "yyyzz"
k = 1

STEP 1: COUNT FREQUENCIES

Character    Frequency
    y            3
    z            2

STEP 2: COUNT DISTINCT CHARACTERS

distinct = 2

k = 1

STEP 3: CHECK CONDITION

distinct > k

2 > 1

We need to remove:

removeCount = distinct - k
            = 2 - 1
            = 1

STEP 4: SORT FREQUENCIES

Before sorting:

[3, 2]

After sorting:

[2, 3]

STEP 5: REMOVE SMALLEST FREQUENCIES

We need to remove only one character.

deletions = 2

STEP 6: FINAL ANSWER

Remaining character = 'y'

Remaining string = "yyy"

Distinct characters = 1

Minimum deletions = 2


OUTPUT:

2


============================================================
INTERVIEW NOTES
============================================================

1. PATTERN:

Greedy + Frequency Counting + Sorting

Related concepts:
    - Hashing
    - Frequency Array
    - Sorting
    - Greedy Selection
    - Minimum Cost Removal


2. KEY OBSERVATION:

If we want to reduce the number of distinct characters,
we must completely remove some character types.

The cost of removing a character type is its frequency.

Always remove the least frequent characters first.

Remember:

    Minimum deletion cost =
    Sum of the smallest (distinct - k) frequencies.


3. COMMON MISTAKES:

1. Deleting only one occurrence of a character.

   This does not reduce distinct count if other
   occurrences of that character remain.

2. Removing the most frequent characters.

   This increases the deletion cost unnecessarily.

3. Forgetting the condition:

       if (distinct <= k)
           return 0;

4. Sorting in descending order instead of ascending order.

   We need the smallest frequencies first.

5. Removing k characters instead of distinct - k.

   Correct formula:

       removeCount = distinct - k;


4. WHEN TO USE THIS APPROACH:

Use this greedy pattern when:

- You need to remove some categories or types.
- Each category has an associated removal cost.
- You must reduce the number of categories to a limit.
- Removing a category requires paying its complete cost.
- Your objective is to minimize the total removal cost.

General Greedy Rule:

    When choosing which items to eliminate,
    eliminate the cheapest items first,
    provided every item has an independent removal cost.

============================================================
FINAL TAKEAWAY
============================================================

Count frequencies -> Sort ascending -> Remove smallest
(distinct - k) frequencies -> Return their sum.

Pattern to remember:

    FREQUENCY COUNTING + GREEDY + SORTING

============================================================

*/