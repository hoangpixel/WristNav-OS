"use strict";

function createMockTransport({ now, schedule, cancel, deliver }) {
  let sequence = 0;
  const pending = new Set();

  return {
    send(update, delay = 0) {
      const packet = { ...update, sequence: ++sequence, generatedAt: now() };
      if (delay === 0) {
        deliver(packet);
        return;
      }
      const timer = schedule(() => {
        pending.delete(timer);
        deliver(packet);
      }, delay);
      pending.add(timer);
    },

    clearPending() {
      for (const timer of pending) cancel(timer);
      pending.clear();
    }
  };
}
