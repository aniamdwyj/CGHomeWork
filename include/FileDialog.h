#pragma once

#include <string>
#include <vector>

class FileDialog {
public:
    // 打开文件对话框
    // filterPattern: 例如 "*.ply,*.PLY" 或 "*.obj,*.OBJ"
    // defaultPath: 默认路径（可选）
    static std::string OpenFile(const std::string& title, 
                                const std::string& filterPattern = "",
                                const std::string& defaultPath = "");
    
    // 保存文件对话框
    static std::string SaveFile(const std::string& title,
                                const std::string& filterPattern = "",
                                const std::string& defaultPath = "");
    
    // 选择文件夹对话框
    static std::string SelectFolder(const std::string& title,
                                     const std::string& defaultPath = "");
    
    // 显示消息框
    enum class MessageType {
        Info,
        Warning,
        Error,
        Question
    };
    
    static void ShowMessage(const std::string& title,
                           const std::string& message,
                           MessageType type = MessageType::Info);
    
    // 确认对话框
    static bool ShowConfirm(const std::string& title,
                           const std::string& message);
};

