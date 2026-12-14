// The NVS of the failed starts and the locks (FW-S19, FW-S57): one block in
// the namespace `locks`, key `state`, in the form of logic/locks.h. The
// logic decides, this side only reads and writes the block.
#pragma once

#include "logic/locks.h"

namespace lock_store {

// The store. Only the task of the control loop uses it.
logic::locks::Store& store();

}  // namespace lock_store
