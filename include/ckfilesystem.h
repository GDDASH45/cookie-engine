#ifndef CKFILESYSTEM_H
#define CKFILESYSTEM_H

#include <cstdint>
#include <string>
#include <vector>

namespace ckengine
{
    class FileSystem
    {
    public:
        bool exists(const std::string &path) const;
        bool is_file(const std::string &path) const;
        bool is_directory(const std::string &path) const;

        bool create_directories(const std::string &path) const;

        bool read_file(const std::string &path, std::string &content) const;
        bool write_file(const std::string &path, const std::string &content) const;
        bool append_file(const std::string &path, const std::string &content) const;

        bool remove_file(const std::string &path) const;
        bool remove_directory(const std::string &path) const;
        bool copy_file(const std::string &source, const std::string &destination) const;
        bool rename(const std::string &source, const std::string &destination) const;

        bool file_size(const std::string &path, std::uintmax_t &size) const;

        std::string absolute_path(const std::string &path) const;
        std::string parent_path(const std::string &path) const;
        std::string extension(const std::string &path) const;

        std::vector<std::string> list_directory(const std::string &path) const;
    };
}

#endif
