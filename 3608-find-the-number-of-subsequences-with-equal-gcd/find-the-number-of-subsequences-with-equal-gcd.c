#define MOD 1000000007

int getGcd(int a, int b) {
    while (b != 0) {
        int temp = a % b;
        a = b;
        b = temp;
    }

    return a;
}

int subsequencePairCount(int* nums, int numsSize) {
    int m = 0;

    for (int i = 0; i < numsSize; i++) {
        if (nums[i] > m) {
            m = nums[i];
        }
    }

    int size = m + 1;

    int** dp = malloc(size * sizeof(int*));
    int** newDp = malloc(size * sizeof(int*));

    for (int i = 0; i < size; i++) {
        dp[i] = calloc(size, sizeof(int));
        newDp[i] = calloc(size, sizeof(int));
    }

    dp[0][0] = 1;

    for (int i = 0; i < numsSize; i++) {
        int num = nums[i];

        for (int g1 = 0; g1 <= m; g1++) {
            for (int g2 = 0; g2 <= m; g2++) {
                newDp[g1][g2] = 0;
            }
        }

        for (int g1 = 0; g1 <= m; g1++) {
            int nextGcd1 = getGcd(g1, num);

            for (int g2 = 0; g2 <= m; g2++) {
                int ways = dp[g1][g2];

                if (ways == 0) {
                    continue;
                }

                int nextGcd2 = getGcd(g2, num);

                newDp[g1][g2] = (newDp[g1][g2] + ways) % MOD;
                newDp[nextGcd1][g2] = (newDp[nextGcd1][g2] + ways) % MOD;
                newDp[g1][nextGcd2] = (newDp[g1][nextGcd2] + ways) % MOD;
            }
        }

        int** temp = dp;
        dp = newDp;
        newDp = temp;
    }

    int ans = 0;

    for (int g = 1; g <= m; g++) {
        ans = (ans + dp[g][g]) % MOD;
    }

    for (int i = 0; i < size; i++) {
        free(dp[i]);
        free(newDp[i]);
    }

    free(dp);
    free(newDp);

    return ans;
}