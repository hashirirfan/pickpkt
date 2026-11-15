//
// Created by hashir on 11/12/26.
//

#include "File.h"
#include <fstream>
#include <filesystem>
#include <algorithm>
#include <dtl/dtl.hpp>
#include "CRC.h"


#include <filesystem>

namespace { //getChange helpers

    std::string readRaw(const std::string& path) {
        std::ifstream in(path, std::ios::binary);
        if (!in) throw std::runtime_error("TextFile: cannot open " + path);
        std::ostringstream ss;
        ss << in.rdbuf();
        return ss.str();
    }

    std::vector<std::string> splitLines(const std::string& data) {
        std::vector<std::string> lines;
        std::string cur;
        for (char c : data) {
            if (c == '\n') { lines.push_back(cur); cur.clear(); }
            else cur.push_back(c);
        }
        if (!cur.empty()) lines.push_back(cur);  // last line without trailing \n
        return lines;
    }

    uint32_t crcFile(const std::filesystem::path& path) {
        std::ifstream f(path, std::ios::binary);
        if (!f)                                     // <-- the check that was missing
            throw std::runtime_error("crcFile: cannot open " + path.string());

        std::vector<char> buffer(
            (std::istreambuf_iterator<char>(f)),
             std::istreambuf_iterator<char>());       // reads the WHOLE file

        if (f.bad())                                // <-- read error mid-stream
            throw std::runtime_error("crcFile: read error on " + path.string());

        return CRC::Calculate(buffer.data(), buffer.size(), CRC::CRC_32());
    }
}

File::File(const std::filesystem::path& path) : file_name(path), file_type(FileType::UNKNOWN) {}
FileType File::getFileType() const { return file_type; }

File::~File() = default;



Change File::getChange()const  { return Change{.kind = ChangeKind::FULL, .payload_bytes = readRaw(file_name)}; }
Change BinaryFile::getChange() const {
    return {};
}
Change TextFile::getChange() const {
    const std::string current = readRaw(file_name);
   if (isNewFile()) {
       return Change{ChangeKind::FULL, current};
   }
  const   std::filesystem::path snapshotPath = file_name.parent_path() / ".pickpkt" / "self" / file_name.filename();
    const std::string snapshot = readRaw(snapshotPath);
    if (snapshot == current)
        return Change{ ChangeKind::PATCH, {} };           // empty patch == no-op

    const auto oldLines = splitLines(snapshot);
    const auto newLines = splitLines(current);

    dtl::Diff<std::string> diff(oldLines, newLines);
    diff.compose();
    diff.composeUnifiedHunks();

    std::ostringstream out;
    diff.printUnifiedFormat(out);
    return  Change{ ChangeKind::PATCH, out.str() };

}



bool File::isTextFile(const std::filesystem::path& p) {
    std::error_code ec;
    if (!std::filesystem::is_regular_file(p, ec)) return false;

    std::ifstream f(p, std::ios::binary);
    if (!f) return false;

    char buf[8192];
    f.read(buf, sizeof(buf));
    std::streamsize n = f.gcount();

    return std::find(buf, buf + n, '\0') == buf + n;   // no NUL byte => text
}



std::unique_ptr<File> File::create(const std::filesystem::path& path) {
    {
        std::ifstream in(path, std::ios::binary);
        if (!in) return nullptr;
    }

    // Allocate appropriate derived class
    if (isTextFile(path)) {
        return std::make_unique<TextFile>(path);
    }
    return std::make_unique<BinaryFile>(path);
    }



//Binary File COnstruction
BinaryFile::BinaryFile(const std::filesystem::path& path) : File(path) {
    file_type = FileType::BINARY;
}

TextFile::TextFile(const std::filesystem::path& path) : File(path) {
    file_type = FileType::TEXT;
}

bool TextFile::isNewFile() const {
    //snapshot directory
    const std::filesystem::path self_dir = file_name.parent_path() /".pickpkt"/ "self";

    std::error_code ec;
    if (!std::filesystem::is_directory(self_dir, ec)) return true;  // no folder => nothing matches

    return !std::filesystem::is_regular_file(self_dir / file_name.filename(), ec);
}


void BinaryFile::setChange(const Change &) {

}
