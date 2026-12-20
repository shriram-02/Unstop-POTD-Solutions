import java.util.*;

class Main {

    static int[] parent, size, minFarm;
    static long[] grain;

    static int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();
        int m = sc.nextInt();

        parent = new int[n + 1];
        size = new int[n + 1];
        minFarm = new int[n + 1];
        grain = new long[n + 1];

        TreeSet<Integer> leaders = new TreeSet<>((a, b) -> {
            if (grain[a] != grain[b])
                return Long.compare(grain[b], grain[a]);

            return Integer.compare(minFarm[a], minFarm[b]);
        });

        for (int i = 1; i <= n; i++) {
            grain[i] = sc.nextLong();
            parent[i] = i;
            size[i] = 1;
            minFarm[i] = i;
            leaders.add(i);
        }

        for (int i = 0; i < m; i++) {
            int type = sc.nextInt();

            if (type == 1) {
                int a = sc.nextInt();
                int b = sc.nextInt();

                int x = find(a);
                int y = find(b);

                if (x != y) {
                    leaders.remove(x);
                    leaders.remove(y);

                    if (size[x] < size[y]) {
                        int temp = x;
                        x = y;
                        y = temp;
                    }

                    parent[y] = x;
                    size[x] += size[y];
                    grain[x] += grain[y];
                    minFarm[x] = Math.min(minFarm[x], minFarm[y]);

                    leaders.add(x);
                }
            }

            else if (type == 2) {
                int a = sc.nextInt();
                long v = sc.nextLong();

                int x = find(a);

                leaders.remove(x);
                grain[x] += v;
                leaders.add(x);
            }

            else if (type == 3) {
                int x = leaders.first();

                System.out.println("Leader " + minFarm[x] + ": " + grain[x]);
            }
        }

        sc.close();
    }
}