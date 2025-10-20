#include "evtx/evtx_file.h"
#include <sfc/io.h>

using namespace evtx;
using namespace sfc;

void run(Str evt_path) {
  auto file = EvtxFile::open(evt_path);

  while (auto opt = file.next()) {
    const auto& item = *opt;

    const auto level_str = to_str(item.level);
    const auto time_str = time::DateTime::from_utc(item.time);

    io::println("{} [{}] [{:12s}] {}", time_str, level_str, item.app, item.message);
  }
}
