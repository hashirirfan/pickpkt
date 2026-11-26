
#include <iostream>
#include <fstream>
#include <string>
#include <iterator>
#include <unordered_map>
#include <vector>
#include <sstream>
#include <raven.hpp>
#include <filesystem>



namespace fs = std::filesystem;

struct chunk_info
{
    int saved_line = 0;
    int saved_column = 0;
    bool cursor_saved = false;
    std::string selected_chunk;
};

struct FilePane
{
    std::string folderPath;
    std::string folderName;
    
    Rid tree = R_INVALID_ID;
    Rid editor = R_INVALID_ID;

    std::unordered_map<Rid, fs::path> item_paths;

    fs::path current_file;
};

struct AppState
{
    FilePane local;
    FilePane peer;

    Rid insert_button=R_INVALID_ID;
    bool insert_mode=true;
    raven::Window window;
    chunk_info cursor;

};

AppState s;

void toggle_insert_mode(Rid sender,const char * action,void * user_data)
{
    if(s.insert_mode)
    {
        s.insert_mode=false;
        Rid insert_mode = Rwidget_find(s.window,"InsertModeButton");
        Rbutton_set_text(insert_mode,"CHUNK");
    }
    else
    {
        s.insert_mode=true;
        Rid insert_mode = Rwidget_find(s.window,"InsertModeButton");
        Rbutton_set_text(insert_mode,"RAW");
        Rwidget_set_visibility(s.insert_button, R_HIDDEN);

    }

}

void set_local_cursor()
{
    Rtext_editor_get_cursor(s.local.editor,&s.cursor.saved_line,&s.cursor.saved_column);

    s.cursor.cursor_saved = true;
}

void insert_chunk(Rid sender, const char* action, void* user_data)
{
    if (!s.cursor.cursor_saved || s.cursor.selected_chunk.empty())
        return;

    Rtext_editor_set_cursor(s.local.editor,s.cursor.saved_line,s.cursor.saved_column);
    Rtext_editor_insert_text(s.local.editor,s.cursor.selected_chunk.c_str());
    Rwidget_set_visibility(s.insert_button, R_HIDDEN);
    
    s.cursor.selected_chunk.clear();
    s.cursor.cursor_saved = false;

}

bool find_nearest_block(int clicked_line,int& start, int& end)
{
    const char* text = Rtext_editor_get_text(s.peer.editor);

    if (!text)
        return false;

    std::vector<std::string> lines;
    std::stringstream input(text);
    std::string line;

    while (std::getline(input, line))
        lines.push_back(line);

    if (clicked_line < 0 || clicked_line >= (int)lines.size())
        return false;

    int depth = 0;
    int opening_line = -1;

    for (int i = clicked_line; i >= 0; i--)
    {

        for (int j = (int)lines[i].size() - 1; j >= 0; j--)
        {
            if (lines[i][j] == '}')
                depth++;

            else if (lines[i][j] == '{')
            {
                if (depth == 0)
                {
                    opening_line = i;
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

    depth = 0;

    for (int i = opening_line; i < (int)lines.size(); i++)
    {


        for (int j = 0; j < (int)lines[i].size(); j++)
        {
            if (lines[i][j] == '{')
            {
                depth++;
            }
            else if (lines[i][j] == '}')
            {
                depth--;

                if (depth == 0)
                {
                    start = opening_line;
                    end = i;
                    return true;
                }

            }
        }
    }

    return false;
}

void select_chunk()
{
    set_local_cursor();
    int clicked_line;
    int clicked_column;

    Rtext_editor_get_cursor(s.peer.editor,&clicked_line,&clicked_column);

    int start, end;

    if (!find_nearest_block(clicked_line, start, end))
        return;

    const char* text = Rtext_editor_get_text(s.peer.editor);

    std::stringstream input(text);
    std::string line;

    s.cursor.selected_chunk.clear();

    for (int i = 0; i <= end; i++)
    {
        std::getline(input, line);

        if (i >= start)
            s.cursor.selected_chunk += line + "\n";
    }

        const char* ending_line = Rtext_editor_get_line(s.peer.editor, end);

        int end_column = ending_line? (int)std::string(ending_line).size(): 0;

        Rtext_editor_select(
        s.peer.editor,
        start, 0,
        end, end_column
        );

    Rwidget_set_visibility(s.insert_button, R_VISIBLE);
}

int peer_editor_event(Rid widget, const REvent* event, void* user_data)
{
    if (event == nullptr)
        return R_FALSE;

    if (event->type == R_EVENT_MOUSE_UP && event->button == R_MOUSE_LEFT && !s.insert_mode )
    {
        
            select_chunk();
    }

    return R_FALSE;
}

void scan_folder(FilePane& pane,Rid parent,const fs::path& folder)
{
    try
    {
        for (const auto& entry : fs::directory_iterator(folder))
        {
            std::string name =entry.path().filename().string();

            std::error_code ec;

            auto status = entry.symlink_status(ec);

            if (ec || fs::is_symlink(status))
                continue;


            if (fs::is_directory(status))
            {
                Rid folder_item = Rtree_view_add_item(
                    pane.tree,
                    parent,
                    name.c_str()
                );

                if (folder_item == R_INVALID_ID)
                    continue;

                pane.item_paths[folder_item] = entry.path();

                scan_folder(
                    pane,
                    folder_item,
                    entry.path()
                );
            }


            else if (fs::is_regular_file(status))
            {
                Rid file_item = Rtree_view_add_item(
                    pane.tree,
                    parent,
                    name.c_str()
                );

                if (file_item != R_INVALID_ID)
                {
                    pane.item_paths[file_item] = entry.path();
                }
            }
        }
    }
    catch (const fs::filesystem_error& error)
    {
        std::cerr << "Folder error: "
                  << error.what() << '\n';
    }
}

void load_folder(FilePane& pane,const fs::path& folder)
{

    if (!fs::is_directory(folder))
    {
        std::cout << "Invalid folder: " << folder << '\n';
        return;
    }

    pane.item_paths.clear();

    pane.current_file.clear();

    Rtext_editor_set_text(pane.editor, "");

    Rtree_view_clear_items(pane.tree);


    std::string name = folder.filename().string();

    if (name.empty())
        name = folder.string();


    Rid root = Rtree_view_add_item(
        pane.tree,
        R_INVALID_ID,
        name.c_str()
    );

    if (root == R_INVALID_ID)
        return;


    pane.item_paths[root] = folder;
    scan_folder(pane, root, folder);
    Rtree_item_set_expanded(root, 1);
}

void open_file(Rid tree,Rid item,void* user_data)
{
    FilePane* pane = static_cast<FilePane*>(user_data);

    auto found = pane->item_paths.find(item);

    if (found == pane->item_paths.end())
        return;


    fs::path file_path = found->second;

    if (!fs::is_regular_file(file_path) )
        return;

    std::ifstream file(file_path,std::ios::binary);

    if (!file)
    {
        std::cout << "Cannot open file: "<< file_path << '\n';
        return;
    }


    std::string contents{std::istreambuf_iterator<char>(file),std::istreambuf_iterator<char>()};

    if (file.bad())
    {
        std::cout << "Error reading file!\n";
        return;
    }

    Rtext_editor_set_text(pane->editor,contents.c_str());

    pane->current_file = file_path;

    Rid PeerCurrentFile=Rwidget_find(s.window,"PeerCurrentFile");
    Rid LocalCurrentFile=Rwidget_find(s.window,"LocalCurrentFile");

    if (PeerCurrentFile != R_INVALID_ID && LocalCurrentFile != R_INVALID_ID )
    {
        Rlabel_set_text(LocalCurrentFile,(s.local.current_file.filename()).c_str());
        Rlabel_set_text(PeerCurrentFile,(s.peer.current_file.filename()).c_str());
    }

}

void save_file(Rid sender,const char* action,void* user_data)
{
    FilePane* pane = static_cast<FilePane*>(user_data);

    if (pane->current_file.empty())
    {
        std::cout << "No local file is open\n";
        return;
    }

    const char* contents =
        Rtext_editor_get_text(pane->editor);

    if (!contents)
        return;

    std::ofstream file(pane->current_file,std::ios::binary | std::ios::trunc);

    if (!file)
    {
        std::cout << "Cannot save file!\n";
        return;
    }

    file << contents;
    file.close();

    if (!file)
    {
        std::cout << "Error saving file!\n";
        return;
    }

}

void update_state()
{
    fs::path rootfolder = fs::current_path();
    fs::path peerfolder = rootfolder / "Peers";

    s.local.folderPath = rootfolder.string();
    s.local.folderName = rootfolder.filename().string();

    s.peer.folderPath = peerfolder.string();
    s.peer.folderName = peerfolder.filename().string();

    if (s.local.folderName.empty())
        s.local.folderName = rootfolder.string();

    Rid local_cwd = Rwidget_find(s.window, "LocalPath");
    Rid local_cwd_name = Rwidget_find(s.window, "Local_FolderName");
    Rid local_cwf = Rwidget_find(s.window, "LocalCurrentFile");

    
    Rid parent_peer_cwd = Rwidget_find(s.window, "Parent_PeerPath");
    Rid peer_cwd = Rwidget_find(s.window, "PeerPath");
    Rid peer_cwf = Rwidget_find(s.window, "PeerCurrentFile");
    

    if (local_cwd != R_INVALID_ID)
        Rlabel_set_text(local_cwd, s.local.folderPath.c_str());
    if (local_cwd_name != R_INVALID_ID)
        Rlabel_set_text(local_cwd_name, (s.local.folderName+"/").c_str());
    if (local_cwf != R_INVALID_ID)
        Rlabel_set_text(local_cwf, s.local.current_file.c_str());

    if (parent_peer_cwd != R_INVALID_ID)
        Rlabel_set_text(parent_peer_cwd, (s.local.folderName+"/").c_str());
    if (peer_cwd != R_INVALID_ID)
        Rlabel_set_text(peer_cwd, (s.peer.folderName+"/").c_str());
    if (peer_cwf != R_INVALID_ID)
        Rlabel_set_text(peer_cwf, s.peer.current_file.c_str());


    s.local.tree = Rwidget_find(s.window, "local_file_explorer");
    s.local.editor = Rwidget_find(s.window, "local_code");

    s.peer.tree = Rwidget_find(s.window, "peer_file_explorer");
    s.peer.editor = Rwidget_find(s.window, "peer_code");

    if (s.local.tree == R_INVALID_ID ||s.local.editor == R_INVALID_ID ||s.peer.tree == R_INVALID_ID ||s.peer.editor == R_INVALID_ID)
    {
        std::cout << "A TreeView or TextEditor was not found!\n";
        return;
    }

    load_folder(s.local, rootfolder);

    if (fs::is_directory(peerfolder))
    {
        load_folder(s.peer, peerfolder);
    }
    else
    {
        std::cout << "Peers folder does not exist\n";
    }


    s.insert_button = Rwidget_find(s.window, "InsertButton");

    if (s.insert_button != R_INVALID_ID)
    {
        Rwidget_set_visibility(s.insert_button, R_HIDDEN);
    }
}


int main()
{
    if (!raven::init(R_BACKEND_VULKAN))
    {
        std::cout << "Failed to initialize Raven\n";
        return 1;
    }

    auto window = raven::Window::create_from_xml_file("UI.xml");

    if (!window)
    {
        std::cout << "Failed to load UI.xml\n";
        raven::shutdown();
        return 1;
    }
    s.window=window;

    update_state();


    Rtree_view_set_activated_callback(s.local.tree,open_file,&s.local);
    Rtree_view_set_activated_callback(s.peer.tree,open_file,&s.peer);
    Rwidget_set_event_callback(s.peer.editor,peer_editor_event,nullptr);


    Raction_bind("editor.save",save_file,&s.local);
    Raction_bind("chunk.InsertButton", insert_chunk, nullptr);
    Raction_bind("chunk.InsertModeButton", toggle_insert_mode, nullptr);

    while (raven::wait_frame(-1.0))
    {
    }


    Raction_unbind("editor.save");
    Raction_unbind("chunk.InsertButton");
    Raction_unbind("chunk.InsertModeButton");

    raven::shutdown();

    return 0;
}
