// Runs the browser engine port against the recorded test vectors:  bun mac/tests/web_engine_test.js [file...]
const fs = require('fs');
const path = require('path');
const { Engine } = require('../../docs/demo/engine.js');
const files = process.argv.slice(2).length ? process.argv.slice(2) : ['vectors.tsv', 'edge_vectors.tsv'];
let total = 0, failed = 0;
for (const name of files) {
    const file = fs.existsSync(name) ? name : path.join(__dirname, name);
    for (const raw of fs.readFileSync(file, 'utf8').split(/\r?\n/)) {
        if (!raw.trim()) continue;
        const f = raw.split('|');
        if (f.length !== 4) continue;
        const e = new Engine();
        let rad = !/^deg\b/.test(f[0]) && false;
        for (const k of f[0].trim().split(/\s+/)) {
            if (k === 'rad') e.setDegrees(false);
            else if (k === 'deg') e.setDegrees(true);
            else e.press(k);
        }
        total++;
        if (e.entry() !== f[1] || e.expression() !== f[2] || e.memoryShown() !== (f[3] === '1')) {
            if (++failed <= 25)
                console.log('FAIL ' + f[0] + '\n  want ' + f[1] + ' | ' + f[2] + '\n  got  ' + e.entry() + ' | ' + e.expression());
        }
    }
}
console.log((total - failed) + '/' + total + ' passed');
process.exit(failed ? 1 : 0);
