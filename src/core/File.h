#ifndef PICKPKT_FILES_H
#define PICKPKT_FILES_H
#include "CRC.h"
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

extern std::filesystem::path root_dir;

namespace file_helpers {
  // getChange helpers
  // readRaw() -> read raw bytes of a  file into a string
  std::string readRaw(const std::string &path);
     // @return vector of lines from the raw data output by readRaw()
std::vector<std::string> splitLines(const std::string &data);

     // --> Write the data to target using a safe , temp-file method
void writeAtomic(const std::filesystem::path &target, const std::string &data);

} // helper funcs for getChange() and updateChange()

std::string applyUnifiedDiff(const std::vector<std::string>& baseLines, const std::string& diffText);

enum class FileType { UNKNOWN = 0, BINARY, TEXT }; //binary and text files are defined behavior for now
enum class ChangeKind : char { FULL, PATCH }; //new file = full, updated file = patch (diff)
struct Change {
  ChangeKind kind; // ChangeKind
  uint32_t hash; //hash of (n-1)th change, in case of diff
  std::string file_name; // name of file  (needed for Peer-side)
  std::string payload_bytes; //Raw bytes of the file
};

class File {
protected:
  std::filesystem::path file_name;
  FileType file_type;
  static bool isTextFile(const std::filesystem::path &p); //pretty self explanatory

public:
  explicit File(const std::filesystem::path &path); //  Constructor

  virtual ~File() = default;

  virtual Change getChange(const bool &) const = 0 ; // return update made to file
  FileType getFileType() const;// return file type
  const std::filesystem::path &getPath() const; //return the path of the file
  static std::unique_ptr<File> create(const std::filesystem::path &path); // smartly create a unique object of either binary or text type
};



// --- Binary File Class ---
class BinaryFile : public File {
public:
  explicit BinaryFile(const std::filesystem::path &path);
  Change getChange(const bool &) const override;
};

// --- Text File Class ---
class TextFile : public File {
public:
  explicit TextFile(const std::filesystem::path &path);// Text File Constructor
  Change getChange(const bool &) const override;
  bool isNewFile() const;// determine if a snapshot of 'this' TextFile Object exists
  void saveSnapshot() const; // make a copy of the file in self directory for next iteration of diff, (getChange() returns a diff of nth version and n-1th version of a file)
};

#endif // PICKPKT_FILES_H
