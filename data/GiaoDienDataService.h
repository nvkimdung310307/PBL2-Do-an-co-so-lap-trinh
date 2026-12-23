#ifndef GIAO_DIEN_DATA_SERVICE_H
#define GIAO_DIEN_DATA_SERVICE_H
#include <QString>
#include <string>
#include <vector>
#include <cstddef>

class GiaoDienDataService {
public:
    using Row = std::vector<std::string>;
    using Rows = std::vector<Row>;
    static bool laymuccocdatban(Rows& rows);
    static bool luumuccocdatban(const Rows& rows);
    static bool laylichsuquyettoan(Rows& rows);
    static bool luulichsuquyettoan(const Rows& rows);
    static bool chotmuccocchodatban(const std::string& madatban, const std::string& maban, long long soTienNhap = 0);
    static QString lastdataerror();
    static std::string utf8(const QString &value);
    static QString value(const Row &row, size_t index);
    static bool activebooking(const QString &status);
    static QString employeeid(const QString &username);
    static QString customername(const QString &id);
    static QString tablename(const QString &id);
    static QString areaname(const QString &id);
    static QString datetoday();
};

#endif