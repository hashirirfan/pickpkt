#pragma once

#include "../network/peer.hpp"

#include <array>
#include <filesystem>
#include <raven.hpp>
#include <string>
#include <unordered_map>
#include <vector>

namespace fs = std::filesystem;

// Font data defined in fonts.cpp
extern unsigned char JetBrains[];
extern unsigned char JetBrains_Bold[];

extern unsigned long JetBrains_Size;
extern unsigned long JetBrains_Bold_Size;

// Defined in xml.cpp
extern std::string ui_xml;
extern std::string theme_xml;
extern std::string theme_light_xml;
extern std::string theme_graphite_xml;

// Prefixes a file name with a Nerd Font glyph
std::string withFileIcon(const std::string &filename);

class chunk_info {
  std::string selected_chunk;

public:
  std::string get_selected_chunk() const { return selected_chunk; }
  void        set_selected_chunk(std::string selected_chunk) {
    this->selected_chunk = selected_chunk;
  }
};

class cursor_info {
  int  saved_line   = 0;
  int  saved_column = 0;
  bool cursor_saved = false;

public:
  int  get_saved_line() const { return saved_line; }
  int  get_saved_column() const { return saved_column; }
  bool is_cursor_saved() const { return cursor_saved; }

  void set_saved_line(int saved_line) { this->saved_line = saved_line; }
  void set_saved_column(int saved_column) { this->saved_column = saved_column; }
  void set_is_cursor_saved(bool cursor_saved) {
    this->cursor_saved = cursor_saved;
  }
};

class FilePane {
  std::string folderPath = "";
  std::string folderName = "";

  Rid tree   = R_INVALID_ID;
  Rid editor = R_INVALID_ID;

  std::unordered_map<Rid, std::string> item_filenames;

  std::string current_file;
  std::string peer_name;

  bool peer_pane = false;

public:
  void refresh_root_files();
  void refresh_peer_files(const std::string &peer);

  void load_root_files();
  void load_peer_files(const std::string &peer);

  bool open_file(Rid item);
  void open_new_file(const std::string &name);
  void save_file();
  void clear();

  const std::string &get_folder_path() const { return folderPath; }
  const std::string &get_folder_name() const { return folderName; }
  const std::string &get_current_file() const { return current_file; }

  Rid get_tree() const { return tree; }
  Rid get_editor() const { return editor; }

  void set_tree(Rid tree) { this->tree = tree; }
  void set_editor(Rid editor) { this->editor = editor; }
  void set_folder_path(const std::string &path) { folderPath = path; }
  void set_folder_name(const std::string &name) { folderName = name; }
};

class UI {
  FilePane local;
  FilePane peer;

  Rid insert_button           = R_INVALID_ID;
  Rid last_active_peer_button = R_INVALID_ID;
  Rid peer_buttons            = R_INVALID_ID;

  bool insert_mode = true;
  bool new_file_input_visible = false;

  static constexpr int                 THEME_COUNT = 3;
  std::array<std::string, THEME_COUNT> theme_names;
  int                                  theme_index = 1; // starts on graphite
  Rid                                  ui_font     = R_INVALID_ID;

  raven::Window window;
  chunk_info    chunk;
  cursor_info   cursor;

  std::unordered_map<Rid, std::string> peer_button_names;
  std::string                          last_Peer;

public:
  void set_node_id(const std::string &id);
  void update_peers(const std::vector<PeerInfo> &peerinfo);
  void set_peer_count(size_t n);

  void refresh_local_files();
  void refresh_last_peer_files();

  bool initialize();
  bool run();
  void shutdown();

private:
  // Files
  void open_file(FilePane &pane, Rid item);
  void save_file(Rid sender, const char *action, void *user_data);

  // Peers
  void create_peer_button(const std::vector<PeerInfo> &peerinfo);
  void on_peer_button_clicked(Rid button, void *user_data);

  // Chunk / insert mode
  void toggle_insert_mode(Rid sender, const char *action, void *user_data);
  void insert_chunk(Rid sender, const char *action, void *user_data);
  int  peer_editor_event(Rid widget, const REvent *event, void *user_data);

  // New file
  void toggle_new_file_input(Rid sender, const char *action, void *user_data);
  void create_file(Rid sender, const char *action, void *user_data);

  // Theme switching
  void toggle_theme(Rid sender, const char *action, void *user_data);
  void apply_theme(int index);

  // Raven C callbacks forwarding to the members above
  static void trampoline_toggle_insert_mode(Rid sender, const char *action,
                                            void *user_data);
  static void trampoline_insert_chunk(Rid sender, const char *action,
                                      void *user_data);
  static void trampoline_toggle_theme(Rid sender, const char *action,
                                      void *user_data);
  static void trampoline_save_file(Rid sender, const char *action,
                                   void *user_data);
  static void trampoline_open_file(Rid tree, Rid item, void *user_data);
  static int  trampoline_peer_editor_event(Rid widget, const REvent *event,
                                           void *user_data);
  static void trampoline_peer_button_clicked(Rid button, void *user_data);
  static int  trampoline_window_event(Rid widget, const REvent *event,
                                      void *user_data);
  static void trampoline_toggle_new_file_input(Rid sender, const char *action,
                                               void *user_data);
  static void trampoline_create_file(Rid sender, const char *action,
                                     void *user_data);

  void bind_callbacks();
  void unbind_callbacks();

  // State
  void set_folder_paths(const fs::path &rootfolder, const fs::path &peerfolder);
  void update_path_labels();
  bool find_panes();
  void hide_insert_button();
  void update_state();

  // Chunk selection
  void set_local_cursor();
  bool find_nearest_block(int clicked_line, int clicked_column, int &start,
                          int &end);
  void select_chunk();

  // window event
  int Window_events(Rid widget, const REvent *event, void *user_data);
};

// The "Set up this device" window
class Dialog {
  Rid window        = R_INVALID_ID;
  Rid deviceName    = R_INVALID_ID;
  Rid panel         = R_INVALID_ID;
  Rid directoryPath = R_INVALID_ID;
  Rid submit_button = R_INVALID_ID;
  Rid browse_button = R_INVALID_ID;

  bool data_dialog_shown = false;

  std::string dp = "";
  std::string dn = "";

public:
  bool initialize();
  bool run();
  void shutdown();

  std::string getDeviceName() const { return dn; }
  std::string getDirectoryPath() const { return dp; }

private:
  static void trampoline_submit_callback(Rid sender, void *user_data);
  static void trampoline_browse_callback(Rid sender, void *user_data);

  void submit_callback(Rid sender, void *user_data);
  void browse_callback(Rid sender, void *user_data);

  void data_dialog();
};
