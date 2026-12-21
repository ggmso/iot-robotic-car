'use strict';

const assert = require('node:assert/strict');
const fs = require('node:fs');
const path = require('node:path');
const flows = JSON.parse(fs.readFileSync(path.join(__dirname, 'flows.json'), 'utf8'));
const ids = new Set(flows.map(n => n.id));
assert.equal(flows.length, 398);
assert.equal(ids.size, flows.length);

for (const n of flows) {
  for (const field of ['z', 'broker', 'clientNode', 'group', 'tab']) {
    if (n[field] && !(n.type === 'mqtt-broker' && field === 'broker')) {
      assert(ids.has(n[field]), `Missing ${field} reference in ${n.id}`);
    }
  }
  for (const id of [...(n.wires || []).flat(), ...(n.links || [])]) {
    assert(ids.has(id), `Missing wire/link reference ${id}`);
  }
}
const prefix = '/your-unique-lab-robot';
const telemetry = ['Temperatura', 'Humidade', 'Luz/Ambiente', 'Luz/IR', 'Luz/Exposicao',
  'DistanciaF', 'DistanciaT', 'Chuva', 'Ar', 'Velocidade', 'Inclinacao', 'Gas'];
const commands = ['Buzzer', 'Led', 'MOV_MSG', 'MOV1', 'MOV2', 'Motor', 'Forward',
  'Backwards', 'Left', 'Right'];
assert.deepEqual(flows.filter(n => n.type === 'mqtt in').map(n => n.topic).sort(),
  telemetry.map(t => `${prefix}/${t}`).sort());
assert.deepEqual(flows.filter(n => n.type === 'mqtt out').map(n => n.topic).sort(),
  commands.map(t => `${prefix}/RX/${t}`).sort());
for (const n of flows.filter(n => n.type === 'tab')) assert.equal(n.disabled, true);
const broker = flows.find(n => n.type === 'mqtt-broker');
assert.equal(broker.broker, '127.0.0.1');
assert.equal(broker.autoConnect, false);
const db = flows.find(n => n.type === 'mongodb4-client');
assert.equal(db.uri, 'mongodb://127.0.0.1:27017/robot_explorer');
assert.equal(db.hostname, '127.0.0.1');
assert.equal(db.protocol, 'mongodb');
const functions = flows.filter(n => n.type === 'function');
assert.equal(functions.length, 100);
for (const n of functions) {
  for (const field of ['func', 'initialize', 'finalize']) {
    if (n[field]) new Function('msg','node','context','flow','global','env','RED',n[field]);
  }
}
const run = (n, msg) => new Function('msg', n.func)(msg);
const selectors = functions.filter(n => n.func.includes('objetos[objetos.length - 1]'));
assert.equal(selectors.length, 12);
for (const n of selectors) {
  assert.equal(run(n, {payload: []}), null, n.name);
  assert.equal(run(n, {payload: undefined}), null, n.name);
  assert.equal(run(n, {payload: [{valor: 0}, {valor: 1}]}).payload,
    n.name === 'Seleciona Chuva' ? 0 : 1, n.name);
}
const wrap = functions.find(n => n.name === 'Mudar payload');
assert.equal(run(wrap, {payload: 'WASD'}).payload, 'Mov_WASD_MSG');
for (const [name, type] of [['Adiciona Temperatura','temperatura'], ['Adiciona Gas','gas']]) {
  const r = run(functions.find(n => n.name === name), {payload: 21});
  assert.equal(r.operation, 'insertOne');
  assert.equal(r.payload.tipo, type);
  assert.equal(r.payload.valor, 21);
  assert(Number.isFinite(Date.parse(r.payload.time)));
}
console.log('PASS: 398 nodes, valid references, 22 MQTT topics, safe defaults, 100 function syntax checks and sample transformations.');
