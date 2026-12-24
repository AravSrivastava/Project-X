#pragma once

#include "filesystem"

class Session{
    private:
    std::filesystem::path directory_;


    public:
    Session();
    ~Session();

    const std:: filesystem :: path& getDirectory() const;
};