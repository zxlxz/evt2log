#include "app/app.h"
#include "app/html.inl"
#include "evtx/evtx_file.h"

#include <set>
#include <fstream>

using namespace cirs;

void dump_to_stdout(std::string_view input_path) {
  auto evt_file = evtx::EvtxFile{input_path};

  auto sbuf = std::string{};
  while (auto item = evt_file.next()) {
    item->format_plain(sbuf);
    ::printf("%s\n", sbuf.c_str());
  }
}

void dump_to_file(std::string_view input_path, std::string_view output_path) {
  auto evt_file = evtx::EvtxFile{input_path};

  auto output_file = std::ofstream{std::string(output_path)};
  auto sbuf = std::string{};
  while (auto item = evt_file.next()) {
    item->format_plain(sbuf);
    output_file << sbuf << "\n";
  }
}

void dump_to_html(std::string_view input_path, std::string_view output_path) {
  auto evt_file = evtx::EvtxFile{input_path};

  auto apps = std::set<std::string>{};
  auto logs = std::string{};
  auto sbuf = std::string{};
  while (auto item = evt_file.next()) {
    if (!apps.contains(item->app)) {
      apps.insert(item->app);
    }
    item->format_json(sbuf);
    logs.append(sbuf);
    logs.append(",\n");
  }

  auto output_file = std::ofstream{std::string(output_path)};
  output_file << "<!DOCTYPE html>\n"
              << "<html lang=\"en\">\n"
              << cirs::app::html_head << "\n"
              << "<body>\n"
              << cirs::app::html_body_div << "\n";

  output_file << "<script>\n";
  output_file << "  const levels = ['debug', 'info', 'warn', 'error', 'fatal'];\n";
  output_file << "  const apps = [";
  for (const auto& app : apps) {
    output_file << "'" << app << "', ";
  }
  output_file << "];\n";
  output_file << "  const logs = [\n" << logs << "];\n";
  output_file << cirs::app::html_body_script << "\n";
  output_file << "</script>\n";

  output_file << "</body>\n"
              << "</html>\n";
}

int main(int argc, const char* argv[]) {
  auto app = app::App{"evt2log"};
  app.set_about("convert evtx event log to txt log");
  app.set_author("Calvin,Zhu <xueling.zhu@philips.com>");

  app.add_flag('h', "help", "print this help message");
  app.add_arg('i', "input", "input evtx file path");
  app.add_arg('o', "output", "output log file path");

  app.parse_cmdline(argc, argv);
  if (app.has_set("help")) {
    app.print_help();
    return 0;
  }

  const auto input_path = app.get_val("input");
  if (input_path.empty()) {
    app.print_help();
    return -1;
  }

  const auto output_path = app.get_val("output");
  if (output_path.empty()) {
    dump_to_stdout(input_path);
    return 0;
  }

  if (output_path.ends_with(".html")) {
    dump_to_html(input_path, output_path);
  } else {
    dump_to_file(input_path, output_path);
  }

  return 0;
}
