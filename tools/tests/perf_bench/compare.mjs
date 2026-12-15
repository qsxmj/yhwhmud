// Compares two perf_bench JSON files and prints the per-metric speedup.
// Usage: node tools/tests/perf_bench/compare.mjs <baseline.json> <after.json> [--min-ratio N]
import { readFileSync } from 'node:fs';

const [baselineFile, afterFile, ...rest] = process.argv.slice(2);
if (!baselineFile || !afterFile) {
    console.error('用法：node tools/tests/perf_bench/compare.mjs <baseline.json> <after.json> [--min-ratio N]');
    process.exit(2);
}
const minIndex = rest.indexOf('--min-ratio');
const minRatio = minIndex >= 0 ? Number(rest[minIndex + 1]) : 0;

const baseline = JSON.parse(readFileSync(baselineFile, 'utf8'));
const after = JSON.parse(readFileSync(afterFile, 'utf8'));

const rows = [];
for (const name of Object.keys(after)) {
    if (!baseline[name]) continue;
    const before = baseline[name].avg_ns;
    const now = after[name].avg_ns;
    const ratio = now > 0 ? before / now : Infinity;
    if (ratio >= minRatio) rows.push({ name, before, now, ratio });
}
rows.sort((a, b) => b.ratio - a.ratio);

const pad = (text, width) => String(text).padStart(width);
console.log(`${'指标'.padEnd(32)} ${'优化前(ns)'.padStart(12)} ${'优化后(ns)'.padStart(12)}  倍数`);
for (const row of rows) {
    console.log(`${row.name.padEnd(32)} ${pad(row.before.toLocaleString('en-US'), 12)} `
        + `${pad(row.now.toLocaleString('en-US'), 12)}  x${row.ratio.toFixed(2)}`);
}
