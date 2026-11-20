//
// Created by hashir on 11/12/26.
//

#include "File.h"
#include <fstream>
#include <filesystem>
#include <algorithm>
#include <dtl/dtl.hpp>


#include <filesystem>

namespace file_helpers { //getChange helpers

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
        lines.push_back(cur);
        return lines;
    }

    /**
     *
     * @param path
     * @return Hash of file at given path
     */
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

    void writeAtomic(const std::filesystem::path& target, const std::string& data) {
        namespace fs = std::filesystem;

        // 1. Ensure the directory exists (important for .pickpkt/<peer_id>/src/...)
        if (target.has_parent_path()) {
            std::error_code ec;
            fs::create_directories(target.parent_path(), ec);
            if (ec) {
                throw std::runtime_error("writeAtomic: cannot create dir " + target.parent_path().string());
            }
        }

        // 2. Write to a temporary file first
        fs::path tmpPath = target;
        tmpPath += ".tmp";

        {
            std::ofstream out(tmpPath, std::ios::binary | std::ios::trunc);
            if (!out) {
                throw std::runtime_error("writeAtomic: cannot open temp file " + tmpPath.string());
            }

            out.write(data.data(), static_cast<std::streamsize>(data.size()));

            if (!out) {
                throw std::runtime_error("writeAtomic: failed writing to " + tmpPath.string());
            }
            // out closes here via RAII
        }

        // 3. Atomically replace the target file
        std::error_code ec;
        fs::rename(tmpPath, target, ec);
        if (ec) {
            // Clean up the temp file if rename fails
            fs::remove(tmpPath);
            throw std::runtime_error("writeAtomic: failed to rename temp file to " + target.string());
        }
    }
}
File::File(const std::filesystem::path& path) : file_name(path), file_type(FileType::UNKNOWN) {}
FileType File::getFileType() const { return file_type; }

File::~File() = default;



Change File::getChange(const bool &normal)const {
    return Change{ChangeKind::FULL, 0, file_name.filename().string(), file_helpers::readRaw(file_name)};
}
Change BinaryFile::getChange(const bool &normal) const {
    return File::getChange(normal);
}
Change TextFile::getChange(const bool & normal ) const {
    const std::string current = file_helpers::readRaw(file_name);
  const   std::filesystem::path snapshotPath = file_name.parent_path() / ".pickpkt" / "self" / file_name.filename();
   if (isNewFile() || !normal) {
    std::filesystem::copy_file(file_name, snapshotPath, std::filesystem::copy_options::overwrite_existing);
       return Change{ChangeKind::FULL, 0, file_name.filename().string(), current};
   }
  const   std::filesystem::path snapshotPath = file_name.parent_path() / ".pickpkt" / "self" / file_name.filename();
    const std::string snapshot = file_helpers::readRaw(snapshotPath);
    uint32_t snapshotHash = CRC::Calculate(snapshot.data(), snapshot.size(), CRC::CRC_32());
    if (snapshot == current)
    return Change{ChangeKind::PATCH, snapshotHash, file_name.filename().string(), {}};

    const auto oldLines = file_helpers::splitLines(snapshot);
    const auto newLines = file_helpers::splitLines(current);

    dtl::Diff<std::string> diff(oldLines, newLines);
    diff.compose();
    diff.composeUnifiedHunks();

    std::ostringstream out;
    diff.printUnifiedFormat(out);
    std::filesystem::copy_file(file_name, snapshotPath, std::filesystem::copy_options::overwrite_existing);
    return  Change{ ChangeKind::PATCH, snapshotHash, file_name.filename().string() , out.str() };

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


void TextFile::saveSnapshot() const {
    std::filesystem::path snapshotPath = file_name.parent_path() / ".pickpkt" / "self" / file_name.filename();
    file_helpers::writeAtomic(snapshotPath, file_helpers::readRaw(file_name));
}

