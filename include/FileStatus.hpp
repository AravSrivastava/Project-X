#pragma once 
#include <filesystem>

namespace fs = std::filesystem;

enum class FileStatus{
    Valid,
    NotFound,
    NotRegularFile,
    InvalidExtension
};

FileStatus validateFile(const fs::path& filepath);
