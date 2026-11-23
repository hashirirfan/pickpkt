//
// Created by hashir on 11/15/26.
//

#ifndef PICKPKT_PEERMAN_H
#define PICKPKT_PEERMAN_H
#include <filesystem>
#include <string>
#include "File.h"

class PeerMan {
private:
    std::string peer_ID;
    std::filesystem::path peer_path;
    public:
   explicit PeerMan(const std::string &);
   bool updateChange(const Change&);
   std::vector<std::string> applyChanges(const std::vector<Change> &changeQueue);


};


#endif //PICKPKT_PEERMAN_H
