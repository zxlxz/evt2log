#include "evtx_file.h"

// WINDOWS API
#include <windows.h>
#include <winevt.h>

namespace evtx {

template <int N>
static auto u8_to_wchar(Str src, wchar_t (&dst)[N]) -> usize {
  const auto src_len = static_cast<int>(src.len());
  const auto ret = ::MultiByteToWideChar(CP_UTF8, 0, src.as_ptr(), src_len, dst, N);
  return ret >= 0 ? static_cast<usize>(ret) : 0U;
}

template <int N>
static auto wchar_to_u8(const wchar_t* src, char (&dst)[N]) -> Str {
  const auto ret = ::WideCharToMultiByte(CP_UTF8, 0, src, -1, dst, N, nullptr, nullptr);
  if (ret <= 0) {
    return {};
  }
  return {dst, static_cast<usize>(ret - 1)};
}

template <int N>
static auto evt_render(EVT_HANDLE ctx, EVT_HANDLE evt, EVT_VARIANT (&buff)[N]) -> u32 {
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

  auto to_str() const -> Str {
    static char buf[4096] = "UNKNOWN";
    if (this->Type == EvtVarTypeString) {
      return wchar_to_u8(this->StringVal, buf);
    }
    return "(UNKNOWN)";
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

  auto next() -> Option<EvtxLog> {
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

    char app_name[128] = {};
    wchar_to_u8(buff[EvtSystemProviderName].StringVal, app_name);

    const auto level_val = buff[EvtSystemLevel].ByteVal;
    const auto time_ns = buff[EvtSystemTimeCreated].FileTimeVal * 100U;

    res.app = String::from(Str::from_cstr(app_name));
    res.level = static_cast<Level>(min(level_val, 5));
    res.time = time::SysTime{time_ns};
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

      const auto s = evt.to_str().trim();
      if (s.len() == 0) {
        continue;
      }
      if (j != 0) {
        res.message.push_str("; ");
      }
      res.message.push_str(s);
      ++j;
    }

    return true;
  }
};

EvtxFile::EvtxFile() = default;
EvtxFile::~EvtxFile() noexcept = default;

EvtxFile::EvtxFile(EvtxFile&& other) noexcept = default;
EvtxFile& EvtxFile::operator=(EvtxFile&& other) noexcept = default;

auto EvtxFile::open(Str path) -> EvtxFile {
  wchar_t os_path[1024] = {};
  u8_to_wchar(path, os_path);

  const auto handle = ::EvtQuery(nullptr, os_path, L"*", EvtQueryFilePath);

  auto res = EvtxFile{};
  res._inn = Box<Inn>::xnew(handle);
  return res;
}

auto EvtxFile::next() -> Option<EvtxLog> {
  if (!_inn) {
    return {};
  }
  return _inn->next();
}

}  // namespace evtx
