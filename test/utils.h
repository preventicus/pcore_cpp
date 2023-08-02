#pragma once

#include <filesystem>

std::string getAbsolutePath(const std::string& currentFilePath, const std::string& relativePath) {
    std::filesystem::path currentDir = std::filesystem::path(currentFilePath).parent_path();

    std::filesystem::path filePath = currentDir / relativePath;

    return filePath.string();
}
