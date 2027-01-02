#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int secondHighest(string s) {

        int largest = -1;
        int secondLargest = -1;

        for (char ch : s) {

            if (ch >= '0' && ch <= '9') {

                int digit = ch - '0';

                if (digit > largest) {
                    secondLargest = largest;
                    largest = digit;
                }
                else if (digit < largest && digit > secondLargest) {
                    secondLargest = digit;
                }
            }
        }

        return secondLargest;
    }
};

int main() {

    Solution obj;

    string s1 = "dfa12321afd";
    cout << obj.secondHighest(s1) << endl; // 2

    string s2 = "abc1111";
    cout << obj.secondHighest(s2) << endl; // -1

    string s3 = "abc";
    cout << obj.secondHighest(s3) << endl; // -1

    string s4 = "9876543210";
    cout << obj.secondHighest(s4) << endl; // 8

    string s5 = "1122334455";
    cout << obj.secondHighest(s5) << endl; // 4

    string s6 = "999999888";
    cout << obj.secondHighest(s6) << endl; // 8

    string s7 = "0123456789";
    cout << obj.secondHighest(s7) << endl; // 8

    return 0;
}

/*
============================================================
       LEETCODE 1796: SECOND LARGEST DIGIT IN A STRING
============================================================

PROBLEM STATEMENT:

You are given an alphanumeric string s.

An alphanumeric string consists of:
1. Lowercase English letters.
2. Numerical digits (0-9).

Return the SECOND LARGEST DISTINCT numerical digit
that appears in the string.

If the second largest distinct digit does not exist,
return -1.

IMPORTANT:
Repeated digits are counted only once.

EXAMPLE 1:

Input:
s = "dfa12321afd"

Output:
2

Explanation:

Digits present = {1, 2, 3}

Largest digit = 3
Second largest digit = 2


EXAMPLE 2:

Input:
s = "abc1111"

Output:
-1

Explanation:

Distinct digits = {1}

There is no second largest distinct digit.


============================================================
BRUTE FORCE APPROACH
============================================================

IDEA:

1. Traverse the string.
2. Extract all numerical digits.
3. Store distinct digits in a set.
4. Sort the distinct digits in descending order.
5. Return the second element.
6. If fewer than two distinct digits exist,
   return -1.

PSEUDOCODE:

1. Create an empty set.

2. Traverse every character in s:

      If character is a digit:
          Convert it into an integer.
          Insert it into the set.

3. If set size is less than 2:
      Return -1.

4. Convert set into a vector.

5. Sort vector in descending order.

6. Return vector[1].


COMPLETE BRUTE FORCE CODE:

int secondHighest(string s) {

    set<int, greater<int>> digits;

    for (char ch : s) {

        if (ch >= '0' && ch <= '9') {

            digits.insert(ch - '0');
        }
    }

    if (digits.size() < 2) {
        return -1;
    }

    auto it = digits.begin();
    ++it;

    return *it;
}


TIME COMPLEXITY:

O(n + 10 log 10)

n = Length of the string.

At most 10 distinct numerical digits can exist.

SPACE COMPLEXITY:

O(1)

At most 10 distinct digits are stored.


============================================================
OPTIMAL APPROACH: SINGLE PASS
============================================================

OBSERVATION:

There are only 10 possible numerical digits:

0 1 2 3 4 5 6 7 8 9

We only need to maintain:

1. largest
2. secondLargest

We do not need sorting or any extra data structure.


INTUITION:

Initially:

largest = -1
secondLargest = -1

Traverse the string character by character.

CASE 1: CURRENT CHARACTER IS A LETTER

Ignore it.

CASE 2: CURRENT CHARACTER IS A DIGIT

Convert it into an integer:

digit = ch - '0'

Now compare it with largest and secondLargest.


CASE A: digit > largest

A new largest digit is found.

Update:

secondLargest = largest
largest = digit


CASE B: digit < largest AND digit > secondLargest

The current digit is smaller than the largest
but greater than the second largest.

Update:

secondLargest = digit


CASE C: DUPLICATE OR SMALLER DIGIT

Do nothing.

This ensures that only distinct digits are considered.


PSEUDOCODE:

1. Initialize:

      largest = -1
      secondLargest = -1

2. Traverse every character in s:

      If character is a digit:

          digit = ch - '0'

          If digit > largest:

              secondLargest = largest
              largest = digit

          Else if digit < largest AND
                  digit > secondLargest:

              secondLargest = digit

3. Return secondLargest.


COMPLETE OPTIMAL CODE:

int secondHighest(string s) {

    int largest = -1;
    int secondLargest = -1;

    for (char ch : s) {

        if (ch >= '0' && ch <= '9') {

            int digit = ch - '0';

            if (digit > largest) {

                secondLargest = largest;
                largest = digit;
            }

            else if (digit < largest &&
                     digit > secondLargest) {

                secondLargest = digit;
            }
        }
    }

    return secondLargest;
}


TIME COMPLEXITY:

O(n)

Only one traversal of the string is required.

SPACE COMPLEXITY:

O(1)

Only two integer variables are maintained.


============================================================
DRY RUN 1
============================================================

INPUT:

s = "dfa12321afd"

Initially:

largest = -1
secondLargest = -1

| Character | Digit | largest | secondLargest |
|-----------|-------|---------|---------------|
| d | No | -1 | -1 |
| f | No | -1 | -1 |
| a | No | -1 | -1 |
| 1 | Yes | 1 | -1 |
| 2 | Yes | 2 | 1 |
| 3 | Yes | 3 | 2 |
| 2 | Yes | 3 | 2 |
| 1 | Yes | 3 | 2 |
| a | No | 3 | 2 |
| f | No | 3 | 2 |
| d | No | 3 | 2 |

FINAL:

largest = 3
secondLargest = 2

OUTPUT:

2


============================================================
DRY RUN 2
============================================================

INPUT:

s = "abc1111"

Initially:

largest = -1
secondLargest = -1

Character 'a' -> Ignore
Character 'b' -> Ignore
Character 'c' -> Ignore

First '1':

digit = 1

1 > -1

largest = 1
secondLargest = -1

Remaining '1':

1 == largest

No update.

FINAL:

largest = 1
secondLargest = -1

OUTPUT:

-1


============================================================
DRY RUN 3
============================================================

INPUT:

s = "9876543210"

Initially:

largest = -1
secondLargest = -1

| Digit | largest | secondLargest |
|-------|---------|---------------|
| 9 | 9 | -1 |
| 8 | 9 | 8 |
| 7 | 9 | 8 |
| 6 | 9 | 8 |
| 5 | 9 | 8 |
| 4 | 9 | 8 |
| 3 | 9 | 8 |
| 2 | 9 | 8 |
| 1 | 9 | 8 |
| 0 | 9 | 8 |

OUTPUT:

8


============================================================
INTERVIEW NOTES
============================================================

PATTERN:

String + Two Variables + Single Traversal.

KEY OBSERVATIONS:

1. We need the second LARGEST DISTINCT digit.

2. Duplicate digits must not be counted again.

3. Letters can be ignored.

4. ASCII conversion:

   digit = ch - '0'

5. Initialize both variables with -1 because
   valid digits range from 0 to 9.

6. A single traversal is sufficient.


COMMON MISTAKES:

1. Counting duplicate digits as separate values.

2. Returning the second occurrence instead of
   the second largest distinct digit.

3. Forgetting strings may contain no digits.

4. Forgetting that 0 is a valid digit.

5. Updating largest without first transferring
   its previous value to secondLargest.

6. Forgetting to check digit < largest when
   updating secondLargest.


WHEN TO USE THIS APPROACH:

Use this technique when:

1. You need the largest and second largest values.
2. You need distinct elements.
3. Sorting is unnecessary.
4. You can maintain the answer while traversing once.


RELATED CONCEPTS:

- String Traversal
- Hash Set
- Distinct Elements
- Greedy Approach
- Maximum and Second Maximum
- ASCII Character Conversion


FINAL COMPLEXITY:

Optimal Approach:

Time Complexity: O(n)
Space Complexity: O(1)

============================================================
*/
