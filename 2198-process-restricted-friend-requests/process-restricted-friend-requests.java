class Solution {

    int[] parent;
    BitSet[] friends;
    BitSet[] banned;

    public int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    public void union(int u, int v) {
        int pu = find(u);
        int pv = find(v);

        if (pu != pv) {
            parent[pv] = pu;
            friends[pu].or(friends[pv]);
            banned[pu].or(banned[pv]);
        }
    }

    public boolean[] friendRequests(int n, int[][] restrictions, int[][] requests) {

        parent = new int[n];
        friends = new BitSet[n];
        banned = new BitSet[n];

        for (int i = 0; i < n; i++) {
            parent[i] = i;

            friends[i] = new BitSet(n);
            friends[i].set(i);

            banned[i] = new BitSet(n);
        }

        for (int i = 0; i < restrictions.length; i++) {
            int x = restrictions[i][0];
            int y = restrictions[i][1];

            banned[x].set(y);
            banned[y].set(x);
        }

        boolean[] result = new boolean[requests.length];

        for (int i = 0; i < requests.length; i++) {

            int u = requests[i][0];
            int v = requests[i][1];

            int pu = find(u);
            int pv = find(v);

            boolean canMerge = !friends[pu].intersects(banned[pv]);

            if (canMerge) {
                union(pu, pv);
            }

            result[i] = canMerge;
        }

        return result;
    }
}