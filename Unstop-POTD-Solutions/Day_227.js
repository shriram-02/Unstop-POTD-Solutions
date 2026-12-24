function processData(input) {
    const data = input.trim().split(/\s+/).map(Number);

    let idx = 0;
    const N = data[idx++];
    const K = data[idx++];
    const D = data[idx++];

    const depth = new Array(N);
    const species = new Array(N);

    for (let i = 0; i < N; i++) {
        depth[i] = data[idx++];
        species[i] = data[idx++];
    }

    const freq = new Map();
    const minDeque = [];
    const maxDeque = [];

    let minHead = 0, maxHead = 0;
    let left = 0;
    let bestLen = 0;
    let bestStart = 0;

    for (let right = 0; right < N; right++) {
        freq.set(species[right], (freq.get(species[right]) || 0) + 1);

        while (minDeque.length > minHead &&
               depth[minDeque[minDeque.length - 1]] > depth[right]) {
            minDeque.pop();
        }
        minDeque.push(right);

        while (maxDeque.length > maxHead &&
               depth[maxDeque[maxDeque.length - 1]] < depth[right]) {
            maxDeque.pop();
        }
        maxDeque.push(right);

        while (
            freq.size > K ||
            depth[maxDeque[maxHead]] - depth[minDeque[minHead]] > D
        ) {
            let count = freq.get(species[left]) - 1;

            if (count === 0) {
                freq.delete(species[left]);
            } else {
                freq.set(species[left], count);
            }

            left++;

            if (minDeque[minHead] < left) minHead++;
            if (maxDeque[maxHead] < left) maxHead++;
        }

        let len = right - left + 1;

        if (len > bestLen) {
            bestLen = len;
            bestStart = left + 1;
        }
    }

    console.log(bestLen + " " + bestStart);
}

process.stdin.resume();
process.stdin.setEncoding("ascii");

let _input = "";

process.stdin.on("data", function(input) {
    _input += input;
});

process.stdin.on("end", function() {
    processData(_input);
});