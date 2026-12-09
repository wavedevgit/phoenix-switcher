#include <FL/Fl.H>

#include <FL/Fl_Window.H>

#include <FL/Fl_Button.H>

#include <FL/Fl_Input.H>

#include <FL/Fl_Box.H>

#include <FL/Fl_Native_File_Chooser.H>

#include <FL/fl_ask.H>

#include <filesystem>

#include <fstream>

#include <cstdlib>

#include <vector>

#include <sstream>

namespace fs = std::filesystem;
Fl_Input * path;
Fl_Box * status;
const std::string payload = "distribution = \"phoenix\"\n";
fs::path env(const char * key) {
  auto p = std::getenv(key);
  return p ? fs::u8path(p) : fs::path();
}
fs::path target() {
  if (! * path -> value()) throw std::runtime_error("Select a directory first.");
  auto p = fs::u8path(path -> value());
  if (!fs::is_directory(p)) throw std::runtime_error("Directory does not exist.");
  return p / "launcher_settings.toml";
}
std::string read(fs::path p) {
  std::ifstream f(p, std::ios::binary);
  if (!f) throw std::runtime_error("Cannot read configuration.");
  return {
    std::istreambuf_iterator < char > (f),
    {}
  };
}
void refresh() {
  try {
    auto p = target();
    status -> copy_label(!fs::exists(p) ? "Status: no configuration file" : read(p) == payload ? "Status: Phoenix configured" : "Status: existing custom configuration");
  } catch (...) {
    status -> copy_label("Status: select installation directory");
  }
  status -> redraw();
}
void detect(Fl_Widget * , void * ) {
  std::vector < fs::path > candidates;
  #ifdef _WIN32
  auto root = env("LOCALAPPDATA") / "Discord";
  std::error_code ec;
  std::vector < fs::path > versions;
  for (auto & e: fs::directory_iterator(root, ec))
    if (e.is_directory() && e.path().filename().string().rfind("app-", 0) == 0) versions.push_back(e.path());
  if (versions.size() == 1) candidates.push_back(versions[0]);
  else if (versions.size() > 1) {
    fl_message("Multiple Discord versions found. Select the active app directory manually.");
    return;
  }
  #elif __APPLE__
  candidates = {
    "/Applications/Discord.app/Contents/MacOS",
    env("HOME") / "Applications/Discord.app/Contents/MacOS"
  };
  #else
  candidates = {
    "/usr/share/discord",
    "/opt/discord",
    "/opt/Discord",
    env("HOME") / ".local/share/discord"
  };
  #endif
  for (auto & p: candidates)
    if (fs::is_directory(p)) {
      path -> value(p.u8string().c_str());
      refresh();
      return;
    } fl_message("No standard installation found. Browse to the launcher directory.");
}
void browse(Fl_Widget * , void * ) {
  Fl_Native_File_Chooser c;
  c.type(Fl_Native_File_Chooser::BROWSE_DIRECTORY);
  c.title("Select Discord launcher directory");
  if (c.show() == 0) {
    path -> value(c.filename());
    refresh();
  }
}
void change(Fl_Widget * , void * data) {
  try {
    auto p = target();
    auto b = p;
    b += ".phoenix-switcher.bak";
    auto m = p;
    m += ".phoenix-switcher-owned";
    bool enable = data != nullptr;
    if (fs::is_symlink(p) || fs::is_symlink(b) || fs::is_symlink(m)) throw std::runtime_error("Symbolic links are not supported.");
    if (enable) {
      if (fs::exists(m)) throw std::runtime_error("Already managed by switcher; switch back first.");
      if (fs::exists(b)) throw std::runtime_error("Backup already exists; inspect it manually.");
      if (fl_choice("Write Phoenix configuration here?\n%s", "Cancel", "Enable", nullptr, p.u8string().c_str()) != 1) return;
      bool had = fs::exists(p);
      if (had) fs::copy_file(p, b);
      {
        std::ofstream f(m);
        f << "owned\n";
        f.close();
        if (!f) throw std::runtime_error("Cannot create ownership marker.");
      } {
        std::ofstream f(p, std::ios::binary | std::ios::trunc);
        f << payload;
        f.close();
        if (!f) throw std::runtime_error("Write failed; backup retained if present.");
      }
    } else {
      if (!fs::exists(m)) throw std::runtime_error("No switcher-owned configuration found; nothing removed.");
      if (fs::exists(p) && read(p) != payload) throw std::runtime_error("Configuration changed externally; refusing to remove it.");
      if (fs::exists(b)) {
        fs::copy_file(b, p, fs::copy_options::overwrite_existing);
        fs::remove(b);
      } else fs::remove(p);
      fs::remove(m);
    }
    refresh();
    fl_message("Done. Fully quit and restart Discord.");
  } catch (const std::exception & e) {
    fl_alert("%s", e.what());
    refresh();
  }
}
int main() {
  Fl::scheme("gtk+");
  Fl_Window w(540, 300, "Discord Phoenix Switcher");
  Fl_Box title(20, 15, 500, 35, "Discord Phoenix Switcher");
  title.labelsize(23);
  title.labelfont(FL_BOLD);
  path = new Fl_Input(20, 80, 400, 32, "Discord launcher directory");
  path -> align(FL_ALIGN_TOP_LEFT);
  path -> when(FL_WHEN_CHANGED);
  path -> callback([](Fl_Widget * , void * ) {
    refresh();
  });
  Fl_Button browseBtn(430, 80, 90, 32, "Browse");
  browseBtn.callback(browse);
  Fl_Button detectBtn(20, 120, 500, 28, "Detect Discord");
  detectBtn.callback(detect);
  status = new Fl_Box(20, 153, 500, 25, "Status: select installation directory");
  Fl_Button enable(20, 185, 245, 40, "Enable Phoenix");
  enable.color(fl_rgb_color(88, 101, 242));
  enable.labelcolor(FL_WHITE);
  enable.callback(change, reinterpret_cast < void * > (1));
  Fl_Button reset(275, 185, 245, 40, "Switch back");
  reset.callback(change);
  Fl_Box note(20, 235, 500, 50, "Phoenix is alpha-gated. Account access is not granted.\nRestart Discord after switching.");
  note.labelsize(13);
  w.end();
  w.show();
  return Fl::run();
}

make source code readable
