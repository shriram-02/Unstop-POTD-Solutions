function processData(input) {
    const s = input.split(/\s+/).filter(x => x.length);
    let p = 0;
    const n = Number(s[p++]), q = Number(s[p++]);
    const a = [];
    for (let i = 0; i < n; i++) {
        const name = s[p++];
        a.push([name, Number(s[p++])]);
    }
    a.sort((x, y) => x[0] < y[0] ? -1 : 1);
    const names = a.map(x => x[0]);
    const mx = new Array(4 * n).fill(0);
    const lz = new Array(4 * n).fill(0);

    function build(node, l, r) {
        if (l === r) {
            mx[node] = a[l][1];
            return;
        }
        const m = (l + r) >> 1;
        build(2 * node, l, m);
        build(2 * node + 1, m + 1, r);
        mx[node] = Math.max(mx[2 * node], mx[2 * node + 1]);
    }

    function update(node, l, r, x, y, d) {
        if (y < l || r < x) return;
        if (x <= l && r <= y) {
            mx[node] += d;
            lz[node] += d;
            return;
        }
        const m = (l + r) >> 1;
        update(2 * node, l, m, x, y, d);
        update(2 * node + 1, m + 1, r, x, y, d);
        mx[node] = Math.max(mx[2 * node], mx[2 * node + 1]) + lz[node];
    }

    let heap = [];
    const better = (x, y) => x.val > y.val || (x.val === y.val && x.l < y.l);

    function push(item) {
        let i = heap.length;
        heap.push(item);
        while (i > 0) {
            const par = (i - 1) >> 1;
            if (!better(item, heap[par])) break;
            heap[i] = heap[par];
            i = par;
        }
        heap[i] = item;
    }

    function pop() {
        const top = heap[0];
        const last = heap.pop();
        if (heap.length) {
            let i = 0;
            while (2 * i + 1 < heap.length) {
                let c = 2 * i + 1;
                if (c + 1 < heap.length && better(heap[c + 1], heap[c])) c++;
                if (!better(heap[c], last)) break;
                heap[i] = heap[c];
                i = c;
            }
            heap[i] = last;
        }
        return top;
    }

    function collect(node, l, r, x, y, acc) {
        if (y < l || r < x) return;
        if (x <= l && r <= y) {
            push({ val: mx[node] + acc, acc, l, r, node });
            return;
        }
        const m = (l + r) >> 1;
        collect(2 * node, l, m, x, y, acc + lz[node]);
        collect(2 * node + 1, m + 1, r, x, y, acc + lz[node]);
    }

    function lowerBound(key) {
        let lo = 0, hi = n;
        while (lo < hi) {
            const m = (lo + hi) >> 1;
            if (names[m] < key) lo = m + 1;
            else hi = m;
        }
        return lo;
    }

    build(1, 0, n - 1);
    const out = [];

    for (let i = 0; i < q; i++) {
        const type = s[p++], code = s[p++], v = Number(s[p++]);
        const x = lowerBound(code);
        const y = lowerBound(code + '{') - 1;

        if (type === "BOOST") {
            if (x <= y) update(1, 0, n - 1, x, y, v);
            continue;
        }
        if (x > y) {
            out.push("none");
            continue;
        }

        heap = [];
        collect(1, 0, n - 1, x, y, 0);
        const line = [];
        while (line.length < v && heap.length) {
            const t = pop();
            if (t.l === t.r) {
                line.push(names[t.l] + "=" + t.val);
                continue;
            }
            const m = (t.l + t.r) >> 1;
            const acc = t.acc + lz[t.node];
            const c = 2 * t.node;
            push({ val: mx[c] + acc, acc, l: t.l, r: m, node: c });
            push({ val: mx[c + 1] + acc, acc, l: m + 1, r: t.r, node: c + 1 });
        }
        out.push(line.join(" "));
    }
    console.log(out.join("\n"));
}

process.stdin.resume();
process.stdin.setEncoding("ascii");
_input = "";
process.stdin.on("data", function (input) {
    _input += input;
});

process.stdin.on("end", function () {
   processData(_input);
});