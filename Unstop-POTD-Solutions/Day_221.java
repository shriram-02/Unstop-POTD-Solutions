
import java.io.*;
import java.util.*;

class Main {

    static class BIT {
        int[] tree;
        int n;

        BIT(int n) {
            this.n = n;
            tree = new int[n + 1];
        }

        void update(int i) {
            while (i <= n) {
                tree[i]++;
                i += i & -i;
            }
        }

        int query(int i) {
            int sum = 0;
            while (i > 0) {
                sum += tree[i];
                i -= i & -i;
            }
            return sum;
        }
    }

    static class Bulletin {
        String label;
        int temp, pressure, index;

        Bulletin(String l, int t, int p, int idx) {
            label = l;
            temp = t;
            pressure = p;
            index = idx;
        }
    }

    public static void main(String[] args) throws Exception {

        BufferedReader br = new BufferedReader(
            new InputStreamReader(System.in));

        int n = Integer.parseInt(br.readLine().trim());

        Bulletin[] arr = new Bulletin[n];
        int[] p = new int[n];

        for (int i = 0; i < n; i++) {
            StringTokenizer st = new StringTokenizer(br.readLine());

            String label = st.nextToken();
            int temp = Integer.parseInt(st.nextToken());
            int pressure = Integer.parseInt(st.nextToken());

            arr[i] = new Bulletin(label, temp, pressure, i);
            p[i] = pressure;
        }

        Arrays.sort(p);

        int[] unique = new int[n];
        int m = 0;

        for (int x : p) {
            if (m == 0 || unique[m - 1] != x) {
                unique[m++] = x;
            }
        }

        Arrays.sort(arr, (a, b) ->
            Integer.compare(b.temp, a.temp));

        BIT bit = new BIT(m);

        int[] ans = new int[n];
        String[] labels = new String[n];

        int i = 0;

        while (i < n) {
            int j = i;

            while (j < n && arr[j].temp == arr[i].temp) {
                j++;
            }

            for (int k = i; k < j; k++) {
                Bulletin b = arr[k];

                int r = Arrays.binarySearch(unique, 0, m, b.pressure) + 1;

                ans[b.index] = bit.query(r - 1);
                labels[b.index] = b.label;
            }

            for (int k = i; k < j; k++) {
                Bulletin b = arr[k];

                int r = Arrays.binarySearch(unique, 0, m, b.pressure) + 1;
                bit.update(r);
            }

            i = j;
        }

        int max = -1;
        int best = 0;

        for (i = 0; i < n; i++) {
            if (ans[i] > max) {
                max = ans[i];
                best = i;
            }
        }

        StringBuilder sb = new StringBuilder();

        for (i = 0; i < n; i++) {
            if (i > 0) sb.append(" ");
            sb.append(ans[i]);
        }

        sb.append("\nMost eclipsed: ")
          .append(labels[best])
          .append(" ")
          .append(max);

        System.out.println(sb);
    }
}
