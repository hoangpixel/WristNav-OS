"use strict";

// Time is monotonic milliseconds supplied by the host. Distance is in metres.
const GUIDANCE_TTL_MS = 15000;

function createNavigationState() {
  return { connected: true, lastSequence: 0, packet: null };
}

function setNavigationConnection(state, connected) {
  if (state.connected === connected) return state;
  return { ...state, connected, packet: null };
}

function receiveNavigationPacket(state, packet, now) {
  if (!state.connected) return { state, result: "offline" };
  if (packet.generatedAt > now) return { state, result: "future" };
  if (now - packet.generatedAt >= GUIDANCE_TTL_MS) return { state, result: "expired" };
  if (packet.sequence <= state.lastSequence) return { state, result: "outOfOrder" };
  return {
    state: { ...state, lastSequence: packet.sequence, packet },
    result: "accepted"
  };
}

function navigationView(state, now) {
  if (!state.connected) return { status: "offline" };
  const packet = state.packet;
  if (!packet) return { status: "waiting" };
  if (now - packet.generatedAt >= GUIDANCE_TTL_MS) return { status: "expired" };
  if (packet.status !== "navigation") return { status: packet.status };

  const { scenario, progress } = packet;
  if (progress >= 1) return { status: "arrived" };

  const remaining = scenario.totalMeters * (1 - progress);
  const pastTurn = progress >= scenario.turnAt;
  return {
    status: "navigation",
    maneuver: pastTurn ? "straight" : scenario.maneuver,
    turnDistance: pastTurn ? remaining : scenario.totalMeters * (scenario.turnAt - progress),
    street: scenario.street,
    speedKmh: scenario.speedKmh,
    remaining,
    etaSeconds: remaining / (scenario.speedKmh * 1000 / 3600),
    route: scenario.route,
    progress
  };
}

// Split a polyline by distance along its segments, rather than by waypoint count.
function splitRoute(route, progress) {
  const lengths = route.slice(1).map(([x, y], index) =>
    Math.hypot(x - route[index][0], y - route[index][1])
  );
  let remainingDistance = lengths.reduce((sum, length) => sum + length, 0) * progress;
  for (let index = 0; index < lengths.length; index += 1) {
    const length = lengths[index];
    if (remainingDistance <= length && length > 0) {
      const [x, y] = route[index];
      const [nextX, nextY] = route[index + 1];
      const fraction = remainingDistance / length;
      const point = [x + (nextX - x) * fraction, y + (nextY - y) * fraction];
      return {
        travelled: [...route.slice(0, index + 1), point],
        upcoming: [point, ...route.slice(index + 1)],
        point
      };
    }
    remainingDistance -= length;
  }
  const point = route[route.length - 1];
  return { travelled: route, upcoming: [point], point };
}
