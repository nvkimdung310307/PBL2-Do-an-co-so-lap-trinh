#ifndef TEXT_FILE_MANAGER_H
#define TEXT_FILE_MANAGER_H

#include <string>
#include <vector>
#include <QString>

class textfilemanager {
protected:
    QString loicuicung;

    std::string thumucdulieu();
    std::string duongdanfile(const std::string& tenfile);
    bool docfile(const std::string& tenfile, std::vector<std::vector<std::string>>& mangdulieu);
    bool ghifile(const std::string& tenfile, const std::vector<std::vector<std::string>>& mangdulieu);

public:
    textfilemanager() = default;
    virtual ~textfilemanager() = default;
    QString layloicuicung();
};

class TextFileManager {
public:
    using Row = std::vector<std::string>;
    using Rows = std::vector<Row>;

    static std::string dataDirectory();
    static std::string filePath(const std::string& fileName);
    static bool read(const std::string& fileName, std::vector<Row>& rows);
    static bool write(const std::string& fileName, const std::vector<Row>& rows);
    static QString lastError();
    static QString lastErrorMessage();
};

#endif