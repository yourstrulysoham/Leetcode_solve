class Solution {
    private long getCnt(int[] last,  int idx) {
        long cnt = 0; 

        for(int i = 0; i < 26; i++) {
            if(last[i] != -1) {
                cnt += last[i] + 1; 
            }
        }

        return cnt; 
    }
    public long appealSum(String s) {
        // total appeal at each index. 
        int last[] = new int[26]; 
        long ans = 0; 
        Arrays.fill(last, -1); 
        for(int i = 0; i < s.length(); i++) {
            last[s.charAt(i) - 'a'] = i; 
            ans += getCnt(last, i); 
        }

        return ans; 
    }
}