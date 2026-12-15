// node tools/tests/test_text_lookups.mjs [driver] [baseline-commit]
import assert from 'node:assert/strict';
import { execFileSync, spawnSync } from 'node:child_process';
import { cpSync, mkdirSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { createServer } from 'node:net';
import { tmpdir } from 'node:os';
import { dirname, join, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';

const root = resolve(dirname(fileURLToPath(import.meta.url)), '../..');
const driver = resolve(process.argv[2] || join(root, process.platform === 'win32' ? 'bin/driver.exe' : 'bin/driver'));
const baseline = process.argv[3];
if (baseline) assert.match(baseline, /^[a-f0-9]{7,40}$/i, 'Expected a baseline commit hash');

async function run(commit) {
    const dir = mkdtempSync(join(tmpdir(), 'mud-text-'));
    console.log(`${commit || 'worktree'}: ${dir}`);
    const copy = (from, to = from) => cpSync(join(root, from), join(dir, to), { recursive: true });
    for (const file of ['include', 'mudcore/include', 'mudcore/inherit/save.c', 'feature/save.c',
        'feature/clean_up.c', 'data/e2c_dict.o', 'adm/single/simul_efun/message.c',
        'adm/single/simul_efun/gender.c']) copy(file);
    const maps = execFileSync('git', ['ls-files', '-z', 'help/map_*'], { cwd: root, encoding: 'utf8' })
        .split('\0').filter(Boolean);
    for (const file of maps) copy(file);
    for (const file of ['master.lpc', 'object.lpc']) copy('tools/tests/command_compatibility/' + file, 'tests/' + file);
    const regression = readFileSync(join(root, 'tools/tests/text_lookups.lpc'), 'utf8');
    writeFileSync(join(dir, 'tests/regression.lpc'), (commit ? '#define LOOKUP_BASELINE 1\n' : '') + regression);
    for (const file of ['file.c', 'json.c', 'charset.c']) copy('mudcore/system/kernel/simul_efun/' + file, 'tests/' + file);
    for (const file of ['adm/daemons/chinesed.c', 'adm/daemons/mapd.c', 'cmds/std/map.c', 'adm/single/simul_efun/ansi.c']) {
        if (commit) {
            mkdirSync(dirname(join(dir, file)), { recursive: true });
            writeFileSync(join(dir, file), execFileSync('git', ['show', `${commit}:${file}`], { cwd: root }));
        } else copy(file);
    }
    writeFileSync(join(dir, 'tests/sefun.lpc'), `
#include "file.c"
#include "json.c"
#include "charset.c"
#include "/adm/single/simul_efun/ansi.c"
#include "/adm/single/simul_efun/gender.c"
#include "/adm/single/simul_efun/message.c"
string base_name(object ob) { return explode(file_name(ob), "#")[0]; }
int playerp(object ob) { return ob->is_player(); }
string sort_string(string text, int width) { return text; }
`);
    mkdirSync(join(dir, 'log'));
    const listener = createServer();
    await new Promise((ready, reject) => listener.once('error', reject).listen(0, '127.0.0.1', ready));
    const port = listener.address().port;
    await new Promise(done => listener.close(done));
    writeFileSync(join(dir, 'driver.cfg'), [
        'name : Text lookup regression', 'mud ip : 127.0.0.1', 'port number : ' + port,
        'mudlib directory : ' + dir.replaceAll('\\', '/'), 'log directory : /log', 'debug log file : debug.log',
        'include directories : /include:/mudcore/include', 'global include file : <globals.h>',
        'master file : /tests/master', 'simulated efun file : /tests/sefun', 'gametick msec : 10',
    ].join('\n') + '\n');
    const result = spawnSync(driver, ['driver.cfg'], { cwd: dir, windowsHide: true, timeout: 90000, encoding: 'utf8' });
    if (result.error) throw result.error;
    const log = result.stdout + result.stderr;
    console.log(log.split(/\r?\n/).filter(line => /LOOKUP |COMMAND |error:|FAIL:|warning:/.test(line)).join('\n'));
    assert.ok(result.status === 0 && log.includes('COMMAND PASS') && log.includes('LOOKUP files ' + maps.length + ' checked'),
        'Driver failed or incomplete map coverage in ' + dir);
    const output = readFileSync(join(dir, 'maps.txt'));
    const times = Object.fromEntries([...log.matchAll(/LOOKUP (\w+) (\d+) ns/g)].map(([, key, ns]) => [key, Number(ns)]));
    assert.ok(output.length);
    for (const key of ['maps_first', 'other_first', 'single', 'maps', 'other_maps', 'sparse',
        'combined', 'skill_first_batch', 'skill', 'restore_and_first']) assert.ok(times[key] > 0, 'Missing measurement ' + key);
    rmSync(dir, { recursive: true });
    return { output, times };
}

const before = baseline && await run(baseline);
const after = await run();
if (before) {
    assert.ok(after.output.equals(before.output), 'Map output changed');
    console.log('Identical map output: ' + after.output.length + ' bytes');
    for (const key of Object.keys(after.times))
        console.log(`${key}: ${(before.times[key] / after.times[key]).toFixed(2)}x`);
}
