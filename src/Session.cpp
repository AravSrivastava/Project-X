#include "../include/Session.hpp"
#include <filesystem>
#include <iostream>
#include <cstdlib>
#include <stdexcept>
#include <unistd.h>

namespace fs = std::filesystem;

Session::Session() {
    fs::path temp = fs::temp_directory_path();
    std::string pattern = (temp / "ProjectX-XXXXXX").string();
    char* result = mkdtemp(pattern.data());

    if(result == nullptr){
        throw std::runtime_error("Failed to create a temporary directory ");
    }
    directory_ = result;
    
    std:: cout << directory_ <<'\n'; 
}

Session::~Session() {
    std::error_code ec;
    fs::remove_all(directory_, ec);
    if(ec){
        std::cout << "Cleanup failed: " <<ec.message() << '\n';
    }
}

const std::filesystem::path& Session::getDirectory() const{
    return directory_;
}