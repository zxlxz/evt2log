#include "evtx_file.h"

// WINDOWS API
#include <windows.h>
#include <winevt.h>

// stdc++
#include <filesystem>

namespace cirs::evtx {

static auto ws_to_utf8(std::wstring_view ws) -> std::string {
  if (ws.empty()) {
    return {};
  }
  const auto ws_len = static_cast<int>(ws.size());
  const auto u8_len = ::WideCharToMultiByte(CP_UTF8, 0, ws.data(), ws_len, nullptr, 0, nullptr, nullptr);
  if (u8_len <= 0) {
    return {};
  }

  auto u8 = std::string{};
  u8.resize(static_cast<size_t>(u8_len));
  ::WideCharToMultiByte(CP_UTF8, 0, ws.data(), ws_len, u8.data(), u8_len, nullptr, nullptr);
  return u8;
}

template <int N>
static auto evt_render(EVT_HANDLE ctx, EVT_HANDLE evt, EVT_VARIANT (&buff)[N]) -> size_t {
  auto buff_len = 0UL;
  auto prop_cnt = 0UL;
  ::EvtRender(ctx, evt, EvtRenderEventValues, N, buff, &buff_len, &prop_cnt);
  return prop_cnt;
}

struct EvtVariant : ::EVT_VARIANT {
  auto is_str() const -> bool {
    const auto t = this->Type;
    return t == EvtVarTypeString || t == EvtVarTypeAnsiString;
  }

  auto to_string() const -> std::string {
    if (this->Type == EvtVarTypeString) {
      const auto ws = std::wstring_view{this->StringVal};
      return ws_to_utf8(ws);
    }

    if (this->Type == EvtVarTypeAnsiString) {
      const auto as = std::string_view{this->AnsiStringVal};
      return std::string(as);
    }

    return std::string("(UNKNOWN)");
  }
};

class EvtxFile::Inn {
  EVT_HANDLE _query = nullptr;
  EVT_HANDLE _sys_ctx = nullptr;
  EVT_HANDLE _usr_ctx = nullptr;

 public:
  explicit Inn(EVT_HANDLE query) noexcept : _query{query} {
    _sys_ctx = ::EvtCreateRenderContext(0, nullptr, EvtRenderContextSystem);
    _usr_ctx = ::EvtCreateRenderContext(0, nullptr, EvtRenderContextUser);
  }

  ~Inn() {
    _sys_ctx&& ::EvtClose(_sys_ctx);
    _usr_ctx&& ::EvtClose(_usr_ctx);
    _query&& ::EvtClose(_query);
  }

  auto next() -> std::optional<EvtxLog> {
    if (_query == nullptr) {
      return {};
    }

    auto ret = 0UL;
    auto evt = static_cast<void*>(nullptr);
    if (!::EvtNext(_query, 1, &evt, INFINITE, 0, &ret)) {
      return {};
    }

    if (evt == nullptr) {
      return {};
    }

    auto res = EvtxLog{};
    this->parse_sys(res, evt);
    this->parse_usr(res, evt);
    return static_cast<EvtxLog&&>(res);
  }

 private:
  auto parse_sys(EvtxLog& res, EVT_HANDLE evt) -> bool {
    ::EVT_VARIANT buff[1024] = {};
    const auto cnt = evt_render(_sys_ctx, evt, buff);

    if (cnt < EvtSystemPropertyIdEND) {
      return false;
    }

    const auto app_name = std::wstring_view{buff[EvtSystemProviderName].StringVal};
    const auto level_val = buff[EvtSystemLevel].ByteVal;
    const auto time_val = buff[EvtSystemTimeCreated].FileTimeVal;

    res.app = ws_to_utf8(app_name);
    res.level = static_cast<Level>(min(level_val, 5));
    res.time = time_val;
    return true;
  }

  auto parse_usr(EvtxLog& res, EVT_HANDLE evt) -> bool {
    ::EVT_VARIANT buff[4096U] = {};
    const auto cnt = evt_render(_usr_ctx, evt, buff);

    for (auto i = 0U, j = 0U; i < cnt; ++i) {
      const auto evt = EvtVariant{buff[i]};
      if (!evt.is_str()) {
        continue;
      }

      const auto s = evt.to_string();
      if (s.size() == 0) {
        continue;
      }
      if (j != 0) {
        res.message.append("; ");
      }
      res.message.append(s);
      ++j;
    }

    return true;
  }
};

EvtxFile::EvtxFile(std::string_view path) {
  auto os_path = std::filesystem::path(path);

  const auto handle = ::EvtQuery(nullptr, os_path.c_str(), L"*", EvtQueryFilePath);
  if (handle != nullptr) {
    _inn = std::make_unique<Inn>(handle);
  }
}

EvtxFile::~EvtxFile() noexcept = default;

EvtxFile::EvtxFile(EvtxFile&& other) noexcept = default;

EvtxFile& EvtxFile::operator=(EvtxFile&& other) noexcept = default;

auto EvtxFile::next() -> std::optional<EvtxLog> {
  if (!_inn) {
    return {};
  }
  return _inn->next();
}

}  // namespace evtx
