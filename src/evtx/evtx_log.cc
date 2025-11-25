#include "evtx_log.h"
#include <Windows.h>

namespace cirs::evtx {

using namespace std::string_view_literals;

template <size_t N>
static auto fmt_time_str(uint64_t filetime, char (&buff)[N]) -> std::string_view {
  const auto ft = FILETIME{
      .dwLowDateTime = static_cast<uint32_t>(filetime & 0xFFFFFFFF),
      .dwHighDateTime = static_cast<uint32_t>(filetime >> 32),
  };

  auto st = SYSTEMTIME{};
  ::FileTimeToSystemTime(&ft, &st);

  ::snprintf(buff,
             N,
             "%04d-%02d-%02dT%02d:%02d:%02d.%03d",
             st.wYear,
             st.wMonth,
             st.wDay,
             st.wHour,
             st.wMinute,
             st.wSecond,
             st.wMilliseconds);
  return std::string_view{buff};
}

static auto fmt_level_str(Level level) -> std::string_view {
  const std::string_view level_strs[] = {"info"sv, "fatal"sv, "error"sv, "warn"sv, "info"sv, "debug"sv};
  const auto level_idx = static_cast<uint32_t>(level);

  if (level_idx >= std::size(level_strs)) {
    return "info";
  }

  return level_strs[level_idx];
}

static auto trim_string(std::string_view str) -> std::string_view {
  auto start = 0u;
  auto end = str.size();

  while (start < end && std::isspace(static_cast<unsigned char>(str[start]))) {
    ++start;
  }
  while (end > start && std::isspace(static_cast<unsigned char>(str[end - 1]))) {
    --end;
  }

  return str.substr(start, end - start);
}

void EvtxLog::format_plain(std::string& buf) const {
  char time_buf[32] = {};
  const auto time_str = fmt_time_str(this->time, time_buf);
  const auto level_str = fmt_level_str(this->level);
  const auto message_str = trim_string(this->message);

  // write to buf
  buf.clear();
  buf.reserve(64 + message_str.size());
  buf.append(time_str);
  buf.append(" [");
  buf.append(level_str);
  buf.append("] [");
  if (this->app.size() < 12) {
    buf.append(12 - this->app.size(), ' ');
  }
  buf.append(this->app);
  buf.append("] ");
  buf.append(message_str);
}

void EvtxLog::format_json(std::string& buf) const {
  char time_buf[32] = {};
  const auto time_str = fmt_time_str(this->time, time_buf);
  const auto level_str = fmt_level_str(this->level);
  const auto message_str = trim_string(this->message);

  // write to buf
  buf.clear();
  buf.reserve(64 + message_str.size());
  buf.append("{");

  buf.append("time: \"");
  buf.append(time_str);
  buf.append("\",");

  buf.append(" app: \"");
  buf.append(this->app);
  buf.append("\",");

  buf.append(" level: \"");
  buf.append(level_str);
  buf.append("\",");

  buf.append(" message: \"");
  for (auto c : message_str) {
    if (c < 0 || c > 127) {
      continue;
    }
    if (c == '\n') {
      buf.append("\\n");
      continue;
    }
    if (!::isprint(c)) {
      continue;
    }
    if (c == '\"' || c == '\\') {
      buf.append("\\");
    }
    buf.push_back(c);
  }
  buf.append("\"");

  buf.append("}");
}

}  // namespace cirs::evtx
