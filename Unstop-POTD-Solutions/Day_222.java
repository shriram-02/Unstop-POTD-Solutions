import java.io.*;
import java.util.*;

class Main {

    public static void main(String[] args) throws IOException {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        StringTokenizer st = new StringTokenizer(br.readLine());

        int n = Integer.parseInt(st.nextToken());
        int k = Integer.parseInt(st.nextToken());
        long d = Long.parseLong(st.nextToken());

        int[] category = new int[n];
        long[] load = new long[n];

        st = new StringTokenizer(br.readLine());
        for (int i = 0; i < n; i++) {
            category[i] = Integer.parseInt(st.nextToken());
        }

        st = new StringTokenizer(br.readLine());
        for (int i = 0; i < n; i++) {
            load[i] = Long.parseLong(st.nextToken());
        }

        HashMap<Integer, Integer> freq = new HashMap<>();
        ArrayDeque<Integer> minDeque = new ArrayDeque<>();
        ArrayDeque<Integer> maxDeque = new ArrayDeque<>();

        int left = 0;
        int bestLen = 0;
        int bestStart = 1;
        int bestEnd = 1;

        for (int right = 0; right < n; right++) {

            freq.put(category[right],
                    freq.getOrDefault(category[right], 0) + 1);

            while (!minDeque.isEmpty() &&
                    load[minDeque.peekLast()] >= load[right]) {
                minDeque.pollLast();
            }
            minDeque.offerLast(right);

            while (!maxDeque.isEmpty() &&
                    load[maxDeque.peekLast()] <= load[right]) {
                maxDeque.pollLast();
            }
            maxDeque.offerLast(right);

            while (freq.size() > k ||
                    load[maxDeque.peekFirst()] - load[minDeque.peekFirst()] > d) {

                int oldCategory = category[left];
                freq.put(oldCategory, freq.get(oldCategory) - 1);

                if (freq.get(oldCategory) == 0) {
                    freq.remove(oldCategory);
                }

                if (minDeque.peekFirst() == left) {
                    minDeque.pollFirst();
                }

                if (maxDeque.peekFirst() == left) {
                    maxDeque.pollFirst();
                }

                left++;
            }

            int len = right - left + 1;

            if (len > bestLen) {
                bestLen = len;
                bestStart = left + 1;
                bestEnd = right + 1;
            }
        }

        System.out.println(bestLen + " " + bestStart + " " + bestEnd);
    }
}