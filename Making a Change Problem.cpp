#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

/**
 * Finds the minimum number of coins needed to make a change for a given amount.
 * @param coins A vector containing the available coin denominations.
 * @param amount The target sum of money.
 * @return The minimum number of coins required, or -1 if it's impossible.
 */
int minCoinsForChange(const vector<int>& coins, int amount) {
    // Create a DP table of size amount + 1, initialized with a value 
    // greater than any possible solution (amount + 1 acts as a proxy for infinity)
    vector<int> dp(amount + 1, amount + 1);
    
    // Base Case: 0 coins are needed to make an amount of 0
    dp[0] = 0;
    
    // Build up solutions for every sub-amount from 1 to the target amount
    for (int i = 1; i <= amount; ++i) {
        // Check each available coin denomination
        for (int coin : coins) {
            // If the coin value is less than or equal to the current sub-amount
            if (i - coin >= 0) {
                // The optimal solution is the minimum of not taking this coin,
                // or taking this coin (1 + the solution for the remaining amount)
                dp[i] = min(dp[i], dp[i - coin] + 1);
            }
        }
    }
    
    // If dp[amount] is still greater than the amount, it means the target cannot be formed
    return (dp[amount] > amount) ? -1 : dp[amount];
}

int main() {
    // Example 1: Standard coin system
    vector<int> coins1 = {1, 2, 5};
    int amount1 = 11;
    cout << "Minimum coins for " << amount1 << ": " << minCoinsForChange(coins1, amount1) << endl; // Output: 3 (5 + 5 + 1)

    // Example 2: A case where a greedy approach would fail
    // Greedy would pick 4 + 1 + 1 = 3 coins. Dynamic Programming correctly finds 3 + 3 = 2 coins.
    vector<int> coins2 = {1, 3, 4};
    int amount2 = 6;
    cout << "Minimum coins for " << amount2 << ": " << minCoinsForChange(coins2, amount2) << endl; // Output: 2 (3 + 3)

    // Example 3: Impossible configuration
    vector<int> coins3 = {2};
    int amount3 = 3;
    cout << "Minimum coins for " << amount3 << ": " << minCoinsForChange(coins3, amount3) << endl; // Output: -1

    return 0;
}
