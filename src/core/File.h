//
// Created by hashir on 11/12/26.
//

#ifndef PICKPKT_FILES_H
#define PICKPKT_FILES_H
#include "CRC.h"
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

extern std::filesystem::path root_dir;

namespace file_helpers {
std::string readRaw(const std::string &path);
std::vector<std::string> splitLines(const std::string &data);

void writeAtomic(const std::filesystem::path &target, const std::string &data);

} // namespace file_helpers

enum class FileType { UNKNOWN = 0, BINARY, TEXT };
enum class ChangeKind : char { FULL, PATCH };
struct Change {
  ChangeKind kind;
  uint32_t hash;
  std::string file_name;
  std::string payload_bytes;
};

class File {
protected:
  std::filesystem::path file_name;
  FileType file_type;
  static bool isTextFile(const std::filesystem::path &p);

public:
  explicit File(const std::filesystem::path &path); //  Constructor

  virtual ~File();

  virtual Change getChange(const bool &) const; // return update made to file
  FileType getFileType() const;
  const std::filesystem::path &getPath() const; //return the path of the file
  static std::unique_ptr<File> create(const std::filesystem::path &path); // smartly create a unique object of either binary or text type
};

class BinaryFile : public File {
public:
  explicit BinaryFile(const std::filesystem::path &path);
  Change getChange(const bool &) const override;
};

class TextFile : public File {
public:
  explicit TextFile(const std::filesystem::path &path);
  Change getChange(const bool &) const override;
  bool isNewFile() const;
  void saveSnapshot() const;
};

#endif // PICKPKT_FILES_H
