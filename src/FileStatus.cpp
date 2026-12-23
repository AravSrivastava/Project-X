#include "../include/FileStatus.hpp"

FileStatus validateFile(const fs::path& filepath ){
    if(!fs::exists(filepath)){
        return FileStatus::NotFound;
    }
    if(!fs::is_regular_file(filepath)){
        return FileStatus::NotRegularFile;
    }
    if(filepath.extension() != ".cpp"){
        return FileStatus::InvalidExtension;
    }
    return FileStatus::Valid;
}

