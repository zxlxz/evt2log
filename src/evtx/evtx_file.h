#pragma once

#include "evtx_log.h"

namespace evtx {

using namespace sfc;

class EvtxFile {
  class Inn;
  Box<Inn> _inn = {};

 public:
  explicit EvtxFile();
  ~EvtxFile() noexcept;

  EvtxFile(EvtxFile&&) noexcept;
  EvtxFile& operator=(EvtxFile&&) noexcept;

  static auto open(Str path) -> EvtxFile;

  auto next() -> Option<EvtxLog>;
};

}  // namespace evtx
