function processData(input) {
    const data = input.trim().split(/\s+/).map(Number);

    let idx = 0;
    const n = data[idx++];
    const m = data[idx++];

    const styles = data.slice(idx, idx + n);
    idx += n;

    const rarity = data.slice(idx, idx + n);

    const crate = new Map();

    class MinHeap {
        constructor() {
            this.heap = [];
        }

        push(item) {
            this.heap.push(item);
            let i = this.heap.length - 1;

            while (i > 0) {
                let p = Math.floor((i - 1) / 2);
                if (this.heap[p][0] <= this.heap[i][0]) break;
                [this.heap[p], this.heap[i]] = [this.heap[i], this.heap[p]];
                i = p;
            }
        }

        pop() {
            const min = this.heap[0];
            const last = this.heap.pop();

            if (this.heap.length > 0) {
                this.heap[0] = last;
                let i = 0;

                while (true) {
                    let l = 2 * i + 1;
                    let r = 2 * i + 2;
                    let smallest = i;

                    if (l < this.heap.length &&
                        this.heap[l][0] < this.heap[smallest][0])
                        smallest = l;

                    if (r < this.heap.length &&
                        this.heap[r][0] < this.heap[smallest][0])
                        smallest = r;

                    if (smallest === i) break;

                    [this.heap[i], this.heap[smallest]] =
                        [this.heap[smallest], this.heap[i]];

                    i = smallest;
                }
            }

            return min;
        }

        peek() {
            return this.heap[0];
        }

        get size() {
            return this.heap.length;
        }
    }

    const heap = new MinHeap();

    function cleanHeap() {
        while (heap.size > 0) {
            const [r, id, style] = heap.peek();
            const current = crate.get(style);

            if (!current || current.id !== id) {
                heap.pop();
            } else {
                break;
            }
        }
    }

    for (let i = 0; i < n; i++) {
        const style = styles[i];
        const r = rarity[i];
        const id = i + 1;

        if (crate.has(style)) {
            const current = crate.get(style);

            if (r > current.r) {
                crate.set(style, { r, id });
                heap.push([r, id, style]);
            }
        } 
        else if (crate.size < m) {
            crate.set(style, { r, id });
            heap.push([r, id, style]);
        } 
        else {
            cleanHeap();

            if (r > heap.peek()[0]) {
                const [oldR, oldId, oldStyle] = heap.pop();

                crate.delete(oldStyle);
                crate.set(style, { r, id });
                heap.push([r, id, style]);
            }
        }
    }

    const result = Array.from(crate.values())
        .sort((a, b) => b.r - a.r)
        .map(item => item.id);

    console.log(result.length);
    console.log(result.join(" "));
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