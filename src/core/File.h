//
// Created by hashir on 11/12/26.
//

#ifndef PICKPKT_FILES_H
#define PICKPKT_FILES_H
#include <filesystem>
#include <string>
extern std::string root_dir;
enum class FileType { UNKNOWN = 0, BINARY, TEXT};

class File {
private:
std::filesystem::path file_name;
    FileType file_type;

public:
static    bool isTextFile(const std::filesystem::path &);

File(std::string); //  Constructor

virtual ~File();
    virtual std::string getChange(); // return update made to file
 FileType getFileType();
    static std::unique_ptr<File> create(const std::filesystem::path& path);

};

class BinaryFile : public File {
    public:
    BinaryFile(const std::filesystem::path&);
    std::string getChange()override;
};


class TextFile : public File {
    public:
    TextFile(const std::filesystem::path& );
    std::string getChange()override;
};

#endif //PICKPKT_FILES_H
