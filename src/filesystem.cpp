#include "ckfilesystem.h"

#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

namespace ckengine
{
    bool FileSystem::exists(const std::string &path) const
    {
        return fs::exists(path);
    }

    bool FileSystem::is_directory(const std::string &path) const
    {
        return fs::is_directory(path);
    }

    bool FileSystem::create_directories(const std::string &path) const
    {
        std::error_code error;

        if (fs::exists(path, error))
            return !error && fs::is_directory(path, error);

        return fs::create_directories(path, error) && !error;
    }

    bool FileSystem::read_file(const std::string &path, std::string &content) const
    {
        std::ifstream file(path, std::ios::binary);

        if (!file.is_open())
            return false;

        content.assign(
            std::istreambuf_iterator<char>(file),
            std::istreambuf_iterator<char>()
        );

        return file.good() || file.eof();
    }

    bool FileSystem::write_file(const std::string &path, const std::string &content) const
    {
        std::ofstream file(path, std::ios::binary | std::ios::trunc);

        if (!file.is_open())
            return false;

        file.write(content.data(), static_cast<std::streamsize>(content.size()));

        return file.good();
    }

    bool FileSystem::append_file(const std::string &path, const std::string &content) const
    {
        std::ofstream file(path, std::ios::binary | std::ios::app);

        if (!file.is_open())
            return false;

        file.write(content.data(), static_cast<std::streamsize>(content.size()));

        return file.good();
    }

    bool FileSystem::remove_file(const std::string &path) const
    {
        std::error_code error;

        return fs::remove(path, error) && !error;
    }

    bool FileSystem::copy_file(const std::string &source, const std::string &destination) const
    {
        std::error_code error;

        return fs::copy_file(
            source,
            destination,
            fs::copy_options::overwrite_existing,
            error
        ) && !error;
    }

    std::vector<std::string> FileSystem::list_directory(const std::string &path) const
    {
        std::vector<std::string> entries;
        std::error_code error;

        for (const auto &entry : fs::directory_iterator(path, error))
        {
            if (error)
                break;

            entries.push_back(entry.path().filename().string());
        }

        return entries;
    }
}
