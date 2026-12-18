"use strict";

const assert = require("node:assert/strict");
const fs = require("node:fs");
const path = require("node:path");
const vm = require("node:vm");

const source = path.join(__dirname, "../../simulator/navigation-state.js");
const simulator = vm.createContext({});
vm.runInContext(fs.readFileSync(source, "utf8"), simulator, { filename: source });
const { createNavigationState, setNavigationConnection, receiveNavigationPacket, navigationView } = simulator;

let state;
let count = 0;
let sharedCases = 0;
let run = false;
let lineNumber = 0;
const fixture = path.join(__dirname, "cases.tsv");
for (const line of fs.readFileSync(fixture, "utf8").split(/\r?\n/)) {
    lineNumber++;
    if (!line || line.startsWith("#")) continue;
    const [event, ...fields] = line.split("\t");
    const label = "cases.tsv:" + lineNumber;
    if (event === "case") {
        assert.equal(fields.length, 2, label);
        assert.ok(["shared", "embedded"].includes(fields[1]), label);
        run = fields[1] === "shared";
        if (run) {
            sharedCases++;
            state = createNavigationState();
        }
        continue;
    }
    if (!run) continue;

    switch (event) {
        case "link":
            assert.ok(fields.length === 1 && ["0", "1"].includes(fields[0]), label);
            state = setNavigationConnection(state, fields[0] === "1");
            break;
        case "packet": {
            assert.equal(fields.length, 12, label);
            const [now, generated, sequence, , status, maneuver, total, progress, turn, speed, street, expected] = fields;
            const packet = {
                sequence: Number(sequence),
                generatedAt: Number(generated),
                status,
                progress: Number(progress) / 1000,
                scenario: { maneuver, totalMeters: Number(total), turnAt: Number(turn) / 1000, speedKmh: Number(speed), street }
            };
            const received = receiveNavigationPacket(state, packet, Number(now));
            assert.equal(received.result, expected, label);
            state = received.state;
            count++;
            break;
        }
        case "view": {
            const [now, status, ...expected] = fields;
            const view = navigationView(state, Number(now));
            assert.equal(view.status, status, label);
            if (status === "navigation") {
                const values = [
                    view.maneuver, Math.round(view.turnDistance * 1000), Math.round(view.remaining * 1000),
                    Math.round(view.etaSeconds * 1000), view.speedKmh, Math.round(view.progress * 1000), view.street
                ];
                assert.deepEqual(values.map(String), expected, label);
            } else {
                assert.equal(expected.length, 0, label);
                assert.deepEqual(Object.keys(view), ["status"], label);
            }
            count++;
            break;
        }
        default:
            assert.fail(label + " unknown event " + event);
    }
}
assert.ok(sharedCases > 0 && count > 0, "No shared checks were run");
console.log("Simulator JavaScript: " + count + " shared checks passed across " + sharedCases + " scenarios.");
