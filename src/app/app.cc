#include "app/app.h"

namespace cirs::app {

App::App(std::string_view app_name) : _app_name{app_name} {}

App::~App() = default;

App::App(App&&) noexcept = default;

App& App::operator=(App&&) noexcept = default;

void App::set_author(std::string_view author) {
  _author = author;
}

void App::set_about(std::string_view about) {
  _about = about;
}

auto App::has_set(std::string_view name) const -> bool {
  const auto opt = this->get_opt(name);
  if (!opt) {
    return false;
  }
  return opt->is_set;
}

auto App::get_val(std::string_view name) const -> std::string_view {
  const auto opt = this->get_opt(name);
  if (!opt) {
    return "";
  }
  return opt->value;
}

void App::print_help() const {
  this->print_about();
  ::printf("\n");
  this->print_usage();
  this->print_opts();
}

void App::add_flag(char short_name, std::string_view long_name, std::string_view description) {
  _opts.push_back(Opt{
      .short_name = short_name,
      .long_name = std::string(long_name),
      .description = std::string(description),
      .is_arg = false,
  });
}

void App::add_arg(char short_name, std::string_view long_name, std::string_view description) {
  _opts.push_back(Opt{
      .short_name = short_name,
      .long_name = std::string(long_name),
      .description = std::string(description),
      .is_arg = true,
  });
}

void App::parse_cmdline(int argc, const char* argv[]) {
  auto prev_opt = static_cast<Opt*>(nullptr);
  for (int i = 1; i < argc; ++i) {
    const auto arg = std::string_view{argv[i]};
    if (arg.empty()) {
      continue;
    }

    if (arg[0] == '-') {
      const auto key = arg.substr(arg[1] == '-' ? 2 : 1);
      prev_opt = this->get_opt(key);
      if (!prev_opt) {
        continue;
      }
      prev_opt->is_set = true;
      continue;
    }

    if (prev_opt != nullptr) {
      prev_opt->value = arg;
      prev_opt = nullptr;
      continue;
    }

    this->set_positional_arg(arg);
  }
}

auto App::get_opt(std::string_view name) const -> Opt* {
  for (auto& opt : _opts) {
    if ((name.size() == 1 && opt.short_name == name[0]) || opt.long_name == name) {
      return const_cast<Opt*>(&opt);
    }
  }
  return nullptr;
}

void App::set_positional_arg(std::string_view val) {
  for (auto& opt : _opts) {
    if (opt.is_arg && !opt.is_set) {
      opt.value = val;
      opt.is_set = true;
      return;
    }
  }
}

void App::print_about() const {
  if (!_about.empty()) {
    ::printf("%s\n", _about.c_str());
  }
  if (!_author.empty()) {
    ::printf("Author: %s\n", _author.c_str());
  }
}

void App::print_usage() const {
  ::printf("Usage: %s", _app_name.c_str());
  for (const auto& opt : _opts) {
    if (opt.is_arg) {
      const auto& arg = opt.long_name;
      ::printf(" [%s]", arg.c_str());
    }
  }
  ::printf("\n");
}

void App::print_opts() const {
  ::printf("Options:\n");
  for (const auto& opt : _opts) {
    char prefix[64];
    if (opt.short_name == 0) {
      ::snprintf(prefix, sizeof(prefix), "     --%s", opt.long_name.c_str());
    } else {
      //::printf("  -%c,", opt.short_name);
      ::snprintf(prefix, sizeof(prefix), "  -%c, --%s", opt.short_name, opt.long_name.c_str());
    }
    ::printf("%-32s %s\n", prefix, opt.description.c_str());
  }
}

}  // namespace cirs::app
