#include "rec_dir_it.hpp"

namespace stdlike {
directory_entry::directory_entry(const char* path) : path_(path) {
    if (std::string(path_) != "." && std::string(path_) != "..") {
        stat(path_, &file_stat_);
    }
}

std::string directory_entry::path() const {
    if (!path_) {
        return "NULL";
    }
    return path_;
}

std::string directory_entry::permissions() {
    std::string modeval;
    mode_t perm = file_stat_.st_mode;
    modeval += (perm & S_IRUSR) ? 'r' : '-';
    modeval += (perm & S_IWUSR) ? 'w' : '-';
    modeval += (perm & S_IXUSR) ? 'x' : '-';
    modeval += (perm & S_IRGRP) ? 'r' : '-';
    modeval += (perm & S_IWGRP) ? 'w' : '-';
    modeval += (perm & S_IXGRP) ? 'x' : '-';
    modeval += (perm & S_IROTH) ? 'r' : '-';
    modeval += (perm & S_IWOTH) ? 'w' : '-';
    modeval += (perm & S_IXOTH) ? 'x' : '-';
    modeval += '\0';
    return modeval;
}

recursive_directory_iterator::recursive_directory_iterator(const char* path) {
    if (std::string(path) != "\0") {
        file_ = directory_entry(path);
        add_files(path, directory_options::none);
        if (!files_.empty()) {
            file_ = directory_entry(files_[0].c_str());
        }
    }
}

recursive_directory_iterator::recursive_directory_iterator(const char* path,
                                                           directory_options option) {
    file_ = directory_entry(path);
    add_files(path, option);
    file_ = directory_entry(files_[0].c_str());
}

recursive_directory_iterator::recursive_directory_iterator(directory_entry file, size_t ptr,
                                                           std::vector<std::string> files,
                                                           std::vector<size_t> depths,
                                                           size_t cur_depth)
    : file_(file),
      ptr_(ptr),
      files_(std::move(files)),
      depths_(std::move(depths)),
      cur_depth_(cur_depth) {
}

void recursive_directory_iterator::add_files(const char* path, directory_options option) {
    if (path == nullptr) {
        return;
    }
    DIR* dir = opendir(path);
    if (dir == nullptr) {
        throw "Error opening directory";
    }
    struct dirent* entry;
    entry = readdir(dir);
    while (entry != nullptr) {
        if (std::string(entry->d_name) == "." || std::string(entry->d_name) == "..") {
            entry = readdir(dir);
            continue;
        }
        std::string abs_path = std::string(path) + "/" + entry->d_name;
        directory_entry file(abs_path.c_str());
        std::string permission = file.permissions();
        if (option == directory_options::follow_directory_symlink) {
            if (permission[0] == 'r') {
                files_.push_back(abs_path);
                depths_.push_back(cur_depth_);
            } else {
                return perror("permission denied");
            }
        }
        if (option == directory_options::none) {
            if (!file.is_symlink()) {
                if (permission[0] == 'r') {
                    files_.push_back(abs_path);
                    depths_.push_back(cur_depth_);
                } else {
                    return perror("permission denied");
                }
            }
        }
        if (option == directory_options::skip_permission_denied) {
            if (!file.is_symlink()) {
                if (permission[0] == 'r') {
                    files_.push_back(abs_path);
                    depths_.push_back(cur_depth_);
                } else {
                    entry = readdir(dir);
                    continue;
                }
            }
        }
        if (file.is_directory()) {
            ++cur_depth_;
            add_files(abs_path.c_str(), option);
            --cur_depth_;
        }
        entry = readdir(dir);
    }
    closedir(dir);
}

recursive_directory_iterator& recursive_directory_iterator::operator++() {
    ++ptr_;
    if (ptr_ == files_.size() || files_.empty()) {
        *this = recursive_directory_iterator("\0");
        return *this;
    }
    file_ = directory_entry(files_[ptr_].c_str());
    cur_depth_ = depths_[ptr_];

    return *this;
}

size_t recursive_directory_iterator::depth() const {
    if (depths_.empty()) {
        return 0;
    }
    return depths_[ptr_];
}

void recursive_directory_iterator::pop() {
    --cur_depth_;
    while (depths_[ptr_] != cur_depth_ && !directory_entry(files_[ptr_].c_str()).is_directory()) {
        --ptr_;
    }
    file_ = directory_entry(files_[ptr_].c_str());
}

recursive_directory_iterator recursive_directory_iterator::begin() {
    if (files_.empty()) {
        return recursive_directory_iterator("\0");
    }
    return recursive_directory_iterator(directory_entry(files_[0].c_str()), 0, files_, depths_,
                                        depths_[0]);
}

recursive_directory_iterator recursive_directory_iterator::end() {
    if (files_.empty()) {
        return recursive_directory_iterator("\0");
    }
    return ++recursive_directory_iterator(directory_entry(files_[files_.size() - 1].c_str()),
                                          files_.size() - 1, files_, depths_,
                                          depths_[files_.size() - 1]);
}
}  // namespace stdlike