//
// Created by hashir on 11/12/26.
//

#ifndef PICKPKT_FILES_H
#define PICKPKT_FILES_H
#include <filesystem>
#include <memory>
#include <string>
extern std::string root_dir;

enum class FileType { UNKNOWN = 0, BINARY, TEXT };
enum class ChangeKind {FULL, PATCH};
struct Change {
    ChangeKind kind;
    std::string hash;
    std::string file_name;
    std::string payload_bytes;
};

class File {
protected:
    std::filesystem::path file_name;
    FileType file_type;
    static bool isTextFile(const std::filesystem::path& p);

public:
    explicit File(const std::filesystem::path& path); //  Constructor

    virtual ~File();

    virtual Change getChange() const; // return update made to file
    virtual void   setChange(const Change&) = 0;   // writes to path_
    FileType getFileType() const;
    const std::filesystem::path& getPath() const { return file_name; }

    static std::unique_ptr<File> create(const std::filesystem::path& path);
};

class BinaryFile : public File {
public:
    explicit BinaryFile(const std::filesystem::path& path);
Change getChange()const  override  ;
    virtual void   setChange(const Change&) override;   // writes to path_
};


class TextFile : public File {
public:
    explicit TextFile(const std::filesystem::path& path);
    Change getChange() const override;
    bool isNewFile()const ;
    virtual void   setChange(const Change&) override;   // writes to path_
};

#endif // PICKPKT_FILES_H
