//
// Created by hashir on 11/12/26.
//

#include "File.h"
#include <fstream>
#include <filesystem>
#include <algorithm>


#include <filesystem>

File::File(std::string name) : file_name(name) {file_type = FileType::UNKNOWN;}


virtual File::~File() = default;

// GET CHANGE
std::string File::getChange() { //base class shouldn't return anything
    return null;
}
std::string BinaryFile::getChange() {
    return null;
}
std::string TextFile::getChange() {
    return null;
}


//Text/binary differentiation logic
static bool File::isTextFile(const std::filesystem::path &p) {
    if (!std::filesystem::is_regular_file(p)) return false;

    std::ifstream f(p, std::ios::binary);
    if (!f) return false;

    char buf[8192];
    f.read(buf, sizeof(buf));
    std::streamsize n = f.gcount();

    return std::find(buf, buf + n, '\0') == buf + n;   // no NUL byte => text
}



std::unique_ptr<File> File::create(const std::filesystem::path& path) {
    // 1. Open the file (at least the first few bytes)
    std::ifstream in(path, std::ios::binary);
    if (!in) return nullptr; // or throw

    //Allocate appropriate derived class
    if (isTextFile(in)) {
        return std::make_unique<TextFile>(path);
    } else {
        return std::make_unique<BinaryFile>(path);
    }
}


//Binary File COnstruction
BinaryFile::BinaryFile(const std::filesystem::path& path) : File(path) {
    if (!isTextFile(path)) {
        file_type = FileType::BINARY;
    }
}

TextFile::TextFile(const std::filesystem::path& path) : File(path) {
    if (isTextFile(path)) {
        file_type = FileType::TEXT;
    }
}
