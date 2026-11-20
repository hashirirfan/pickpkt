//
// Created by hashir on 11/15/26.
//

#include "PeerMan.h"
#include <filesystem>
// #include "File.h"
#include "File.h"
#include "diffPatch.h"
#include <stdexcept>
#include <cstdint>
#include <iostream>

PeerMan::PeerMan(const std::string &PID) :peer_ID(PID) {
    peer_path = root_dir / ".pickpkt/peers/" / peer_ID;
    // if (!std::filesystem::exists(peer_path)) { check is not needed.... apparently
        std::filesystem::create_directories(peer_path);
    //}
}


    void PeerMan::updateChange(const Change& change) {
    namespace fs = std::filesystem;

    // 1. Security: Prevent path traversal (e.g., "../../etc/passwd")
    if (change.file_name.empty() ||
        fs::path(change.file_name).is_absolute() ||
        change.file_name.find("..") != std::string::npos) {
        throw std::runtime_error("updateChange: malicious or invalid file_name: " + change.file_name);
    }

    const fs::path targetPath = peer_path / change.file_name;

    // --- Handle FULL files
    if (change.kind == ChangeKind::FULL) {
        try {
            file_helpers::writeAtomic(targetPath, change.payload_bytes);
        } catch (const std::runtime_error& e) {
            std::cout << "Error occured while writing to :" <<change.file_name << e.what() << std::endl;
        }
        return;
    }

    // 3. Handle PATCH files
    if (change.kind == ChangeKind::PATCH) {
        if (change.payload_bytes.empty()) {
            return;
        }

        // Cannot apply a patch if we don't have the base file
        if (!fs::exists(targetPath)) {
            throw std::runtime_error("updateChange: missing base file for patch: " + targetPath.string());
            // In the future, this is exactly where you'd trigger a "please resend full" message
        }

        // 4. Hash Check, the peer's base matches the sender's snapshot
        uint32_t currentHash = file_helpers::crcFile(targetPath);
        if (change.hash != currentHash) {
            throw std::runtime_error("updateChange: hash mismatch (out of sync) for: " + targetPath.string());
        }

        // 5. Apply the Unified Diff
        const std::string currentBytes = file_helpers::readRaw(targetPath);
        const auto baseLines = file_helpers::splitLines(currentBytes);

        try {
            // Use our custom applier instead of dtl
            std::string patchedBytes = applyUnifiedDiff(baseLines, change.payload_bytes);
            file_helpers::writeAtomic(targetPath, patchedBytes);
        }
        catch (const std::exception& e) {
            throw std::runtime_error("updateChange: failed to apply patch to " + targetPath.string() + " - " + e.what());
        }

        return;
    }

}



