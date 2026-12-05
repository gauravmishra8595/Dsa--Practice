#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    string resultingString(string s)
    {
        string st;

        for (char c : s)
        {
            if (!st.empty())
            {
                int diff = abs(st.back() - c);

                if (diff == 1 || diff == 25)
                {
                    st.pop_back();
                    continue;
                }
            }

            st.push_back(c);
        }

        return st;
    }
};

int main()
{
    Solution sol;

    string s;
    cin >> s;

    cout << sol.resultingString(s) << endl;

    return 0;
}

/*
============================================================
        LEETCODE 3561 - RESULTING STRING AFTER
                     ADJACENT REMOVALS
============================================================

PROBLEM STATEMENT:

You are given a string s consisting of lowercase English
letters.

Repeatedly perform the following operation:

1. Find the LEFTMOST pair of adjacent characters that are
   consecutive in the alphabet, in either order.

2. Remove both characters.

3. The remaining characters shift left.

Note:
The alphabet is circular, meaning 'a' and 'z' are also
considered consecutive.

Return the final string after no more removals are possible.


EXAMPLE:

Input:
s = "adcb"

Output:
""

Explanation:

Step 1:
adcb

Remove "dc" because d and c are consecutive.

Remaining:
ab

Step 2:
Remove "ab".

Remaining:
""

Final Answer:
""


============================================================
                 BRUTE FORCE APPROACH
============================================================

IDEA:

Repeatedly traverse the string and find the leftmost pair
of adjacent characters that are consecutive alphabetically.

If such a pair exists:
    Remove both characters using erase().

Continue until no valid pair exists.

Consecutive condition:
abs(s[i] - s[i+1]) == 1
OR
abs(s[i] - s[i+1]) == 25

The second condition handles circular adjacency ('a', 'z').


PSEUDO CODE:

function resultingString(s):

    while true:

        found = false

        for i = 0 to s.length - 2:

            diff = abs(s[i] - s[i+1])

            if diff == 1 OR diff == 25:

                erase characters at index i and i+1

                found = true

                break

        if found == false:
            break

    return s


COMPLETE BRUTE FORCE CODE:

    string resultingString(string s) {

        while(true) {

            bool found = false;

            for(int i = 0; i < s.size()-1; i++) {

                int diff = abs(s[i] - s[i+1]);

                if(diff == 1 || diff == 25) {

                    s.erase(i, 2);

                    found = true;

                    break;
                }
            }

            if(!found)
                break;
        }

        return s;
    }


TIME COMPLEXITY:

O(N^2)

Reason:
- We may perform up to N/2 removals.
- Each iteration can scan the string.
- erase() also shifts remaining characters.

SPACE COMPLEXITY:

O(N)

Reason:
The erase operation modifies the original string, but
the string itself requires O(N) space.


============================================================
                  OPTIMAL APPROACH
                     STACK
============================================================

OBSERVATION:

Whenever we remove two adjacent characters, a new adjacent
pair might form between the characters that were previously
on either side of the removed pair.

Therefore, we need a data structure that can efficiently
handle the most recently processed character.

A STACK is perfect for this.


INTUITION:

Maintain an empty string as a stack.

Traverse the original string from left to right.

For every character c:

1. If the stack is empty:
       Push c.

2. Otherwise:
       Compare c with the top character of the stack.

3. Calculate:
       diff = abs(st.back() - c)

4. If diff == 1 OR diff == 25:
       Pop the top character.
       Do not insert c.
       Both characters are removed.

5. Otherwise:
       Push c into the stack.

Finally, the stack contains the resulting string.


WHY DOES STACK WORK?

The stack maintains the remaining characters after
processing every prefix of the original string.

Whenever a new character arrives, only its immediate
left neighbor in the remaining string can form a new
adjacent pair with it.

The top of the stack represents exactly that neighbor.

If a pair gets removed, popping the stack automatically
exposes the previous character.

Thus, newly formed adjacent pairs are handled naturally.


PSEUDO CODE:

function resultingString(s):

    create empty stack

    for each character c in s:

        if stack is not empty:

            diff = abs(stack.top - c)

            if diff == 1 OR diff == 25:

                stack.pop()

                continue

        stack.push(c)

    return stack


COMPLETE OPTIMAL CODE:

    class Solution {
    public:
        string resultingString(string s) {

            string st;

            for(char c : s) {

                if(!st.empty()) {

                    int diff = abs(st.back() - c);

                    if(diff == 1 || diff == 25) {

                        st.pop_back();

                        continue;
                    }
                }

                st.push_back(c);
            }

            return st;
        }
    };


TIME COMPLEXITY:

O(N)

Reason:
- We traverse the input string exactly once.
- Every character is pushed at most once.
- Every character is popped at most once.
- Stack operations take O(1) time.

Total time complexity = O(N).


SPACE COMPLEXITY:

O(N)

Reason:
In the worst case, no characters get removed, and
the stack stores all N characters.

Total auxiliary space = O(N).


============================================================
                       DRY RUN
============================================================

Input:
s = "zadb"

Initially:
st = ""


ITERATION 1:

Current character = 'z'

Stack is empty.

Push 'z'.

st = "z"


ITERATION 2:

Current character = 'a'

Stack top = 'z'

diff = abs('z' - 'a')
     = 25

Since diff == 25:

Pop 'z'.
Do not push 'a'.

st = ""


ITERATION 3:

Current character = 'd'

Stack is empty.

Push 'd'.

st = "d"


ITERATION 4:

Current character = 'b'

Stack top = 'd'

diff = abs('d' - 'b')
     = 2

Since diff is neither 1 nor 25:

Push 'b'.

st = "db"


FINAL ANSWER:

"db"


============================================================
                    INTERVIEW NOTES
============================================================

1. PATTERN:

   Stack + String Simulation

   This is a classic example of using a stack to remove
   adjacent elements based on a condition.


2. KEY OBSERVATION:

   We only need to compare the current character with
   the last remaining character.

   The stack automatically handles newly formed adjacent
   pairs after a removal.


3. IMPORTANT CONDITION:

   int diff = abs(a - b);

   if(diff == 1 || diff == 25)

   diff == 1:
       Handles normal consecutive characters.

       Examples:
       a-b, b-c, c-d

   diff == 25:
       Handles circular adjacency.

       Examples:
       a-z, z-a


4. COMMON MISTAKES:

   - Forgetting the circular alphabet condition (a, z).

   - Checking only diff == 1.

   - Forgetting to check whether the stack is empty
     before accessing st.back().

   - Pushing the current character even after removing
     the previous character.

   - Using sorting, which changes the original order
     of characters.

   - Using repeated erase() operations, which can
     result in O(N^2) time complexity.


5. WHEN TO USE THIS APPROACH:

   Use Stack when:

   - Removing adjacent elements based on a condition.
   - Removing consecutive characters.
   - A deletion can create new adjacent pairs.
   - Processing elements from left to right.
   - You only need access to the most recently
     processed remaining element.

   Similar problems:
   - Remove All Adjacent Duplicates in String.
   - Make The String Great.
   - Baseball Game.
   - Valid Parentheses.
   - Removing Stars From a String.


============================================================
                    FINAL COMPLEXITY
============================================================

                 BRUTE FORCE

Time Complexity  : O(N^2)
Space Complexity : O(N)


                 OPTIMAL (STACK)

Time Complexity  : O(N)
Space Complexity : O(N)


                 KEY TAKEAWAY

Whenever removing an element can create a new adjacent
pair, THINK ABOUT USING A STACK!

============================================================
*/
