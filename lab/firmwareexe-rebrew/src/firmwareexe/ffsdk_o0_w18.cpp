// Wave 18 (-O0 -std=gnu++11):
//   ffsdk::FileManager::entryList (0x00274c8c, 1326 B)
//   ffsdk::ZipImpl::uncompressFile (0x0027ce68, 1628 B)

#include <dirent.h>
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <algorithm>
#include <string>
#include <vector>

extern "C" {
typedef void *unzFile;
struct unz_file_info {
    uint8_t pad[0x50];
};
int unzGetCurrentFileInfo(unzFile file,
                          unz_file_info *pfile_info,
                          char *szFileName,
                          unsigned long fileNameBufferSize,
                          void *extraField,
                          unsigned long extraFieldBufferSize,
                          char *szComment,
                          unsigned long commentBufferSize);
int unzOpenCurrentFilePassword(unzFile file, const char *password);
int unzReadCurrentFile(unzFile file, void *buf, unsigned len);
int unzCloseCurrentFile(unzFile file);
}

namespace ffsdk {

enum FileType {
    TYPE_NONE = 0,
    TYPE_FILE = 1,
    TYPE_DIR = 2
};

struct FileInfo {
    FileType type;      // +0x00
    unsigned int size;  // +0x04
    long mtime;         // +0x08
    std::string name;   // +0x0c
    std::string user;   // +0x10

    FileInfo();
    ~FileInfo();
};

bool compareFileInfo(const FileInfo &a, const FileInfo &b);

class Utils {
public:
    static bool startWith(const std::string &str, const std::string &prefix, bool caseSensitive = false);
    static bool endWith(const std::string &str, const std::string &suffix, bool caseSensitive = false);
    static std::string combine(const std::string &path1, const std::string &path2);
};

class FileManager {
public:
    static FileInfo makeFileInfo(const std::string &path, const struct stat &st);
    static int mkdir(const std::string &path);
    static int entryList(std::vector<FileInfo> &list,
                         const std::string &path,
                         bool recursive,
                         bool onlyFiles,
                         bool sorted,
                         const std::string &prefix,
                         const std::vector<std::string> &suffixes);
};

class ZipImpl {
public:
    int uncompressFile(void *uf, const std::string &destDir, const std::string &password);
};

// ADDRESS: FIRMWAREEXE 0x00274c8c
// SYMBOL: _ZN5ffsdk11FileManager9entryListERSt6vectorINS_8FileInfoESaIS2_EERKSsbbbS7_RKS1_ISsSaISsEE
int FileManager::entryList(std::vector<FileInfo> &list,
                           const std::string &path,
                           bool recursive,
                           bool onlyFiles,
                           bool sorted,
                           const std::string &prefix,
                           const std::vector<std::string> &suffixes)
{
    list.clear();
    DIR *dir = opendir(path.c_str());
    if (!dir) {
        fprintf(stderr, "src/FileManager.cpp[%d]: open dir (%s) fail: %s\n",
                369, path.c_str(), strerror(errno));
        return -errno;
    }

    struct dirent *entry;
    std::string fullPath;
    while ((entry = readdir(dir)) != 0) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }
        fullPath = path + "/" + entry->d_name;
        struct stat st;
        if (stat(fullPath.c_str(), &st) != 0) {
            fprintf(stderr, "src/FileManager.cpp[%d]: stat file (%s) fail: %s\n",
                    383, fullPath.c_str(), strerror(errno));
            continue;
        }
        bool isDir = S_ISDIR(st.st_mode) != 0;
        if (isDir && !recursive && onlyFiles) {
            continue;
        }
        if (isDir) {
            if (!onlyFiles) {
                list.push_back(makeFileInfo(fullPath, st));
            }
            if (recursive) {
                std::vector<FileInfo> subList;
                if (entryList(subList, fullPath.c_str(), recursive, onlyFiles, false, prefix, suffixes) == 0) {
                    list.insert(list.end(), subList.begin(), subList.end());
                }
            }
        } else {
            if (!prefix.empty() && !Utils::startWith(entry->d_name, prefix, false)) {
                continue;
            }
            if (!suffixes.empty()) {
                for (unsigned int i = 0; i < suffixes.size(); i++) {
                    if (Utils::endWith(entry->d_name, suffixes[i], false)) {
                        list.push_back(makeFileInfo(fullPath, st));
                        break;
                    }
                }
            } else {
                list.push_back(makeFileInfo(fullPath, st));
            }
        }
    }
    closedir(dir);
    if (sorted) {
        std::sort(list.begin(), list.end(), compareFileInfo);
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0027ce68
// SYMBOL: _ZN5ffsdk7ZipImpl14uncompressFileEPvRKSsS3_
int ZipImpl::uncompressFile(void *uf, const std::string &destDir, const std::string &password)
{
    int ret = 0;
    unz_file_info fileInfo;
    char filename[256];
    char buf[16384];

    ret = unzGetCurrentFileInfo(uf, &fileInfo, filename, sizeof(filename), 0, 0, 0, 0);
    if (ret != 0) {
        fprintf(stderr, "src/ZipImpl.cpp[%d]: unzGetCurrentFileInfo error, %d\n", 237, ret);
        return -1;
    }

    char *p = filename;
    char *fileNameWithoutPath = filename;
    while (*p != '\0') {
        if (*p == '/' || *p == '\\') {
            fileNameWithoutPath = p + 1;
        }
        p++;
    }

    if (*fileNameWithoutPath == '\0') {
        ret = FileManager::mkdir(Utils::combine(destDir, filename));
        if (ret != 0) {
            fprintf(stderr, "src/ZipImpl.cpp[%d]: mkdir (%s) error, %d\n", 252, filename, ret);
            return -1;
        }
        return 0;
    }

    ret = unzOpenCurrentFilePassword(uf, password.empty() ? 0 : password.c_str());
    if (ret != 0) {
        fprintf(stderr, "src/ZipImpl.cpp[%d]: unzOpenCurrentFilePassword error, %d\n", 260, ret);
        return -1;
    }

    if (fileNameWithoutPath != filename) {
        char saved = *(fileNameWithoutPath - 1);
        *(fileNameWithoutPath - 1) = '\0';
        ret = FileManager::mkdir(Utils::combine(destDir, filename));
        if (ret != 0) {
            fprintf(stderr, "src/ZipImpl.cpp[%d]: mkdir (%s) error, %d\n", 269, filename, ret);
            unzCloseCurrentFile(uf);
            return -1;
        }
        *(fileNameWithoutPath - 1) = saved;
    }

    FILE *fp = fopen(Utils::combine(destDir, filename).c_str(), "wb");
    if (!fp) {
        fprintf(stderr, "src/ZipImpl.cpp[%d]: fopen (%s) error\n", 279, filename);
        unzCloseCurrentFile(uf);
        return -1;
    }

    do {
        ret = unzReadCurrentFile(uf, buf, sizeof(buf));
        if (ret < 0) {
            fprintf(stderr, "src/ZipImpl.cpp[%d]: unzReadCurrentFile error, %d\n", 288, ret);
            break;
        }
        if (ret > 0) {
            if (fwrite(buf, ret, 1, fp) != 1) {
                fprintf(stderr, "src/ZipImpl.cpp[%d]: write uncompress error, %s\n",
                        293, strerror(errno));
                ret = -1;
                break;
            }
        }
    } while (ret > 0);

    if (fp != 0) {
        fclose(fp);
    }

    ret = unzCloseCurrentFile(uf);
    if (ret != 0) {
        fprintf(stderr, "src/ZipImpl.cpp[%d]: unzCloseCurrentFile error, %d\n", 305, ret);
    }
    return ret;
}

} // namespace ffsdk
