#include "ckfilesystem.h"

#include <filesystem>
#include <fstream>
#include <iterator>

namespace fs = std::filesystem;

namespace ckengine
{
    bool FileSystem::exists(const std::string &path) const
    {
        std::error_code error;

        return fs::exists(path, error) && !error;
    }

    bool FileSystem::is_file(const std::string &path) const
    {
        std::error_code error;

        return fs::is_regular_file(path, error) && !error;
    }

    bool FileSystem::is_directory(const std::string &path) const
    {
        std::error_code error;

        return fs::is_directory(path, error) && !error;
    }

    bool FileSystem::create_directories(const std::string &path) const
    {
        std::error_code error;

        if (fs::exists(path, error))
            return !error && fs::is_directory(path, error) && !error;

        if (error)
            return false;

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

        return !file.bad();
    }

    bool FileSystem::write_file(const std::string &path, const std::string &content) const
    {
        std::ofstream file(path, std::ios::binary | std::ios::trunc);

        if (!file.is_open())
            return false;

        file.write(content.data(), static_cast<std::streamsize>(content.size()));
        file.flush();

        return file.good();
    }

    bool FileSystem::append_file(const std::string &path, const std::string &content) const
    {
        std::ofstream file(path, std::ios::binary | std::ios::app);

        if (!file.is_open())
            return false;

        file.write(content.data(), static_cast<std::streamsize>(content.size()));
        file.flush();

        return file.good();
    }

    bool FileSystem::remove_file(const std::string &path) const
    {
        std::error_code error;

        if (!fs::is_regular_file(path, error) || error)
            return false;

        return fs::remove(path, error) && !error;
    }

    bool FileSystem::remove_directory(const std::string &path) const
    {
        std::error_code error;

        if (!fs::is_directory(path, error) || error)
            return false;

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

    bool FileSystem::rename(const std::string &source, const std::string &destination) const
    {
        std::error_code error;

        fs::rename(source, destination, error);

        return !error;
    }

    bool FileSystem::file_size(const std::string &path, std::uintmax_t &size) const
    {
        std::error_code error;
        const std::uintmax_t result = fs::file_size(path, error);

        if (error)
            return false;

        size = result;

        return true;
    }

    std::string FileSystem::absolute_path(const std::string &path) const
    {
        std::error_code error;
        const fs::path result = fs::absolute(path, error);

        return error ? std::string() : result.lexically_normal().string();
    }

    std::string FileSystem::parent_path(const std::string &path) const
    {
        return fs::path(path).parent_path().string();
    }

    std::string FileSystem::extension(const std::string &path) const
    {
        return fs::path(path).extension().string();
    }

    std::vector<std::string> FileSystem::list_directory(const std::string &path) const
    {
        std::vector<std::string> entries;
        std::error_code error;
        fs::directory_iterator iterator(path, error);
        const fs::directory_iterator end;

        while (!error && iterator != end)
        {
            entries.push_back(iterator->path().filename().string());
            iterator.increment(error);
        }

        return entries;
    }
}
