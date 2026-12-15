// Runs the LPC benchmark probe in a disposable MUDLIB and prints its JSON.
// Usage: node tools/tests/perf_bench/run.mjs [--driver <path>] [--json <file>] [--repeat N]
// --repeat runs the isolated probe N times and keeps the median per metric,
// which suppresses single-run scheduling noise on shared machines.
import { cpSync, existsSync, mkdirSync, mkdtempSync, readFileSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { dirname, join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';
import { execFileSync, spawn } from 'node:child_process';
import { createServer, createConnection } from 'node:net';

const root = resolve(dirname(fileURLToPath(import.meta.url)), '../../..');
const args = process.argv.slice(2);
const argValue = name => {
    const index = args.indexOf(name);
    return index >= 0 ? args[index + 1] : undefined;
};
const driver = resolve(argValue('--driver') || join(root, 'bin/driver.exe'));
const jsonOut = argValue('--json');
const repeat = Math.max(1, Number(argValue('--repeat')) || 1);
const excluded = /^(?:backup|bin|binaries|data|doc|docs|dump|fluffos|grant|help|log|ai|openspec|temp|version|www|tools)\//;

function buildSandbox() {
    const sandbox = mkdtempSync(join(tmpdir(), 'mud-perf-bench-'));
    const git = (dir, a) => execFileSync('git', ['-C', dir, ...a], { encoding: 'utf8', maxBuffer: 32 * 1024 * 1024 });
    const files = new Set([
        ...git(root, ['ls-files', '-z']).split('\0'),
        ...git(root, ['ls-files', '--others', '--exclude-standard', '-z']).split('\0'),
        ...git(join(root, 'mudcore'), ['ls-files', '-z']).split('\0').map(file => 'mudcore/' + file),
    ]);
    const put = (file, text) => {
        mkdirSync(dirname(join(sandbox, file)), { recursive: true });
        writeFileSync(join(sandbox, file), text, 'utf8');
    };
    for (const file of files) {
        if (!/\.(?:c|lpc|h)$/.test(file) || excluded.test(file) || !existsSync(join(root, file))
            || file.split('/').some(part => part === 'tests' || part.startsWith('.'))) continue;
        mkdirSync(dirname(join(sandbox, file)), { recursive: true });
        cpSync(join(root, file), join(sandbox, file));
    }
    for (const dir of ['tests', 'log', 'data', 'log/static']) mkdirSync(join(sandbox, dir), { recursive: true });
    for (const dataFile of ['data/e2c_dict.o', 'data/emoted.o']) {
        if (existsSync(join(root, dataFile))) cpSync(join(root, dataFile), join(sandbox, dataFile));
    }
    // The nature tables are runtime data outside the LPC include graph.
    const natureSource = join(root, 'adm/etc/nature');
    const natureDest = join(sandbox, 'adm/etc/nature');
    if (existsSync(natureSource)) { mkdirSync(natureDest, { recursive: true }); cpSync(natureSource, natureDest, { recursive: true }); }
    for (const file of ["master.lpc", "bench.lpc", "bench_actor.lpc"]) {
        put('tests/' + file, readFileSync(join(root, 'tools/tests/perf_bench', file), 'utf8'));
    }
    put('adm/etc/wizlist', '# Isolated benchmark host: no administrators.\n');
    return { sandbox, put };
}

async function runOnce() {
    const { sandbox, put } = buildSandbox();
    const listener = createServer();
    await new Promise((done, reject) => { listener.once('error', reject); listener.listen(0, '127.0.0.1', done); });
    const port = listener.address().port;
    await new Promise(done => listener.close(done));
    put('driver.cfg', [
        'name : Perf Bench', 'mud ip : 127.0.0.1', 'port number : ' + port,
        'mudlib directory : ' + sandbox.replaceAll('\\', '/'), 'log directory : /log',
        'debug log file : debug.log', 'master file : /tests/master',
        'simulated efun file : /adm/single/simul_efun',
        'include directories : /include:/mudcore/include', 'global include file : <globals.h>',
        'gametick msec : 100',
    ].join('\n') + '\n');

    const result = await new Promise((done, reject) => {
        const child = spawn(driver, ['driver.cfg'], { cwd: sandbox, windowsHide: true });
        let output = '';
        let socket = null;
        const timer = setTimeout(() => { child.kill(); }, 180000);
        for (const stream of [child.stdout, child.stderr]) {
            stream.setEncoding('utf8');
            stream.on('data', text => {
                output += text;
                if (!socket && output.includes('Initializations complete.')) {
                    // One connection triggers the master's benchmark probe.
                    socket = createConnection({ host: '127.0.0.1', port });
                    socket.on('data', () => {});
                    socket.on('error', () => {});
                }
            });
        }
        child.on('error', error => { clearTimeout(timer); reject(error); });
        child.on('close', code => {
            clearTimeout(timer);
            if (socket) socket.destroy();
            done({ code, output });
        });
    });

    const log = join(sandbox, 'log/debug.log');
    const text = result.output + (existsSync(log) ? readFileSync(log, 'utf8') : '');
    const lines = text.split(/\r?\n/);
    const jsonLine = lines.find(line => line.startsWith('BENCH JSON: '));
    if (!jsonLine || !lines.includes('BENCH PASS')) {
        console.error('Benchmark did not report results; sandbox: ' + sandbox);
        console.error(lines.filter(line => /BENCH|FAIL:|error:|warning:/i.test(line)).join('\n'));
        process.exit(1);
    }
    return { sandbox, lines, data: JSON.parse(jsonLine.slice('BENCH JSON: '.length)) };
}

const runs = [];
for (let i = 0; i < repeat; i++) {
    const run = await runOnce();
    runs.push(run);
    if (repeat === 1) console.log('Isolated perf bench: ' + run.sandbox);
    console.log(run.lines.filter(line => /BENCH|FAIL:|error:|warning:/i.test(line)).join('\n'));
}

let data = runs[0].data;
if (repeat > 1) {
    const median = (values) => {
        const sorted = [...values].sort((x, y) => x - y);
        return sorted[Math.floor(sorted.length / 2)];
    };
    data = {};
    for (const name of Object.keys(runs[0].data)) {
        const rows = runs.map(run => run.data[name]).filter(Boolean);
        const avg = median(rows.map(row => row.avg_ns));
        data[name] = {
            name,
            unit: rows[0].unit,
            rounds: rows[0].rounds,
            total_ns: avg * rows[0].rounds,
            avg_ns: avg,
        };
    }
    console.log(`\n中位数汇总（${repeat} 次运行）：`);
    for (const name of Object.keys(data).sort()) {
        console.log(`BENCH ${name} | avg ${data[name].avg_ns} ns (median)`);
    }
}

if (jsonOut) writeFileSync(resolve(jsonOut), JSON.stringify(data, null, 2) + '\n', 'utf8');
