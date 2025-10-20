#include <sfc/io.h>
#include <sfc/app.h>

using namespace sfc;

void run(Str evt_path);

int main(int argc, const char* argv[]) {
  auto app = app::Clap{"evt2log"};
  app.set_author("Calvin,Zhu <xueling.zhu@philips.com>");
  app.set_about("convert evtx event log to txt log");
  app.add_opt("h:help", "Print help information");
  app.add_arg("i:input", "Path to the event log file to process", "PATH");

  if (!app.parse_cmdline(argc, argv)) {
    app.print_help();
    return -1;
  }

  if (app.get("help")) {
    app.print_help();
    return 0;
  }

  const auto evt_path = *app.get("input");
  run(evt_path);

  return 0;
}
