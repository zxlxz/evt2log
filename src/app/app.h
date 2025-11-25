#include <string_view>
#include <string>
#include <vector>

namespace cirs::app {

class App {
  struct Opt {
    char short_name;
    std::string long_name;
    std::string description;

    bool is_arg = false;
    uint32_t accept_args_cnt = 0;

    std::string value = {};
    bool is_set = false;
  };

  std::string _app_name;
  std::string _author;
  std::string _about;
  std::vector<Opt> _opts = {};

 public:
  App(std::string_view app_name);
  ~App();

  App(App&&) noexcept;
  App& operator=(App&&) noexcept;

  void set_author(std::string_view author);
  void set_about(std::string_view about);

  auto has_set(std::string_view name) const -> bool;
  auto get_val(std::string_view name) const -> std::string_view;

  void add_flag(char short_name, std::string_view long_name, std::string_view description);
  void add_arg(char short_name, std::string_view long_name, std::string_view description);

  void print_help() const;
  void parse_cmdline(int argc, const char* argv[]);

 private:
  auto get_opt(std::string_view name) const -> Opt*;
  void set_positional_arg(std::string_view val);

  void print_about() const;
  void print_usage() const;
  void print_opts() const;
};

}  // namespace cirs::app
