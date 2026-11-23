#ifndef PICKPKT_PEERMAN_H
#define PICKPKT_PEERMAN_H
#include <filesystem>
#include <string>
#include "File.h"

class PeerMan {
private:
    std::string peer_ID; //this becomes the name of peer folder in .pickpkt/peers/<peer_ID>/
    std::filesystem::path peer_path;
    public:
   explicit PeerMan(const std::string &);
   bool updateChange(const Change&);
};


#endif //PICKPKT_PEERMAN_H
