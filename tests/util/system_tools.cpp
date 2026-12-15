#include "uxs_testsuite/util/system_tools.h"

#include "uxs/raii_caller.h"

#if WIN32
#    include <uxs/string_utf.h>

#    include <windows.h>

void util::remove_file(const char* fname) { ::DeleteFileW(uxs::utf_string_adapter<wchar_t>{}(fname).c_str()); }

std::vector<std::string> util::enum_files_in_directory(const std::string& path, std::string_view ext) {
    const auto search_path = uxs::utf_string_adapter<wchar_t>{}(path + "*" + std::string(ext));
    WIN32_FIND_DATAW find_file_data{};
    HANDLE h_find = ::FindFirstFileW(search_path.c_str(), &find_file_data);
    if (h_find == INVALID_HANDLE_VALUE) { return {}; }
    const auto close_guard = uxs::make_raii_caller(+[](HANDLE h) { ::FindClose(h); }, h_find);
    std::vector<std::string> file_names;
    do {
        file_names.emplace_back(path + uxs::utf_string_adapter<char>{}(find_file_data.cFileName));
    } while (::FindNextFileW(h_find, &find_file_data));
    return file_names;
}
#else
#    include <dirent.h>
#    include <unistd.h>

void util::remove_file(const char* fname) { ::unlink(fname); }

std::vector<std::string> util::enum_files_in_directory(const std::string& path, std::string_view ext) {
    DIR* dr = ::opendir((path + ".").c_str());
    if (dr == nullptr) { return {}; }
    const auto close_guard = uxs::make_raii_caller(+[](DIR* dr) { ::closedir(dr); }, dr);
    std::vector<std::string> file_names;
    while (true) {
        dirent* en = ::readdir(dr);
        if (en == nullptr) { break; }
        std::string_view name = en->d_name;
        if (name.size() >= ext.size() && name.substr(name.size() - ext.size()) == ext) {
            file_names.emplace_back(path + std::string(name));
        }
    }
    return file_names;
}
#endif
