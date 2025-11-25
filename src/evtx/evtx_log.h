#pragma once

#include <string>
#include <string_view>

namespace cirs::evtx {

enum class Level {
  Always = 0,
  Critical = 1,
  Error = 2,
  Warning = 3,
  Info = 4,
  Verbose = 5,
};

struct EvtxLog {
  std::string app = {};
  Level level = Level::Verbose;
  uint64_t time = {};
  std::string message = {};

 public:
  void format_plain(std::string& buf) const;
  void format_json(std::string& buf) const;
};

}  // namespace cirs::evtx
