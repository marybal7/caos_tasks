#pragma once
#include <sys/stat.h>
#include <string>
#include <vector>
#include <dirent.h>

namespace stdlike {
enum class directory_options {
    none = 0,
    follow_directory_symlink = 1,
    skip_permission_denied = 2
};

class directory_entry {
public:
    directory_entry() = default;

    directory_entry(const char* path);

    ~directory_entry() = default;

    std::string path() const;

    bool is_socket() const {
        return S_ISSOCK(file_stat_.st_mode);
    }

    bool is_symlink() const {
        struct stat file_stat;
        lstat(path_, &file_stat);
        return S_ISLNK(file_stat.st_mode);
    }

    bool is_regular_file() const {
        return S_ISREG(file_stat_.st_mode);
    }

    bool is_block_file() const {
        return S_ISBLK(file_stat_.st_mode);
    }

    bool is_directory() const {
        return S_ISDIR(file_stat_.st_mode);
    }


    bool is_character_file() const {
        return S_ISCHR(file_stat_.st_mode);
    }

    bool is_fifo() const {
        return S_ISFIFO(file_stat_.st_mode);
    }

    size_t file_size() const {
        return file_stat_.st_size;
    }

    size_t hard_link_count() const {
        return file_stat_.st_nlink;
    }

    int64_t last_write_time() const {
        return file_stat_.st_mtim.tv_sec;
    }

    std::string permissions();

    void change_path(const char* path) {
        path_ = path;
    }

private:
    const char* path_ = "";
    struct stat file_stat_;
};


class recursive_directory_iterator {
public:
    recursive_directory_iterator() = default;

    recursive_directory_iterator(const char* path);

    recursive_directory_iterator(const char* path, directory_options option);

    recursive_directory_iterator(directory_entry file, size_t ptr,
                                 std::vector<std::string> files,
                                 std::vector<size_t> depths,
                                 size_t cur_depth);

    void add_files(const char* path, directory_options option);

    recursive_directory_iterator& operator++();

    directory_entry operator*() const {
        return file_;
    }

    directory_entry* operator->() {
        return &file_;
    }

    size_t depth() const;

    void pop();

    recursive_directory_iterator begin();

    recursive_directory_iterator end();

private:
    directory_entry file_;
    size_t ptr_ = 0;
    std::vector<std::string> files_;
    std::vector<size_t> depths_;
    size_t cur_depth_ = 0;
};

inline bool operator==(recursive_directory_iterator first,
                       recursive_directory_iterator second) {
    return first->path() == second->path();
}

inline bool operator!=(recursive_directory_iterator first,
                       recursive_directory_iterator second) {
    return !(first == second);
}

inline recursive_directory_iterator end(recursive_directory_iterator iter) {
    return iter.end();
}
} // namespace stdlike