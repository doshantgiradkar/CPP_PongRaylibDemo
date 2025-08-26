#pragma once // Use pragma once or include guards
#include <string>

class IFileSystem {
public:
	virtual ~IFileSystem() = default;
    virtual std::string ReadFile(const std::string& path) = 0;
};
