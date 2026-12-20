class Solution {
    public int maxProduct(int n) {
        int max = 0, secm = 0;
        while (n > 0) {
            int d = n % 10;
            n /= 10;
            if (d > max) { secm = max; max = d; }
            else if (d > secm) { secm = d; }
        }
        return max * secm;
    }
}