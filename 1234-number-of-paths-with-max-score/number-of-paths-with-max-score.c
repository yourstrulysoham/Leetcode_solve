/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* pathsWithMaxScore(char** board, int boardSize, int* returnSize) {
    int MOD = 1000000007;
    int n = boardSize;

    int* score = malloc((n + 1) * sizeof(int));
    int* ways = malloc((n + 1) * sizeof(int));

    for (int i = 0; i <= n; i++) {
        score[i] = -1;
        ways[i] = 0;
    }

    for (int r = n - 1; r >= 0; r--) {
        int* newScore = malloc((n + 1) * sizeof(int));
        int* newWays = malloc((n + 1) * sizeof(int));

        for (int i = 0; i <= n; i++) {
            newScore[i] = -1;
            newWays[i] = 0;
        }

        for (int c = n - 1; c >= 0; c--) {
            if (board[r][c] == 'X') 
                continue;

            if (board[r][c] == 'S') {
                newScore[c] = 0;
                newWays[c] = 1;
                continue;
            }

            int best = score[c];
            if (newScore[c + 1] > best) 
                best = newScore[c + 1];
            if (score[c + 1] > best) 
                best = score[c + 1];

            if (best == -1) 
                continue;

            long long cnt = 0;

            if (score[c] == best) 
                cnt += ways[c];
            if (newScore[c + 1] == best) 
                cnt += newWays[c + 1];
            if (score[c + 1] == best) 
                cnt += ways[c + 1];

            int val = board[r][c] == 'E' ? 0 : board[r][c] - '0';

            newScore[c] = best + val;
            newWays[c] = cnt % MOD;
        }

        free(score);
        free(ways);

        score = newScore;
        ways = newWays;
    }

    int* ans = malloc(2 * sizeof(int));
    *returnSize = 2;

    if (score[0] == -1) {
        ans[0] = 0;
        ans[1] = 0;
    } else {
        ans[0] = score[0];
        ans[1] = ways[0];
    }

    free(score);
    free(ways);

    return ans;
}
