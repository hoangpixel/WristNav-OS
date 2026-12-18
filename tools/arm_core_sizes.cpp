#include "navigation_core.hpp"

// Symbol lengths expose the target ABI's sizeof values in the ARM object.
// This translation unit is for inspection only.
extern "C" {
unsigned char wristnav_probe_core_size[sizeof(wristnav::NavigationCore)];
unsigned char wristnav_probe_snapshot_size[sizeof(wristnav::Snapshot)];
}
