#pragma once

#include <sfc/alloc.h>
#include <sfc/time.h>

namespace evtx {

using namespace sfc;

enum class Level {
  Always = 0,
  Critical = 1,
  Error = 2,
  Warning = 3,
  Info = 4,
  Verbose = 5,
};

auto to_str(Level level) -> Str;

struct EvtxLog {
  String app = {};
  Level level = Level::Verbose;
  time::SysTime time = {};
  String message = {};
};

}  // namespace evtx
