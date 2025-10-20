#include "evtx_log.h"

namespace evtx {

auto to_str(Level level) -> Str {
  const Str level_strs[] = {"**", "XX", "EE", "WW", "II"};
  const auto level_idx = static_cast<u32>(level);

  if (level_idx >= Slice{level_strs}.len()) {
    return "**";
  }

  return level_strs[level_idx];
}

}  // namespace evtx
