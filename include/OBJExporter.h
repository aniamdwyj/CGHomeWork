#pragma once

#include "Mesh.h"
#include <string>
#include <vector>
#include <memory>

class OBJExporter {
public:
    OBJExporter();
    ~OBJExporter();

    // 导出Mesh为OBJ文件
    bool ExportToFile(const std::string& filepath, const std::vector<std::shared_ptr<Mesh>>& meshes);

    // 获取最后错误信息
    std::string GetLastError() const { return m_lastError; }

private:
    std::string m_lastError;
};


