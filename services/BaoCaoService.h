#ifndef BAO_CAO_SERVICE_H
#define BAO_CAO_SERVICE_H
#include <QDate>
#include <QString>
#include <QStringList>
#include <vector>

struct BaoCaoDatBan {
    QString madatban, tenkhach, dienthoai, ban, ngay, gio, songuoi, trangthai;
};
struct BaoCaoTongQuan {
    long long doanhThu = 0;
    long long tiencocdathu = 0;
    int tongluotdat = 0;
    std::vector<BaoCaoDatBan> danhsach;
};
class BaoCaoService {
public:
    BaoCaoTongQuan thongke(const QDate& tungay, const QDate& denngay,const QString& tukhoa = QString()) const; };
#endif
