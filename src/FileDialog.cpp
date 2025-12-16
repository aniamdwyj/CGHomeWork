#include "FileDialog.h"
#include "tinyfiledialogs.h"
#include <vector>
#include <cstring>

std::string FileDialog::OpenFile(const std::string& title, 
                                 const std::string& filterPattern,
                                 const std::string& defaultPath) {
    const char* filters = nullptr;
    std::vector<const char*> filterArray;
    
    if (!filterPattern.empty()) {
        // tinyfiledialogs需要过滤器数组，每个过滤器是一个字符串
        // 例如: {"*.ply", "*.PLY", NULL}
        filterArray.push_back(filterPattern.c_str());
        filterArray.push_back(nullptr);
        filters = filterArray[0];
    }
    
    const char* defaultPathPtr = defaultPath.empty() ? nullptr : defaultPath.c_str();
    
    // tinyfiledialogs API: 
    // char * tinyfd_openFileDialog(char const * aTitle, char const * aDefaultPathAndFile, 
    //                              int aNumOfFilterPatterns, char const * const * aFilterPatterns, 
    //                              char const * aSingleFilterDescription, int aAllowMultipleSelects)
    const char* result = tinyfd_openFileDialog(
        title.c_str(),
        defaultPathPtr,
        filterArray.size() > 1 ? 1 : 0,  // aNumOfFilterPatterns
        filterArray.size() > 1 ? const_cast<const char**>(filterArray.data()) : nullptr,  // aFilterPatterns
        nullptr,  // aSingleFilterDescription
        0  // aAllowMultipleSelects
    );
    
    if (result) {
        std::string filePath(result);
        return filePath;
    }
    
    return "";
}

std::string FileDialog::SaveFile(const std::string& title,
                                 const std::string& filterPattern,
                                 const std::string& defaultPath) {
    std::vector<const char*> filterArray;
    
    if (!filterPattern.empty()) {
        filterArray.push_back(filterPattern.c_str());
        filterArray.push_back(nullptr);
    }
    
    const char* defaultPathPtr = defaultPath.empty() ? nullptr : defaultPath.c_str();
    
    // tinyfd_saveFileDialog(char const * aTitle, char const * aDefaultPathAndFile,
    //                       int aNumOfFilterPatterns, char const * const * aFilterPatterns,
    //                       char const * aSingleFilterDescription)
    const char* result = tinyfd_saveFileDialog(
        title.c_str(),
        defaultPathPtr,
        filterArray.size() > 1 ? 1 : 0,
        filterArray.size() > 1 ? const_cast<const char**>(filterArray.data()) : nullptr,
        nullptr
    );
    
    if (result) {
        return std::string(result);
    }
    
    return "";
}

std::string FileDialog::SelectFolder(const std::string& title,
                                     const std::string& defaultPath) {
    const char* defaultPathPtr = defaultPath.empty() ? nullptr : defaultPath.c_str();
    
    const char* result = tinyfd_selectFolderDialog(title.c_str(), defaultPathPtr);
    
    if (result) {
        return std::string(result);
    }
    
    return "";
}

void FileDialog::ShowMessage(const std::string& title,
                            const std::string& message,
                            MessageType type) {
    const char* dialogType = "ok";
    const char* iconType = "info";
    
    switch (type) {
        case MessageType::Info:
            iconType = "info";
            break;
        case MessageType::Warning:
            iconType = "warning";
            break;
        case MessageType::Error:
            iconType = "error";
            break;
        case MessageType::Question:
            iconType = "question";
            break;
    }
    
    tinyfd_messageBox(title.c_str(), message.c_str(), iconType, dialogType, 1);
}

bool FileDialog::ShowConfirm(const std::string& title,
                            const std::string& message) {
    int result = tinyfd_messageBox(
        title.c_str(),
        message.c_str(),
        "question",
        "okcancel",
        1
    );
    
    return result == 1; // 1 = OK, 0 = Cancel
}

