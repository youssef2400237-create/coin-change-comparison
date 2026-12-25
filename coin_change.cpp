#include <iostream>
using namespace std;
#define INF 99999
#define MAX_COINS 10

// ===============================
// 1. Dynamic Programming Approach 
// ===============================
void coinChangeDP(int coins[], int n, int amount) {
    int* D = new int[amount + 1];
    int* coin_used = new int[amount + 1];
    int operationsDP = 0;

    D[0] = 0;
    for (int i = 1; i <= amount; i++) {
        D[i] = INF;
        coin_used[i] = -1;
    }
    for (int i = 1; i <= amount; i++) {
        for (int j = 0; j < n; j++) {
            operationsDP++;
            if (coins[j] <= i) {
                if (D[i - coins[j]] != INF && D[i - coins[j]] + 1 < D[i]) {
                    D[i] = D[i - coins[j]] + 1;
                    coin_used[i] = coins[j];
                }
            }
        }
    }
    cout << "[1] Dynamic Programming:\n";
    if (D[amount] == INF) {
        cout << "    - Result: No solution possible\n";
    }
    else {
        cout << "    - Min Coins: " << D[amount] << "\n";
        cout << "    - Coins Used: ";
        int curr = amount;
        while (curr > 0) {
            cout << coin_used[curr] << " ";
            curr = curr - coin_used[curr];
        }
        cout << "\n";
    }
    cout << "    - Operations Count: " << operationsDP << " loops\n";
    delete[] D;
    delete[] coin_used;
}

// ========================
// 2. Backtracking Approach
// ========================
void coinChangeBacktrack(int coins[], int n, int remain, int currentCount, int& minCount, int startIndex, int current_comb[], int best_comb[], int& operationsBT) {
    operationsBT++;

    if (remain == 0) {
        if (currentCount < minCount) {
            minCount = currentCount;
            for (int k = 0; k < currentCount; k++) {
                best_comb[k] = current_comb[k];
            }
        }
        return;
    }
    if (remain < 0 || currentCount >= minCount) return;
    for (int i = startIndex; i < n; i++) {
        current_comb[currentCount] = coins[i];
        coinChangeBacktrack(coins, n, remain - coins[i], currentCount + 1, minCount, i, current_comb, best_comb, operationsBT);
    }
}

int main() {
    char repeatChoice; 

    do {
        int n;
        int coins[MAX_COINS];
        int amount;

        cout << "\n========================================\n";
        cout << "       Coin Change Problem Solver       \n";
        cout << "========================================\n";

        while (true) {
            cout << "Enter the target amount (e.g., 100, 200...): ";
            cin >> amount;
            if (amount >= 0) break;
            cout << "Error: Target amount cannot be negative. Try again!\n\n";
        }
        cout << "\n----------------------------------------\n";
        while (true) {
            cout << "How many coin types do you have? (Max 10): ";
            cin >> n;
            if (n > 0 && n <= MAX_COINS) break;
            cout << "Error: You must enter between 1 and 10 coins. Try again!\n\n";
        }
        cout << "\nEnter the values of the coins:\n";
        for (int i = 0; i < n; ) {
            int val;
            cout << "Coin " << i + 1 << ": ";
            cin >> val;

            if (val <= 0) {
                cout << "  -> Error: Coin value must be positive (> 0). Please enter Coin " << i + 1 << " again.\n";
                continue;
            }
            bool isDuplicate = false;
            for (int j = 0; j < i; j++) {
                if (coins[j] == val) {
                    isDuplicate = true;
                    break;
                }
            }
            if (isDuplicate) {
                cout << "  -> Error: You already entered (" << val << "). Duplicates are not allowed. Please enter Coin " << i + 1 << " again.\n";
                continue;
            }

            coins[i] = val;
            i++;
        }
        cout << "\n========================================\n";
        cout << "Calculating...\n\n";
        coinChangeDP(coins, n, amount);
        cout << "----------------------------------------\n";

        int minCount = INF;
        int operationsBT = 0;
        int* current_comb = new int[amount + 1];
        int* best_comb = new int[amount + 1];
        coinChangeBacktrack(coins, n, amount, 0, minCount, 0, current_comb, best_comb, operationsBT);

        cout << "[2] Backtracking:\n";
        if (minCount == INF) {
            cout << "    - Result: No solution possible\n";
        }
        else {
            cout << "    - Min Coins: " << minCount << "\n";
            cout << "    - Coins Used: ";
            for (int i = 0; i < minCount; i++) {
                cout << best_comb[i] << " ";
            }
            cout << "\n";
        }
        cout << "    - Operations Count: " << operationsBT << " recursive calls\n";
        delete[] current_comb;
        delete[] best_comb;
        cout << "========================================\n";

        cout << "\nDo you want to perform another calculation? (Enter 'Y' for Yes, any other key to Exit): ";
        cin >> repeatChoice;
        if (repeatChoice != 'Y' && repeatChoice != 'y') {
            cout << "\nThank you for using the Coin Change Solver. Goodbye!\n";
            cout << "========================================\n";
        }

    } while (repeatChoice == 'Y' || repeatChoice == 'y');

    return 0;
}