class Solution {
    public boolean[] pathExistenceQueries(int n, int[] nums, int maxDiff, int[][] queries) {
        
        int[] x= new int[n];
        int count = 1;
        boolean [] res = new boolean[queries.length];

        for(int i=1;i<n;i++){
            if(nums[i]-nums[i-1] > maxDiff){
                count++;
            }else{
                x[i]=count;
                x[i-1] = count;
            }
        }

        for(int i=0;i<queries.length;i++){
            if(queries[i][0] == queries[i][1]) res[i] = true;
            else if(x[queries[i][0]] == x[queries[i][1]]   && x[queries[i][0]] !=0 ) res[i] = true;
        }

        return res;
    }
}