#pragma once
#include "../../core/LinuxFileSystem.h" // We need to include the interface we are implementing

class LinuxFileSystem : public IFileSystem {
public:
    std::string ReadFile(const std::string& path) override;
};
