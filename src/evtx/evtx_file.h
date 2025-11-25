#pragma once

#include "evtx_log.h"
#include <optional>
#include <memory>

namespace cirs::evtx {

class EvtxFile {
  class Inn;
  std::unique_ptr<Inn> _inn = {};

 public:
  explicit EvtxFile(std::string_view path);
  ~EvtxFile() noexcept;

  EvtxFile(EvtxFile&&) noexcept;
  EvtxFile& operator=(EvtxFile&&) noexcept;

  auto next() -> std::optional<EvtxLog>;
};

}  // namespace evtx
