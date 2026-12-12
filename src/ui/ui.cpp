#include "ui.hpp"
#include "../io/io.hpp"

#include <algorithm>
#include <iostream>
#include <sstream>

// File Icon Glyphs
std::string withFileIcon(const std::string &filename) {
  // Nerd Font glyphs as UTF-8
  static const std::string kDefault = "";
  static const std::string kShell   = ""; // terminal
  static const std::string kGit     = "";
  static const std::string kPython  = "";
  static const std::string kNpm     = "";
  static const std::string kVim     = "";
  static const std::string kConfig  = ""; // gear
  static const std::string kText    = "";
  static const std::string kImage   = "";

  // 1) Exact filenames
  static const std::unordered_map<std::string, std::string> byName = {
  {"makefile", ""},  {".clang-format", kConfig}, {".clangd", kConfig},
  {".gitignore", kGit}, {".gitconfig", kGit},       {".gitmux.conf", kGit},
  {"readme.md", ""},
  };

  // 2) Extensions
  static const std::unordered_map<std::string, std::string> byExt = {
  {"c", ""},      {"cpp", ""},    {"cc", ""},    {"cxx", ""},
  {"h", ""},      {"hpp", ""},    {"py", kPython},  {"js", ""},
  {"ts", ""},     {"json", ""},   {"md", ""},    {"html", ""},
  {"css", ""},    {"xml", ""},    {"sh", kShell},   {"rs", ""},
  {"go", ""},     {"java", ""},   {"lua", ""},   {"txt", kText},
  {"conf", kConfig}, {"toml", kConfig}, {"yml", kConfig}, {"yaml", kConfig},
  {"png", kImage},   {"jpg", kImage},   {"jpeg", kImage}, {"gif", kImage},
  {"svg", kImage},   {"icon", kImage},  {"pdf", ""},   {"zip", ""},
  {"tar", ""},    {"gz", ""},
  };

  // 3) Prefixes for dotfiles like .bash_history, .zcompdump, .python_history
  static const std::pair<std::string_view, const std::string *> byPrefix[] = {
  {".bash", &kShell},    {".zsh", &kShell}, {".zcomp", &kShell},
  {".profile", &kShell}, {".git", &kGit},   {".python", &kPython},
  {".npm", &kNpm},       {".vim", &kVim},
  };

  auto lower = [](std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
      return static_cast<char>(std::tolower(c));
    });
    return s;
  };

  const std::string  name = lower(filename);
  const std::string *icon = &kDefault;

  if (auto it = byName.find(name); it != byName.end()) {
    icon = &it->second;
  } else {
    bool matched = false;
    for (const auto &[prefix, glyph] : byPrefix) {
      if (name.rfind(prefix, 0) == 0) { // starts with
        icon    = glyph;
        matched = true;
        break;
      }
    }
    if (!matched) {
      // Ignore a leading dot so ".bashrc" has no extension but "a.png" does.
      auto dot = name.find_last_of('.');
      if (dot != std::string::npos && dot > 0) {
        if (auto it = byExt.find(name.substr(dot + 1)); it != byExt.end())
          icon = &it->second;
      }
    }
  }

  return *icon + "  " + filename;
}

// FilePane
void FilePane::refresh_root_files() {
  if (tree == R_INVALID_ID)
    return;

  Rtree_view_clear_items(tree);
  item_filenames.clear();

  Rid root =
  Rtree_view_add_item(tree, R_INVALID_ID, "\xef\x81\xbc  Local Files");

  if (root == R_INVALID_ID)
    return;

  std::vector<std::string> files = IO::getRootFiles();

  for (const std::string &filename : files) {
    Rid item = Rtree_view_add_item(tree, root, withFileIcon(filename).c_str());

    if (item != R_INVALID_ID)
      item_filenames[item] = filename;
  }

  Rtree_item_set_expanded(root, 1);
}

void FilePane::refresh_peer_files(const std::string &peer) {
  if (peer.empty() || tree == R_INVALID_ID)
    return;

  peer_name = peer;
  peer_pane = true;

  Rtree_view_clear_items(tree);
  item_filenames.clear();

  Rid root =
  Rtree_view_add_item(tree, R_INVALID_ID, ("\xef\x81\xbc  " + peer).c_str());

  if (root == R_INVALID_ID)
    return;

  std::vector<std::string> files = IO::getPeerFiles(peer);

  for (const std::string &filename : files) {
    Rid item = Rtree_view_add_item(tree, root, withFileIcon(filename).c_str());

    if (item != R_INVALID_ID)
      item_filenames[item] = filename;
  }

  Rtree_item_set_expanded(root, 1);
}

void FilePane::load_root_files() {
  peer_pane = false;
  peer_name.clear();

  current_file.clear();
  item_filenames.clear();

  Rtext_editor_set_text(editor, "");
  Rtree_view_clear_items(tree);

  Rid root =
  Rtree_view_add_item(tree, R_INVALID_ID, "\xef\x81\xbc  Local Files");

  if (root == R_INVALID_ID)
    return;

  std::vector<std::string> files = IO::getRootFiles();

  for (const std::string &filename : files) {
    Rid item = Rtree_view_add_item(tree, root, withFileIcon(filename).c_str());

    if (item != R_INVALID_ID)
      item_filenames[item] = filename;
  }

  Rtree_item_set_expanded(root, 1);
}

void FilePane::load_peer_files(const std::string &peer) {
  peer_pane = true;
  peer_name = peer;

  current_file.clear();
  item_filenames.clear();

  Rtext_editor_set_text(editor, "");
  Rtree_view_clear_items(tree);

  Rid root =
  Rtree_view_add_item(tree, R_INVALID_ID, ("\xef\x81\xbc  " + peer).c_str());

  if (root == R_INVALID_ID)
    return;

  std::vector<std::string> files = IO::getPeerFiles(peer);

  for (const std::string &filename : files) {
    Rid item = Rtree_view_add_item(tree, root, withFileIcon(filename).c_str());

    if (item != R_INVALID_ID)
      item_filenames[item] = filename;
  }

  Rtree_item_set_expanded(root, 1);
}

bool FilePane::open_file(Rid item) {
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

// Called for a file that was just created: it is empty on disk already, so the
// editor starts blank and Ctrl+S / Save writes into it.
void FilePane::open_new_file(const std::string &name) {
  current_file = name;
  Rtext_editor_set_text(editor, "");
}

void FilePane::save_file() {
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

void FilePane::clear() {
  current_file.clear();
  peer_name.clear();
  item_filenames.clear();

  Rtext_editor_set_text(editor, "");
  Rtree_view_clear_items(tree);
}

// UI
void UI::set_node_id(const std::string &id) {
  Rid widget = Rwidget_find(window, "Node-id");
  if (widget == R_INVALID_ID)
    return;
  Rlabel_set_text(widget, id.c_str());
}

void UI::update_peers(const std::vector<PeerInfo> &peerinfo) {
  set_peer_count(peerinfo.size());
  create_peer_button(peerinfo);
}

void UI::set_peer_count(size_t n) {
  Rid widget = Rwidget_find(window, "PeerCount");
  if (widget == R_INVALID_ID)
    return;
  Rlabel_set_text(widget, std::to_string(n).c_str());
}

void UI::refresh_local_files() { local.refresh_root_files(); }

void UI::refresh_last_peer_files() {
  if (last_Peer.empty()) {
    return;
  }

  peer.refresh_peer_files(last_Peer);
}

bool UI::initialize() {
  if (!raven::init(R_BACKEND_VULKAN)) {
    std::cout << "Failed to initialize Raven\n";
    raven::shutdown();

    return false;
  }

  auto created_window =
  raven::Window::create_from_xml(ui_xml.c_str(), ui_xml.size());

  Rid font = Rfont_create((const char *)JetBrains, JetBrains_Size);
  Rid boldFont =
  Rfont_create((const char *)JetBrains_Bold, JetBrains_Bold_Size);

  Rfont_set_variant(font, R_FONT_BOLD, boldFont);
  ui_font = font;

  // Load all themes once, the toggle button cycles through them
  const std::string *theme_sources[THEME_COUNT] = {
  &theme_light_xml, &theme_graphite_xml, &theme_xml};
  for (int i = 0; i < THEME_COUNT; ++i) {
    const char *loaded = Rtheme_load_from_memory(theme_sources[i]->c_str(),
                                                 theme_sources[i]->size());
    theme_names[i]     = loaded ? loaded : "";
  }

  Rtheme_set_font(font);
  if (!theme_names[theme_index].empty())
    Rtheme_use(theme_names[theme_index].c_str());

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

bool UI::run() { return raven::wait_frame(-1.0); }

void UI::shutdown() {
  unbind_callbacks();

  raven::shutdown();
}

void UI::open_file(FilePane &pane, Rid item) {
  if (!pane.open_file(item))
    return;

  Rid PeerCurrentFile  = Rwidget_find(window, "PeerCurrentFile");
  Rid LocalCurrentFile = Rwidget_find(window, "LocalCurrentFile");

  if (LocalCurrentFile != R_INVALID_ID) {
    Rlabel_set_text(LocalCurrentFile, local.get_current_file().c_str());
  }

  if (PeerCurrentFile != R_INVALID_ID) {
    Rlabel_set_text(PeerCurrentFile, peer.get_current_file().c_str());
  }
}

void UI::save_file([[maybe_unused]] Rid         sender,
                   [[maybe_unused]] const char *action,
                   [[maybe_unused]] void       *user_data) {
  local.save_file();
}

void UI::create_peer_button(const std::vector<PeerInfo> &peerinfo) {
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

    Rbutton_set_clicked_callback(button, trampoline_peer_button_clicked, this);
  }
}

int UI::trampoline_window_event(Rid widget, const REvent *event,
                                [[maybe_unused]] void *user_data) {
  return static_cast<UI *>(user_data)->Window_events(widget, event, nullptr);
}

int UI::Window_events([[maybe_unused]] Rid widget, const REvent *event,
                      [[maybe_unused]] void *user_data) {
  if (event->type != R_EVENT_KEY_DOWN)
    return R_FALSE;

  if (event->repeat)
    return R_FALSE;

  if ((Rwindow_is_key_down(window, R_KEY_RIGHT_CTRL) ||
       Rwindow_is_key_down(window, R_KEY_LEFT_CTRL)) &&
      event->key == R_KEY_S) {
    local.save_file();
  }

  else if ((Rwindow_is_key_down(window, R_KEY_RIGHT_CTRL) ||
            Rwindow_is_key_down(window, R_KEY_LEFT_CTRL)) &&
           event->key == R_KEY_T) {
    if (insert_mode) {
      insert_mode     = false;
      Rid insert_mode = Rwidget_find(window, "InsertModeButton");
      Rbutton_set_text(insert_mode, "\xEF\x86\xB2  Chunk");
    } else {
      insert_mode     = true;
      Rid insert_mode = Rwidget_find(window, "InsertModeButton");
      Rbutton_set_text(insert_mode, "\xEF\x84\xA1  Raw");
      Rwidget_set_visibility(insert_button, R_HIDDEN);
    }

  }

  else if ((Rwindow_is_key_down(window, R_KEY_RIGHT_CTRL) ||
            Rwindow_is_key_down(window, R_KEY_LEFT_CTRL)) &&
           event->key == R_KEY_ENTER) {

    insert_mode     = true;
    Rid insert_mode = Rwidget_find(window, "InsertModeButton");
    Rbutton_set_text(insert_mode, "\xEF\x84\xA1  Raw");
    Rwidget_set_visibility(insert_button, R_HIDDEN);
  }

  return R_FALSE;
}

void UI::on_peer_button_clicked(Rid button, [[maybe_unused]] void *user_data) {

  if (last_active_peer_button != R_INVALID_ID) {
    Rwidget_remove_class(last_active_peer_button, "mint-button");
    Rwidget_add_class(last_active_peer_button, "peer-button");
  }

  last_active_peer_button = button;

  auto found = peer_button_names.find(button);

  if (found == peer_button_names.end())
    return;

  std::string selected_peer = found->second;
  last_Peer                 = selected_peer;
  peer.load_peer_files(selected_peer);

  Rid label = Rwidget_find(window, "PeerPath");

  if (label != R_INVALID_ID)
    Rlabel_set_text(label, (selected_peer + "/").c_str());

  Rwidget_remove_class(button, "peer-button");
  Rwidget_add_class(button, "mint-button");
}

void UI::toggle_insert_mode([[maybe_unused]] Rid         sender,
                            [[maybe_unused]] const char *action,
                            [[maybe_unused]] void       *user_data) {
  if (insert_mode) {
    insert_mode     = false;
    Rid insert_mode = Rwidget_find(window, "InsertModeButton");
    Rbutton_set_text(insert_mode, "\xEF\x86\xB2  Chunk");
  } else {
    insert_mode     = true;
    Rid insert_mode = Rwidget_find(window, "InsertModeButton");
    Rbutton_set_text(insert_mode, "\xEF\x84\xA1  Raw");
    Rwidget_set_visibility(insert_button, R_HIDDEN);
  }
}

void UI::insert_chunk([[maybe_unused]] Rid         sender,
                      [[maybe_unused]] const char *action,
                      [[maybe_unused]] void       *user_data) {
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

void UI::apply_theme(int index) {
  if (index < 0 || index >= THEME_COUNT || theme_names[index].empty())
    return;

  theme_index = index;

  Rtheme_set_font(ui_font);
  Rtheme_use(theme_names[theme_index].c_str());

  // The button icon shows the active theme: moon, adjust, sun (U+E30D
  // weather-day-sunny)
  static const char *icons[THEME_COUNT] = {"\xEF\x86\x86", "\xEF\x81\x82",
                                           "\xEE\x8C\x8D"};
  Rid                theme_button       = Rwidget_find(window, "ThemeButton");
  if (theme_button != R_INVALID_ID)
    Rbutton_set_text(theme_button, icons[theme_index]);
}

// Cycles dark -> graphite -> light -> dark
void UI::toggle_theme([[maybe_unused]] Rid         sender,
                      [[maybe_unused]] const char *action,
                      [[maybe_unused]] void       *user_data) {
  apply_theme((theme_index + 1) % THEME_COUNT);
}

// Shows or hides the file name box next to the New button
void UI::toggle_new_file_input([[maybe_unused]] Rid         sender,
                               [[maybe_unused]] const char *action,
                               [[maybe_unused]] void       *user_data) {
  Rid input = Rwidget_find(window, "NewFileInput");
  if (input == R_INVALID_ID)
    return;

  new_file_input_visible = !new_file_input_visible;
  Rwidget_set_attribute(input, "Visibility",
                        new_file_input_visible ? "Visible" : "Collapsed");

  if (!new_file_input_visible)
    Rtext_input_set_text(input, "");
}

// Runs when Enter is pressed in the file name box
void UI::create_file([[maybe_unused]] Rid         sender,
                     [[maybe_unused]] const char *action,
                     [[maybe_unused]] void       *user_data) {
  Rid input = Rwidget_find(window, "NewFileInput");
  if (input == R_INVALID_ID)
    return;

  const char *raw  = Rtext_input_get_text(input);
  std::string name = raw ? raw : "";

  // Trim surrounding whitespace
  const size_t first = name.find_first_not_of(" \t\r\n");
  if (first == std::string::npos)
    return;
  const size_t last = name.find_last_not_of(" \t\r\n");
  name              = name.substr(first, last - first + 1);

  // Files are created in the root folder only
  if (name == "." || name == ".." ||
      name.find_first_of("/\\") != std::string::npos) {
    std::cout << "Invalid file name: " << name << "\n";
    return;
  }

  // writeRootFile overwrites, so never create over an existing file
  for (const std::string &existing : IO::getRootFiles()) {
    if (existing == name) {
      std::cout << "File already exists: " << name << "\n";
      return;
    }
  }

  IO::writeRootFile(name, "");

  local.refresh_root_files();
  local.open_new_file(name);

  Rid current_label = Rwidget_find(window, "LocalCurrentFile");
  if (current_label != R_INVALID_ID)
    Rlabel_set_text(current_label, name.c_str());

  // Close the box again
  new_file_input_visible = false;
  Rtext_input_set_text(input, "");
  Rwidget_set_attribute(input, "Visibility", "Collapsed");
}

int UI::peer_editor_event([[maybe_unused]] Rid widget, const REvent *event,
                          [[maybe_unused]] void *user_data) {
  if (event == nullptr)
    return R_FALSE;

  if (event->type == R_EVENT_MOUSE_UP && event->button == R_MOUSE_LEFT &&
      !insert_mode) {

    select_chunk();
  }

  return R_FALSE;
}

void UI::trampoline_toggle_insert_mode(Rid sender, const char *action,
                                       void *user_data) {
  static_cast<UI *>(user_data)->toggle_insert_mode(sender, action, nullptr);
}

void UI::trampoline_toggle_theme(Rid sender, const char *action,
                                 void *user_data) {
  static_cast<UI *>(user_data)->toggle_theme(sender, action, nullptr);
}

void UI::trampoline_toggle_new_file_input(Rid sender, const char *action,
                                          void *user_data) {
  static_cast<UI *>(user_data)->toggle_new_file_input(sender, action, nullptr);
}

void UI::trampoline_create_file(Rid sender, const char *action,
                                void *user_data) {
  static_cast<UI *>(user_data)->create_file(sender, action, nullptr);
}

void UI::trampoline_insert_chunk(Rid sender, const char *action,
                                 void *user_data) {
  static_cast<UI *>(user_data)->insert_chunk(sender, action, nullptr);
}

void UI::trampoline_save_file(Rid sender, const char *action, void *user_data) {
  static_cast<UI *>(user_data)->save_file(sender, action, nullptr);
}

void UI::trampoline_open_file(Rid tree, Rid item, void *user_data) {
  UI *ui = static_cast<UI *>(user_data);
  if (tree == ui->local.get_tree())
    ui->open_file(ui->local, item);
  else if (tree == ui->peer.get_tree())
    ui->open_file(ui->peer, item);
}

int UI::trampoline_peer_editor_event(Rid widget, const REvent *event,
                                     void *user_data) {
  return static_cast<UI *>(user_data)->peer_editor_event(widget, event,
                                                         nullptr);
}

void UI::trampoline_peer_button_clicked(Rid button, void *user_data) {
  static_cast<UI *>(user_data)->on_peer_button_clicked(button, nullptr);
}

void UI::bind_callbacks() {
  Rtree_view_set_activated_callback(local.get_tree(), trampoline_open_file,
                                    this);
  Rtree_view_set_activated_callback(peer.get_tree(), trampoline_open_file,
                                    this);
  Rwidget_set_event_callback(peer.get_editor(), trampoline_peer_editor_event,
                             this);
  Rwindow_set_event_hook(window, trampoline_window_event, this);

  Raction_bind("editor.save", trampoline_save_file, this);
  Raction_bind("chunk.InsertButton", trampoline_insert_chunk, this);
  Raction_bind("chunk.InsertModeButton", trampoline_toggle_insert_mode, this);
  Raction_bind("chunk.ThemeButton", trampoline_toggle_theme, this);
  Raction_bind("file.new", trampoline_toggle_new_file_input, this);
  Raction_bind("file.create", trampoline_create_file, this);
}

void UI::unbind_callbacks() {
  Raction_unbind("editor.save");
  Raction_unbind("chunk.InsertButton");
  Raction_unbind("chunk.InsertModeButton");
  Raction_unbind("chunk.ThemeButton");
  Raction_unbind("file.new");
  Raction_unbind("file.create");
}

void UI::set_folder_paths(const fs::path &rootfolder,
                          const fs::path &peerfolder) {
  local.set_folder_path(rootfolder.string());
  local.set_folder_name(rootfolder.filename().string());

  peer.set_folder_path(peerfolder.string());
  peer.set_folder_name(peerfolder.filename().string());

  if (local.get_folder_name().empty())
    local.set_folder_name(rootfolder.string());
}

void UI::update_path_labels() {
  Rid local_cwd      = Rwidget_find(window, "LocalPath");
  Rid local_cwd_name = Rwidget_find(window, "Local_FolderName");
  Rid local_cwf      = Rwidget_find(window, "LocalCurrentFile");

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

bool UI::find_panes() {
  local.set_tree(Rwidget_find(window, "local_file_explorer"));
  local.set_editor(Rwidget_find(window, "local_code"));

  peer.set_tree(Rwidget_find(window, "peer_file_explorer"));
  peer.set_editor(Rwidget_find(window, "peer_code"));

  if (local.get_tree() == R_INVALID_ID || local.get_editor() == R_INVALID_ID ||
      peer.get_tree() == R_INVALID_ID || peer.get_editor() == R_INVALID_ID) {
    std::cout << "A TreeView or TextEditor was not found!\n";
    return false;
  }

  return true;
}

void UI::hide_insert_button() {
  insert_button = Rwidget_find(window, "InsertButton");

  if (insert_button != R_INVALID_ID) {
    Rwidget_set_visibility(insert_button, R_HIDDEN);
  }
}

void UI::update_state() {

  if (!find_panes())
    return;

  local.set_folder_name("Root");
  local.set_folder_path("Root");

  peer.set_folder_name("");
  peer.set_folder_path("Peers");

  local.load_root_files();

  peer.clear();

  update_path_labels();

  hide_insert_button();
}

void UI::set_local_cursor() {
  int line;
  int column;

  Rtext_editor_get_cursor(local.get_editor(), &line, &column);

  cursor.set_saved_line(line);
  cursor.set_saved_column(column);

  cursor.set_is_cursor_saved(true);
}

bool UI::find_nearest_block(int clicked_line, int clicked_column, int &start,
                            int &end) {
  const char *text = Rtext_editor_get_text(peer.get_editor());

  if (text == nullptr)
    return false;

  std::vector<std::string> lines;
  std::stringstream        input(text);
  std::string              line;

  while (std::getline(input, line))
    lines.push_back(line);

  if (lines.empty() || clicked_line < 0 ||
      clicked_line >= static_cast<int>(lines.size())) {
    return false;
  }

  int depth          = 0;
  int opening_line   = -1;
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
          opening_line   = i;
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
          end   = i;
          return true;
        }
      }
    }
  }

  return false;
}

void UI::select_chunk() {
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
  std::string       line;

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

// Dialog
void Dialog::trampoline_submit_callback(Rid sender, void *user_data) {
  Dialog *ui = static_cast<Dialog *>(user_data);
  ui->submit_callback(sender, nullptr);
}

void Dialog::submit_callback([[maybe_unused]] Rid   sender,
                             [[maybe_unused]] void *user_data) {
  dn = Rtext_input_get_text(deviceName);
  dp = Rtext_input_get_text(directoryPath);

  Rwindow_close(window);
}

void Dialog::trampoline_browse_callback(Rid sender, void *user_data) {
  Dialog *ui = static_cast<Dialog *>(user_data);
  ui->browse_callback(sender, nullptr);
}

void Dialog::browse_callback([[maybe_unused]] Rid   sender,
                             [[maybe_unused]] void *user_data) {
  RFileDialogDesc desc = {};

  desc.parent = window;
  desc.title  = "Select a directory";

  const char *folder = Rfile_dialog_select_folder(&desc);

  if (folder != nullptr) {
    dp = folder;

    Rtext_input_set_text(directoryPath, dp.c_str());
  }
}

bool Dialog::initialize() {
  if (!raven::init(R_BACKEND_VULKAN)) {
    std::cout << "Failed to initialize Raven\n";
    raven::shutdown();
    return false;
  }

  window =
  Rwindow_create("PickPkt", 400, 320,
                 R_WINDOW_DEFAULT | R_WINDOW_NO_RESIZE | R_WINDOW_BORDERLESS);

  Rid font = Rfont_create((const char *)JetBrains, JetBrains_Size);
  Rid boldFont =
  Rfont_create((const char *)JetBrains_Bold, JetBrains_Bold_Size);

  const char *name = Rtheme_load_from_memory(theme_graphite_xml.c_str(),
                                             theme_graphite_xml.size());
  Rfont_set_variant(font, R_FONT_BOLD, boldFont);
  Rtheme_set_font(font);
  Rtheme_use(name);

  if (window == R_INVALID_ID)
    return false;

  data_dialog();
  return true;
}

bool Dialog::run() { return raven::wait_frame(-1.0); }

void Dialog::shutdown() { raven::shutdown(); }

void Dialog::data_dialog() {
  if (data_dialog_shown)
    return;

  data_dialog_shown = true;
  // Create
  panel         = Rwidget_create(R_WIDGET_VBOX);
  deviceName    = Rwidget_create(R_WIDGET_TEXT_INPUT);
  directoryPath = Rwidget_create(R_WIDGET_TEXT_INPUT);
  browse_button = Rwidget_create(R_WIDGET_BUTTON);
  submit_button = Rwidget_create(R_WIDGET_BUTTON);

  Rid title    = Rlabel_create("\xef\x80\x93 Set up this device");
  Rid subtitle = Rlabel_create("Choose a name and a directory to continue.");
  Rid device_label    = Rlabel_create("Device name");
  Rid directory_label = Rlabel_create("Directory");
  Rid directory_row   = Rwidget_create(R_WIDGET_HBOX);

  // Content
  Rtext_input_set_placeholder(deviceName, "Enter device name");
  Rtext_input_set_placeholder(directoryPath, "Enter directory path");
  Rbutton_set_text(browse_button, "\xef\x81\xbc  Browse");
  Rbutton_set_text(submit_button, "\xef\x81\xa1  Submit");

  // Behaviour
  Rbutton_set_clicked_callback(browse_button, trampoline_browse_callback, this);
  Rbutton_set_clicked_callback(submit_button, trampoline_submit_callback, this);

  // Hierarchy
  Rwidget_add_child(panel, title);
  Rwidget_add_child(panel, subtitle);
  Rwidget_add_child(panel, device_label);
  Rwidget_add_child(panel, deviceName);
  Rwidget_add_child(panel, directory_label);
  Rwidget_add_child(panel, directory_row);
  Rwidget_add_child(directory_row, directoryPath);
  Rwidget_add_child(directory_row, browse_button);
  Rwidget_add_child(panel, submit_button);

  // Spacing
  Rpanel_set_spacing(panel, 8.0f);
  Rpanel_set_spacing(directory_row, 8.0f);

  Rslot_set_padding(device_label, 0, 8, 0, 0);
  Rslot_set_padding(directory_label, 0, 8, 0, 0);
  Rslot_set_padding(submit_button, 0, 16, 0, 0);

  Rslot_set_fill(directoryPath, 1.0f); /* takes free width */
  Rslot_set_halign(submit_button, R_HALIGN_RIGHT);

  // Sizes
  Rwidget_set_attribute(deviceName, "Height", "36");
  Rwidget_set_attribute(directoryPath, "Height", "36");
  Rwidget_set_attribute(browse_button, "Height", "36");
  Rwidget_set_attribute(browse_button, "Width", "104");
  Rwidget_set_attribute(submit_button, "Height", "36");
  Rwidget_set_attribute(submit_button, "Width", "120");

  // Style
  Rwidget_set_attribute(title, "TextSize", "20");
  Rwidget_set_attribute(subtitle, "TextSize", "13");
  Rwidget_set_attribute(subtitle, "Color.Text", "#85858F");
  Rwidget_set_attribute(device_label, "TextSize", "13");
  Rwidget_set_attribute(directory_label, "TextSize", "13");
  Rwidget_set_attribute(submit_button, "Style", "Primary");

  Rwidget_set_attribute(title, "Font", "fonts/JetBrains-Bold.ttf");
  Rwidget_set_attribute(device_label, "Font", "fonts/JetBrains-Bold.ttf");
  Rwidget_set_attribute(directory_label, "Font", "fonts/JetBrains-Bold.ttf");

  Rwidget_set_metric(deviceName, R_METRIC_CORNER_RADIUS, 8);
  Rwidget_set_metric(directoryPath, R_METRIC_CORNER_RADIUS, 8);
  Rwidget_set_metric(browse_button, R_METRIC_CORNER_RADIUS, 8);
  Rwidget_set_metric(submit_button, R_METRIC_CORNER_RADIUS, 8);

  Rwindow_set_content(window, panel);
  Rslot_set_padding(panel, 24, 24, 24, 24); /* outer margin */
}
