function processData(input) {
    const arr = input.trim().split(/\s+/).map(Number);

    const N = arr[0];
    const D = arr[1];

    const station = arr.slice(2, 2 + N);
    const reading = arr.slice(2 + N, 2 + 2 * N);

    const lastSeen = new Int32Array(1000001);
    lastSeen.fill(-1);

    const minDeque = new Int32Array(N);
    const maxDeque = new Int32Array(N);

    let minHead = 0, minTail = 0;
    let maxHead = 0, maxTail = 0;

    let left = 0;
    let total = 0;

    let maxLength = 0;
    let earliestStart = 0;

    for (let right = 0; right < N; right++) {
        const code = station[right];

        left = Math.max(left, lastSeen[code] + 1);
        lastSeen[code] = right;

        while (
            minTail > minHead &&
            reading[minDeque[minTail - 1]] >= reading[right]
        ) {
            minTail--;
        }
        minDeque[minTail++] = right;

        while (
            maxTail > maxHead &&
            reading[maxDeque[maxTail - 1]] <= reading[right]
        ) {
            maxTail--;
        }
        maxDeque[maxTail++] = right;

        while (minDeque[minHead] < left) minHead++;
        while (maxDeque[maxHead] < left) maxHead++;

        while (
            reading[maxDeque[maxHead]] -
            reading[minDeque[minHead]] > D
        ) {
            left++;

            while (minDeque[minHead] < left) minHead++;
            while (maxDeque[maxHead] < left) maxHead++;
        }

        const length = right - left + 1;
        total += length;

        if (length > maxLength) {
            maxLength = length;
            earliestStart = left;
        } else if (
            length === maxLength &&
            left < earliestStart
        ) {
            earliestStart = left;
        }
    }

    console.log(total + " " + maxLength + " " + (earliestStart + 1));
}

process.stdin.resume();
process.stdin.setEncoding("ascii");

let _input = "";

process.stdin.on("data", function (input) {
    _input += input;
});

process.stdin.on("end", function () {
    processData(_input);
});