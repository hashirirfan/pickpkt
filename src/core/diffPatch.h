//
// Created by hashir on 11/17/26.
//

#ifndef PICKPKT_DIFFPATCH_H
#define PICKPKT_DIFFPATCH_H
// diffPatch.h
#pragma once
#include <vector>
#include <string>
std::string applyUnifiedDiff(const std::vector<std::string>& baseLines, const std::string& diffText);

#endif //PICKPKT_DIFFPATCH_H
