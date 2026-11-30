#include <bits/stdc++.h>
using namespace std;
class Cashier {
private:
    int n, discount;
    int customerCount;
    vector<int> priceMap;

public:
    Cashier(int n, int discount,
            vector<int>& products,
            vector<int>& prices) {

        this->n = n;
        this->discount = discount;
        customerCount = 0;

        // Map product ID to its corresponding price
        priceMap.resize(201, 0);

        for (int i = 0; i < products.size(); i++) {
            priceMap[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product,
                   vector<int> amount) {

        customerCount++;

        double total = 0;

        for (int i = 0; i < product.size(); i++) {
            int id = product[i];
            int quantity = amount[i];

            total += 1LL * priceMap[id] * quantity;
        }

        // Apply discount to every nth customer
        if (customerCount % n == 0) {
            total = total * (100 - discount) / 100.0;
        }

        return total;
    }
};



int main() {

    int n = 3;
    int discount = 50;

    vector<int> products = {1, 2, 3, 4, 5, 6, 7};
    vector<int> prices = {100, 200, 300, 400, 300, 200, 100};

    Cashier cashier(n, discount, products, prices);

    cout << fixed << setprecision(2);

    cout << "Customer 1: "
         << cashier.getBill({1, 2}, {1, 2}) << endl;

    cout << "Customer 2: "
         << cashier.getBill({3, 7}, {10, 10}) << endl;

    cout << "Customer 3: "
         << cashier.getBill(
                {1, 2, 3, 4, 5, 6, 7},
                {1, 1, 1, 1, 1, 1, 1}
            ) << endl;

    return 0;
}


/*
================================================================
              LEETCODE 1357 - APPLY DISCOUNT EVERY N ORDERS
================================================================


1. PROBLEM STATEMENT
----------------------------------------------------------------

A supermarket has n customers.

Every nth customer gets a discount.

We are given:

n        = Number of customers after which discount is applied.
discount = Discount percentage.
products = List of product IDs.
prices   = Corresponding prices of products.

The Cashier class has two functions:

1. Constructor:
   Initializes the cashier with n, discount, products and prices.

2. getBill():
   Receives two vectors:

   product = IDs of purchased products.
   amount  = Quantities of corresponding products.

   Calculate the total bill.

   If the customer is the nth, 2nth, 3nth, etc.,
   apply the discount.

Return the final bill as a double.


2. EXAMPLE
----------------------------------------------------------------

Input:

n = 3
discount = 50

products = [1,2,3,4,5,6,7]

prices = [100,200,300,400,300,200,100]


Customer 1:

product = [1,2]
amount  = [1,2]

Bill = 100*1 + 200*2
     = 500


Customer 2:

product = [3,7]
amount  = [10,10]

Bill = 300*10 + 100*10
     = 4000


Customer 3:

product = [1,2,3,4,5,6,7]

amount = [1,1,1,1,1,1,1]

Original Bill = 1600

Discount = 50%

Final Bill = 1600 * 50 / 100
           = 800


Output:

500.00
4000.00
800.00


================================================================
                  BRUTE FORCE APPROACH
================================================================


1. IDEA
----------------------------------------------------------------

- Maintain a customer counter.
- Calculate the bill for every customer.
- Search for the corresponding product price.
- If customerCount is divisible by n, apply discount.
- Otherwise, return the original bill.

For revision, we can use a linear search to find
the price corresponding to each product ID.

This avoids assuming that product IDs are array indices.


2. PSEUDO CODE
----------------------------------------------------------------

Initialize:

customerCount = 0

getBill(product, amount):

    customerCount++

    total = 0

    For i from 0 to product.size()-1:

        Find product[i] in products

        Get corresponding price

        total += price * amount[i]

    If customerCount % n == 0:

        total = total * (100-discount) / 100

    Return total


3. COMPLETE BRUTE FORCE CODE
----------------------------------------------------------------

class Cashier {
private:
    int n, discount;
    int customerCount;

    vector<int> products;
    vector<int> prices;

public:
    Cashier(int n, int discount,
            vector<int>& products,
            vector<int>& prices) {

        this->n = n;
        this->discount = discount;

        this->products = products;
        this->prices = prices;

        customerCount = 0;
    }

    double getBill(vector<int> product,
                   vector<int> amount) {

        customerCount++;

        double total = 0;

        for (int i = 0; i < product.size(); i++) {

            int id = product[i];

            // Linear search for product ID
            for (int j = 0; j < products.size(); j++) {

                if (products[j] == id) {

                    total += 1LL * prices[j] * amount[i];

                    break;
                }
            }
        }

        if (customerCount % n == 0) {

            total = total * (100-discount) / 100.0;
        }

        return total;
    }
};


4. TIME COMPLEXITY
----------------------------------------------------------------

Let:

P = Number of products in the price list.
K = Number of products purchased by a customer.

For every purchased product, we perform linear search.

Time Complexity:

O(K * P) per getBill() call.


5. SPACE COMPLEXITY
----------------------------------------------------------------

O(P)

For storing products and prices.

O(1) auxiliary space per getBill() call.


================================================================
                   OPTIMAL APPROACH
================================================================


1. OBSERVATION
----------------------------------------------------------------

The important observation is:

Product IDs are NOT necessarily array indices.

For example:

products = [1,2,3,4,5,6,7]

prices   = [100,200,300,400,300,200,100]

We need a mapping:

Product ID -> Price

Instead of searching for the price every time,
we can directly access it using a lookup array.

LeetCode constraints:

1 <= product ID <= 200

Therefore, we can create:

vector<int> priceMap(201, 0);

And store:

priceMap[products[i]] = prices[i];


2. INTUITION
----------------------------------------------------------------

We need only two important things:

1. Price mapping.
2. Customer counter.

PRICE MAPPING:

Build a lookup array where the index represents
the product ID and the value represents its price.

Example:

priceMap[1] = 100
priceMap[2] = 200
priceMap[3] = 300

Now price lookup takes O(1).

CUSTOMER COUNTER:

Maintain customerCount across getBill() calls.

For every customer:

customerCount++;

If:

customerCount % n == 0

Apply the discount.

Otherwise, return the original bill.


3. PSEUDO CODE
----------------------------------------------------------------

Constructor(n, discount, products, prices):

    Store n
    Store discount

    customerCount = 0

    Create priceMap of size 201

    For i from 0 to products.size()-1:

        priceMap[products[i]] = prices[i]


getBill(product, amount):

    customerCount++

    total = 0

    For i from 0 to product.size()-1:

        id = product[i]

        quantity = amount[i]

        total += priceMap[id] * quantity


    If customerCount % n == 0:

        total = total * (100-discount) / 100.0


    Return total


4. COMPLETE OPTIMAL CODE
----------------------------------------------------------------

class Cashier {
private:
    int n, discount;
    int customerCount;

    vector<int> priceMap;

public:
    Cashier(int n, int discount,
            vector<int>& products,
            vector<int>& prices) {

        this->n = n;
        this->discount = discount;

        customerCount = 0;

        priceMap.resize(201, 0);

        for (int i = 0; i < products.size(); i++) {

            priceMap[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product,
                   vector<int> amount) {

        customerCount++;

        double total = 0;

        for (int i = 0; i < product.size(); i++) {

            int id = product[i];

            int quantity = amount[i];

            total += 1LL * priceMap[id] * quantity;
        }

        if (customerCount % n == 0) {

            total = total * (100-discount) / 100.0;
        }

        return total;
    }
};


5. TIME COMPLEXITY
----------------------------------------------------------------

Let:

P = Number of products.
K = Number of purchased products per customer.

CONSTRUCTOR:

Building priceMap:

O(P)

GET BILL:

Each product price is accessed in O(1).

We process K products.

O(K)

Overall:

Constructor = O(P)
getBill()   = O(K)


6. SPACE COMPLEXITY
----------------------------------------------------------------

priceMap size = 201

O(201) = O(1)

Auxiliary space per getBill() = O(1)

Overall auxiliary space = O(1)

The lookup array has a fixed size because
the maximum product ID is 200.


================================================================
                    DRY RUN WITH EXAMPLE
================================================================


GIVEN:

n = 3

discount = 50

products = [1,2,3,4,5,6,7]

prices = [100,200,300,400,300,200,100]


STEP 1: BUILD PRICE MAP
----------------------------------------------------------------

priceMap[1] = 100
priceMap[2] = 200
priceMap[3] = 300
priceMap[4] = 400
priceMap[5] = 300
priceMap[6] = 200
priceMap[7] = 100


Initially:

customerCount = 0


---------------------------------------------------------------
CUSTOMER 1
---------------------------------------------------------------

product = [1,2]

amount = [1,2]


customerCount = 1

total = 0


Product 1:

priceMap[1] * 1

100 * 1 = 100


Product 2:

priceMap[2] * 2

200 * 2 = 400


Total = 500


Check discount:

1 % 3 != 0

No discount.


Final Bill = 500


---------------------------------------------------------------
CUSTOMER 2
---------------------------------------------------------------

product = [3,7]

amount = [10,10]


customerCount = 2

total = 0


Product 3:

priceMap[3] * 10

300 * 10 = 3000


Product 7:

priceMap[7] * 10

100 * 10 = 1000


Total = 4000


Check discount:

2 % 3 != 0

No discount.


Final Bill = 4000


---------------------------------------------------------------
CUSTOMER 3
---------------------------------------------------------------

product = [1,2,3,4,5,6,7]

amount = [1,1,1,1,1,1,1]


customerCount = 3


Total:

100 + 200 + 300 + 400 + 300 + 200 + 100

Total = 1600


Check discount:

3 % 3 == 0

Apply 50% discount.


Final Bill:

1600 * (100-50) / 100

= 1600 * 50 / 100

= 800


FINAL OUTPUT
----------------------------------------------------------------

Customer 1: 500.00

Customer 2: 4000.00

Customer 3: 800.00


================================================================
                     INTERVIEW NOTES
================================================================


1. PATTERN
----------------------------------------------------------------

Class Design + Stateful Simulation + Direct Addressing.

Concepts used:

- Class implementation.
- Constructor initialization.
- Maintaining state between function calls.
- Array-based lookup.
- Conditional operations.
- Percentage calculation.


2. KEY OBSERVATION
----------------------------------------------------------------

Product IDs are not guaranteed to be direct indices
of the prices vector.

We need an explicit mapping:

priceMap[productID] = price


For every nth customer:

customerCount % n == 0


Apply discount:

total = total * (100-discount) / 100.0


3. COMMON MISTAKES
----------------------------------------------------------------

1. Incorrect product indexing:

   WRONG:

   prices[product[i] - 1]

   CORRECT:

   priceMap[product[i]]


2. Forgetting to increment customerCount.

3. Applying discount to the wrong customer.

4. Resetting customerCount inside getBill().

5. Using integer division for discount calculation.

6. Forgetting to initialize customerCount in constructor.

7. Not creating a sufficiently large lookup array.

8. Confusing product IDs with positions in the prices array.


4. WHEN TO USE THIS APPROACH
----------------------------------------------------------------

Use direct-address lookup when:

- IDs lie within a small, bounded range.
- You frequently need to retrieve values using IDs.
- Linear searching would be unnecessarily expensive.
- You want O(1) lookup time.

Use a customer counter with modulo when:

- Every nth request needs special treatment.
- Every kth transaction gets a reward.
- Discounts are applied periodically.
- Operations depend on the number of previous calls.


5. IMPORTANT INTERVIEW TAKEAWAY
----------------------------------------------------------------

Whenever a problem says:

"Every Nth customer/request/operation..."

Think:

counter++;

if (counter % N == 0) {
    // Perform special operation
}


Whenever IDs are within a small bounded range:

Think:

Direct Addressing / Lookup Array


FINAL COMPLEXITY
----------------------------------------------------------------

Constructor:

Time  : O(P)
Space : O(1)

getBill():

Time  : O(K)
Space : O(1)


WHERE:

P = Number of products.

K = Number of products purchased by the customer.


================================================================
                     END OF NOTES
================================================================

*/
