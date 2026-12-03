#pragma once

#include "../io/io.hpp"
#include "../network/peer.hpp"
#include "raven/raven_style.h"
#include <functional>
#include <iostream>
#include <raven.hpp>
#include <string>
#include <unordered_map>
#include <vector>

namespace fs = std::filesystem;
extern std::string ui_xml;
extern std::string theme_xml;

class chunk_info {
  std::string selected_chunk;

public:
  std::string get_selected_chunk() const { return selected_chunk; }
  void set_selected_chunk(std::string selected_chunk) {
    this->selected_chunk = selected_chunk;
  }
};

class cursor_info {
  int saved_line = 0;
  int saved_column = 0;
  bool cursor_saved = false;

public:
  int get_saved_line() const { return saved_line; }
  int get_saved_column() const { return saved_column; }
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

  Rid tree = R_INVALID_ID;
  Rid editor = R_INVALID_ID;

  std::unordered_map<Rid, std::string> item_filenames;

  std::string current_file;
  std::string peer_name;

  bool peer_pane = false;

public:
  void refresh_root_files() {
    if (tree == R_INVALID_ID)
      return;

    Rtree_view_clear_items(tree);
    item_filenames.clear();

    Rid root = Rtree_view_add_item(tree, R_INVALID_ID, "My Files");

    if (root == R_INVALID_ID)
      return;

    std::vector<std::string> files = IO::getRootFiles();

    for (const std::string &filename : files) {
      Rid item = Rtree_view_add_item(tree, root, filename.c_str());

      if (item != R_INVALID_ID)
        item_filenames[item] = filename;
    }

    Rtree_item_set_expanded(root, 1);
  }
  void refresh_peer_files(const std::string &peer) {
    if (peer.empty() || tree == R_INVALID_ID)
      return;

    peer_name = peer;
    peer_pane = true;

    Rtree_view_clear_items(tree);
    item_filenames.clear();

    Rid root = Rtree_view_add_item(tree, R_INVALID_ID, peer.c_str());

    if (root == R_INVALID_ID)
      return;

    std::vector<std::string> files = IO::getPeerFiles(peer);

    for (const std::string &filename : files) {
      Rid item = Rtree_view_add_item(tree, root, filename.c_str());

      if (item != R_INVALID_ID)
        item_filenames[item] = filename;
    }

    Rtree_item_set_expanded(root, 1);
  }

  const std::string &get_folder_path() const { return folderPath; }

  const std::string &get_folder_name() const { return folderName; }

  Rid get_tree() const { return tree; }

  Rid get_editor() const { return editor; }

  const std::string &get_current_file() const { return current_file; }

  void set_tree(Rid tree) { this->tree = tree; }

  void set_editor(Rid editor) { this->editor = editor; }

  void set_folder_path(const std::string &path) { folderPath = path; }

  void set_folder_name(const std::string &name) { folderName = name; }

  void load_root_files() {
    peer_pane = false;
    peer_name.clear();

    current_file.clear();
    item_filenames.clear();

    Rtext_editor_set_text(editor, "");
    Rtree_view_clear_items(tree);

    Rid root = Rtree_view_add_item(tree, R_INVALID_ID, "My Files");

    if (root == R_INVALID_ID)
      return;

    std::vector<std::string> files = IO::getRootFiles();

    for (const std::string &filename : files) {
      Rid item = Rtree_view_add_item(tree, root, filename.c_str());

      if (item != R_INVALID_ID)
        item_filenames[item] = filename;
    }

    Rtree_item_set_expanded(root, 1);
  }

  void load_peer_files(const std::string &peer) {
    peer_pane = true;
    peer_name = peer;

    current_file.clear();
    item_filenames.clear();

    Rtext_editor_set_text(editor, "");
    Rtree_view_clear_items(tree);

    Rid root = Rtree_view_add_item(tree, R_INVALID_ID, peer.c_str());

    if (root == R_INVALID_ID)
      return;

    std::vector<std::string> files = IO::getPeerFiles(peer);

    for (const std::string &filename : files) {
      Rid item = Rtree_view_add_item(tree, root, filename.c_str());

      if (item != R_INVALID_ID)
        item_filenames[item] = filename;
    }

    Rtree_item_set_expanded(root, 1);
  }

  bool open_file(Rid item) {
    auto found = item_filenames.find(item);

    if (found == item_filenames.end())
      return false;

    std::string filename = found->second;
    std::string contents;

    if (peer_pane) {
      contents = IO::getPeerFile(peer_name, filename);
    } else {
      contents = IO::getRootFile(filename);
    }

    Rtext_editor_set_text(editor, contents.c_str());

    current_file = filename;
    return true;
  }

  void save_file() {
    if (current_file.empty()) {
      std::cout << "No file is open!\n";
      return;
    }

    const char *contents = Rtext_editor_get_text(editor);

    if (contents == nullptr)
      return;

    if (!peer_pane) {
      IO::writeRootFile(current_file, contents);
    }
  }

  void clear() {
    current_file.clear();
    peer_name.clear();
    item_filenames.clear();

    Rtext_editor_set_text(editor, "");
    Rtree_view_clear_items(tree);
  }
};

// collapsible pane :
//
class collapsible_pane {
  Rid pane = R_INVALID_ID;
  Rid toggle_button = R_INVALID_ID;

  bool expanded = true;
  std::string expanded_label = "HIDE";
  std::string collapsed_label = "SHOW";

  std::function<void(bool)> on_visibility_changed;

public:
  bool is_expanded() const { return expanded; }
  bool is_valid() const { return pane != R_INVALID_ID; }

  Rid get_pane() const { return pane; }
  Rid get_toggle_button() const { return toggle_button; }

  void set_pane(Rid pane) { this->pane = pane; }
  void set_toggle_button(Rid button) { toggle_button = button; }

  void set_labels(const std::string &expanded_label,
                  const std::string &collapsed_label) {
    this->expanded_label = expanded_label;
    this->collapsed_label = collapsed_label;
  }

  void set_on_visibility_changed(std::function<void(bool)> fn) {
    on_visibility_changed = std::move(fn);
  }

  void set_expanded(bool value) {
    if (expanded == value)
      return;
    toggle();
  }

  void toggle() {
    if (pane == R_INVALID_ID)
      return;

    expanded = !expanded;

    // R_HIDDEN leaves the widget in the layout (invisible, still occupies its
    // slot) R_COLLAPSED removes it from layout            <-- what we want
    Rwidget_set_visibility(pane, expanded ? R_VISIBLE : R_COLLAPSED);

    if (toggle_button != R_INVALID_ID)
      Rbutton_set_text(toggle_button,
                       (expanded ? expanded_label : collapsed_label).c_str());

    if (on_visibility_changed)
      on_visibility_changed(expanded);
  }
};

class UI {
  FilePane local;
  FilePane peer;
  collapsible_pane peer_pane_view;

  Rid insert_button = R_INVALID_ID;
  Rid last_active_peer_button = R_INVALID_ID;
  Rid peer_buttons = R_INVALID_ID;

  bool insert_mode = true;

  raven::Window window;
  chunk_info chunk;
  cursor_info cursor;

  std::unordered_map<Rid, std::string> peer_button_names;
  std::string last_Peer;

public:
  void set_node_id(const std::string &id) {
    Rid widget = Rwidget_find(window, "Node-id");
    if (widget == R_INVALID_ID)
      return;
    Rlabel_set_text(widget, id.c_str());
  }
  void update_peers(const std::vector<PeerInfo> &peerinfo) {
    create_peer_button(peerinfo);
  }

  void refresh_local_files() { local.refresh_root_files(); }

  void refresh_last_peer_files() {
    if (last_Peer.empty()) {
      std::cout << "No peer has been selected yet!\n";
      return;
    }

    peer.refresh_peer_files(last_Peer);
  }

  bool initialize() {
    if (!raven::init(R_BACKEND_VULKAN)) {
      std::cout << "Failed to initialize Raven\n";
      return false;
    }

    auto created_window =
        raven::Window::create_from_xml(ui_xml.c_str(), ui_xml.size());

    const char *name =
        Rtheme_load_from_memory(theme_xml.c_str(), theme_xml.size());
    Rtheme_use(name);

    if (!created_window) {
      std::cout << "Failed to create window !!\n";
      raven::shutdown();
      return false;
    }

    window = created_window;

    update_state();

    bind_callbacks();

    return true;
  }

  bool run() { return raven::wait_frame(-1.0); }

  void shutdown() {
    unbind_callbacks();

    raven::shutdown();
  }

private:
  void open_file(FilePane &pane, Rid item) {
    if (!pane.open_file(item))
      return;

    Rid PeerCurrentFile = Rwidget_find(window, "PeerCurrentFile");
    Rid LocalCurrentFile = Rwidget_find(window, "LocalCurrentFile");

    if (LocalCurrentFile != R_INVALID_ID) {
      Rlabel_set_text(LocalCurrentFile, local.get_current_file().c_str());
    }

    if (PeerCurrentFile != R_INVALID_ID) {
      Rlabel_set_text(PeerCurrentFile, peer.get_current_file().c_str());
    }
  }

  void save_file(Rid sender, const char *action, void *user_data) {
    local.save_file();
  }

  void create_peer_button(const std::vector<PeerInfo> &peerinfo) {
    peer_buttons = Rwidget_find(window, "peer-buttons-container");

    if (peer_buttons == R_INVALID_ID) {
      std::cout << "ERROR: peer-buttons-container not found!\n";
      return;
    }
    last_active_peer_button = R_INVALID_ID;
    Rwidget_clear_children(peer_buttons);

    peer_button_names.clear();

    for (const auto &p : peerinfo) {
      Rid button = Rbutton_create(p.name.c_str());
      if (button == R_INVALID_ID)
        continue;

      button = Rwidget_add_child(peer_buttons, button);
      if (button == R_INVALID_ID)
        continue;

      Rwidget_add_class(button, "peer-button");

      peer_button_names[button] = p.name;

      Rbutton_set_clicked_callback(button, trampoline_peer_button_clicked,
                                   this);
    }
  }

  void on_peer_button_clicked(Rid button, void *user_data) {

    if (last_active_peer_button != R_INVALID_ID) {
      Rwidget_remove_class(last_active_peer_button, "mint-button");
      Rwidget_add_class(last_active_peer_button, "peer-button");
    }

    last_active_peer_button = button;

    auto found = peer_button_names.find(button);

    if (found == peer_button_names.end())
      return;

    std::string selected_peer = found->second;
    last_Peer = selected_peer;
    peer.load_peer_files(selected_peer);

    Rid label = Rwidget_find(window, "PeerPath");

    if (label != R_INVALID_ID)
      Rlabel_set_text(label, (selected_peer + "/").c_str());

    Rwidget_remove_class(button, "peer-button");
    Rwidget_add_class(button, "mint-button");
  }

  void toggle_insert_mode(Rid sender, const char *action, void *user_data) {
    if (insert_mode) {
      insert_mode = false;
      Rid insert_mode = Rwidget_find(window, "InsertModeButton");
      Rbutton_set_text(insert_mode, "CHUNK");
    } else {
      insert_mode = true;
      Rid insert_mode = Rwidget_find(window, "InsertModeButton");
      Rbutton_set_text(insert_mode, "RAW");
      Rwidget_set_visibility(insert_button, R_HIDDEN);
    }
  }

  void insert_chunk(Rid sender, const char *action, void *user_data) {
    if (!cursor.is_cursor_saved() || chunk.get_selected_chunk().empty())
      return;

    Rtext_editor_set_cursor(local.get_editor(), cursor.get_saved_line(),
                            cursor.get_saved_column());
    Rtext_editor_insert_text(local.get_editor(),
                             chunk.get_selected_chunk().c_str());
    Rwidget_set_visibility(insert_button, R_HIDDEN);

    chunk.set_selected_chunk("");
    cursor.set_is_cursor_saved(false);
  }

  void on_toggle_peer_pane(Rid sender, const char *action, void *user_data) {
    peer_pane_view.toggle();
  }

  int peer_editor_event(Rid widget, const REvent *event, void *user_data) {
    if (event == nullptr)
      return R_FALSE;

    if (event->type == R_EVENT_MOUSE_UP && event->button == R_MOUSE_LEFT &&
        !insert_mode) {

      select_chunk();
    }

    return R_FALSE;
  }

  static void trampoline_toggle_insert_mode(Rid sender, const char *action,
                                            void *user_data) {
    static_cast<UI *>(user_data)->toggle_insert_mode(sender, action, nullptr);
  }

  static void trampoline_insert_chunk(Rid sender, const char *action,
                                      void *user_data) {
    static_cast<UI *>(user_data)->insert_chunk(sender, action, nullptr);
  }

  static void trampoline_save_file(Rid sender, const char *action,
                                   void *user_data) {
    static_cast<UI *>(user_data)->save_file(sender, action, nullptr);
  }

  static void trampoline_open_file(Rid tree, Rid item, void *user_data) {
    UI *ui = static_cast<UI *>(user_data);

    if (tree == ui->local.get_tree())
      ui->open_file(ui->local, item);
    else if (tree == ui->peer.get_tree())
      ui->open_file(ui->peer, item);
  }

  static int trampoline_peer_editor_event(Rid widget, const REvent *event,
                                          void *user_data) {
    return static_cast<UI *>(user_data)->peer_editor_event(widget, event,
                                                           nullptr);
  }

  static void trampoline_peer_button_clicked(Rid button, void *user_data) {
    static_cast<UI *>(user_data)->on_peer_button_clicked(button, nullptr);
  }
  static void trampoline_toggle_peer_pane(Rid sender, const char *action,
                                          void *user_data) {
    static_cast<UI *>(user_data)->on_toggle_peer_pane(sender, action, nullptr);
  }

  void bind_callbacks() {
    Rtree_view_set_activated_callback(local.get_tree(), trampoline_open_file,
                                      this);
    Rtree_view_set_activated_callback(peer.get_tree(), trampoline_open_file,
                                      this);
    Rwidget_set_event_callback(peer.get_editor(), trampoline_peer_editor_event,
                               this);

    Raction_bind("editor.save", trampoline_save_file, this);
    Raction_bind("chunk.InsertButton", trampoline_insert_chunk, this);
    Raction_bind("chunk.InsertModeButton", trampoline_toggle_insert_mode, this);
    Raction_bind("peer.TogglePeer", trampoline_toggle_peer_pane, this);
  }

  void unbind_callbacks() {
    Raction_unbind("editor.save");
    Raction_unbind("chunk.InsertButton");
    Raction_unbind("chunk.InsertModeButton");
    Raction_unbind("peer.TogglePeer"); // collapsible_pane
  }

  void set_folder_paths(const fs::path &rootfolder,
                        const fs::path &peerfolder) {
    local.set_folder_path(rootfolder.string());
    local.set_folder_name(rootfolder.filename().string());

    peer.set_folder_path(peerfolder.string());
    peer.set_folder_name(peerfolder.filename().string());

    if (local.get_folder_name().empty())
      local.set_folder_name(rootfolder.string());
  }

  void update_path_labels() {
    Rid local_cwd = Rwidget_find(window, "LocalPath");
    Rid local_cwd_name = Rwidget_find(window, "Local_FolderName");
    Rid local_cwf = Rwidget_find(window, "LocalCurrentFile");

    Rid peer_cwd = Rwidget_find(window, "PeerPath");
    Rid peer_cwf = Rwidget_find(window, "PeerCurrentFile");

    if (local_cwd != R_INVALID_ID)
      Rlabel_set_text(local_cwd, local.get_folder_path().c_str());
    if (local_cwd_name != R_INVALID_ID)
      Rlabel_set_text(local_cwd_name, (local.get_folder_name() + "/").c_str());
    if (local_cwf != R_INVALID_ID)
      Rlabel_set_text(local_cwf, local.get_current_file().c_str());

    if (peer_cwd != R_INVALID_ID) {
      std::string p = peer.get_folder_name();
      if (!p.empty())
        p += "/";

      Rlabel_set_text(peer_cwd, (p).c_str());
    }
    if (peer_cwf != R_INVALID_ID)
      Rlabel_set_text(peer_cwf, peer.get_current_file().c_str());
  }

  bool find_panes() {
    local.set_tree(Rwidget_find(window, "local_file_explorer"));
    local.set_editor(Rwidget_find(window, "local_code"));

    peer.set_tree(Rwidget_find(window, "peer_file_explorer"));
    peer.set_editor(Rwidget_find(window, "peer_code"));

    if (local.get_tree() == R_INVALID_ID ||
        local.get_editor() == R_INVALID_ID || peer.get_tree() == R_INVALID_ID ||
        peer.get_editor() == R_INVALID_ID) {
      std::cout << "A TreeView or TextEditor was not found!\n";
      return false;
    }

    // ── collapsible peer pane wiring ──
    peer_pane_view.set_pane(Rwidget_find(window, "PeerPane"));
    peer_pane_view.set_toggle_button(Rwidget_find(window, "TogglePeerButton"));
    peer_pane_view.set_labels("HIDE PEER", "SHOW PEER");

    if (!peer_pane_view.is_valid())
      std::cout << "PeerPane or TogglePeerButton not found!\n";
    // ── end collapsible peer pane wiring ──

    return true;
  }

  void hide_insert_button() {
    insert_button = Rwidget_find(window, "InsertButton");

    if (insert_button != R_INVALID_ID) {
      Rwidget_set_visibility(insert_button, R_HIDDEN);
    }
  }

  void update_state() {
    if (!find_panes())
      return;

    local.set_folder_name("My Files");
    local.set_folder_path("Root");

    peer.set_folder_name("");
    peer.set_folder_path("Peers");

    local.load_root_files();

    peer.clear();

    update_path_labels();

    hide_insert_button();
  }

  void set_local_cursor() {
    int line;
    int column;

    Rtext_editor_get_cursor(local.get_editor(), &line, &column);

    cursor.set_saved_line(line);
    cursor.set_saved_column(column);

    cursor.set_is_cursor_saved(true);
  }

  bool find_nearest_block(int clicked_line, int clicked_column, int &start,
                          int &end) {
    const char *text = Rtext_editor_get_text(peer.get_editor());

    if (text == nullptr)
      return false;

    std::vector<std::string> lines;
    std::stringstream input(text);
    std::string line;

    while (std::getline(input, line))
      lines.push_back(line);

    if (lines.empty() || clicked_line < 0 ||
        clicked_line >= static_cast<int>(lines.size())) {
      return false;
    }

    int depth = 0;
    int opening_line = -1;
    int opening_column = -1;

    for (int i = clicked_line; i >= 0; i--) {
      int j_start;

      if (i == clicked_line) {
        j_start = clicked_column;

        if (j_start < 0 || j_start >= static_cast<int>(lines[i].size())) {
          j_start = static_cast<int>(lines[i].size()) - 1;
        }
      } else {
        j_start = static_cast<int>(lines[i].size()) - 1;
      }

      for (int j = j_start; j >= 0; j--) {
        if (lines[i][j] == '}') {
          depth++;
        } else if (lines[i][j] == '{') {
          if (depth == 0) {
            opening_line = i;
            opening_column = j;
            break;
          }

          depth--;
        }
      }

      if (opening_line != -1)
        break;
    }

    if (opening_line == -1)
      return false;

    int first_line = opening_line;

    bool only_spaces_before_brace = true;

    for (int j = 0; j < opening_column; j++) {
      char c = lines[opening_line][j];

      if (c != ' ' && c != '\t' && c != '\r') {
        only_spaces_before_brace = false;
        break;
      }
    }

    if (only_spaces_before_brace) {
      int previous_line = -1;

      for (int i = opening_line - 1; i >= 0; i--) {
        if (lines[i].find_first_not_of(" \t\r") != std::string::npos) {
          previous_line = i;
          break;
        }
      }

      if (previous_line != -1) {
        bool brace_only = true;

        for (char c : lines[previous_line]) {
          if (c != '{' && c != '}' && c != ' ' && c != '\t' && c != '\r') {
            brace_only = false;
            break;
          }
        }

        if (!brace_only)
          first_line = previous_line;
      }
    }

    depth = 0;

    for (int i = opening_line; i < static_cast<int>(lines.size()); i++) {
      int j_start = (i == opening_line) ? opening_column : 0;

      for (int j = j_start; j < static_cast<int>(lines[i].size()); j++) {
        if (lines[i][j] == '{') {
          depth++;
        } else if (lines[i][j] == '}') {
          depth--;

          if (depth == 0) {
            start = first_line;
            end = i;
            return true;
          }
        }
      }
    }

    return false;
  }

  void select_chunk() {
    set_local_cursor();
    int clicked_line;
    int clicked_column;

    Rtext_editor_get_cursor(peer.get_editor(), &clicked_line, &clicked_column);

    int start, end;

    if (!find_nearest_block(clicked_line, clicked_column, start, end)) {
      return;
    }

    const char *text = Rtext_editor_get_text(peer.get_editor());

    std::stringstream input(text);
    std::string line;

    std::string selected_chunk;

    for (int i = 0; i <= end; i++) {
      std::getline(input, line);

      if (i >= start)
        selected_chunk += line + "\n";
    }

    chunk.set_selected_chunk(selected_chunk);

    const char *ending_line = Rtext_editor_get_line(peer.get_editor(), end);

    int end_column = ending_line ? (int)std::string(ending_line).size() : 0;

    Rtext_editor_select(peer.get_editor(), start, 0, end, end_column);

    Rwidget_set_visibility(insert_button, R_VISIBLE);
  }
};
