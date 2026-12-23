#include "GiaoDienDataService.h"
#include "DichVuQuyetToan.h"
#include "DichVuMucCoc.h"
#include "services/KhuVucService.h"
#include "services/KhachHangService.h"
#include "services/BanService.h"
#include "../taikhoan/TaiKhoanService.h"
#include <QDate>
#include <QByteArray>

bool GiaoDienDataService::laymuccocdatban(Rows& rows) {
    dichvumuccoc dichvu;
    std::vector<doituongmuccoc> danhsach;
    if (!dichvu.laydanhsach(danhsach)) return false;

    rows.clear();
    for (const auto& dt : danhsach) {
        rows.push_back({dt.madatban, dt.makhuvuc, dt.tiencoc});
    }
    return true;
}
bool GiaoDienDataService::luumuccocdatban(const Rows& rows) {
    dichvumuccoc dichvu;
    std::vector<doituongmuccoc> danhsach;
    for (const auto& hang : rows) {
        if (hang.size() >= 3) {
            doituongmuccoc dt;
            dt.madatban = hang[0];
            dt.makhuvuc = hang[1];
            dt.tiencoc = hang[2];
            danhsach.push_back(dt);
        }
    }
    return dichvu.luudanhsach(danhsach);
}
bool GiaoDienDataService::laylichsuquyettoan(Rows& rows) {
    dichvuquyettoan dichvu;
    std::vector<doituongquyettoan> danhsach;
    if (!dichvu.laydanhsach(danhsach)) return false;

    rows.clear();
    for (const auto& dt : danhsach) {
        rows.push_back({
            dt.madatban, dt.tongbill, dt.tiencoc,
            dt.khachnopthem, dt.tienhoanlai, dt.thoigian
        });
    }
    return true;
}
bool GiaoDienDataService::luulichsuquyettoan(const Rows& rows) {
    dichvuquyettoan dichvu;
    std::vector<doituongquyettoan> danhsach;
    for (const auto& hang : rows) {
        if (hang.size() >= 6) {
            doituongquyettoan dt;
            dt.madatban = hang[0];
            dt.tongbill = hang[1];
            dt.tiencoc = hang[2];
            dt.khachnopthem = hang[3];
            dt.tienhoanlai = hang[4];
            dt.thoigian = hang[5];
            danhsach.push_back(dt);
        }
    }
    return dichvu.luudanhsach(danhsach);
}
bool GiaoDienDataService::chotmuccocchodatban(
    const std::string& madatban, const std::string& maban, long long soTienNhap) {
    dichvumuccoc dichvu;
    return dichvu.chotcoc(madatban, maban, soTienNhap);
}
QString GiaoDienDataService::lastdataerror() {
    return TextFileManager::lastErrorMessage();
}
std::string GiaoDienDataService::utf8(const QString &value) {
    const QByteArray bytes = value.toUtf8();
    return std::string(bytes.constData(), static_cast<size_t>(bytes.size()));
}
QString GiaoDienDataService::value(const Row &row, size_t index) {
    return index < row.size() ? QString::fromUtf8(row[index].c_str()) : QString();
}
bool GiaoDienDataService::activebooking(const QString &status) {
    return status == QStringLiteral("Chờ đến") || status == QStringLiteral("Cho den") || status == QStringLiteral("Đã đặt") ||
           status == QStringLiteral("Đã nhận bàn") || status == QStringLiteral("Da dat") || status == QStringLiteral("Da nhan ban");
}
QString GiaoDienDataService::employeeid(const QString &username) {
    const QString normalizedUsername = username.trimmed();
    if (normalizedUsername.isEmpty()) { return {}; }
    TaiKhoanService service;
    const TaiKhoan* account = service.timtheotendangnhap(utf8(normalizedUsername));
    if (!account) { return {}; }
    const QString status = QString::fromUtf8(account->gettrangthai().c_str()).trimmed();
    const bool isActive = status.compare(QStringLiteral("Hoạt động"), Qt::CaseInsensitive) == 0 ||
                          status.compare(QStringLiteral("HoatDong"), Qt::CaseInsensitive) == 0 ||
                          status.compare(QStringLiteral("Đang hoạt động"), Qt::CaseInsensitive) == 0 ||
                          status.compare(QStringLiteral("Dang hoat dong"), Qt::CaseInsensitive) == 0 ||
                          status.compare(QStringLiteral("Active"), Qt::CaseInsensitive) == 0;
    if (!isActive) { return {}; }
    return QString::fromUtf8(account->getmanv().c_str()).trimmed();
}
QString GiaoDienDataService::customername(const QString &id) {
    KhachHangService service;
    const KhachHang* customer = service.timkhachhang(id.toStdString());
    return customer ? QString::fromUtf8(customer->gethoten().c_str()) : QStringLiteral("(Khách hàng không tồn tại)");
}
QString GiaoDienDataService::tablename(const QString &id) {
    BanService service;
    const Ban* table = service.timban(id.toStdString());
    return table ? QString::fromUtf8(table->gettenban().c_str()) : QStringLiteral("Chưa gán bàn");
}
QString GiaoDienDataService::areaname(const QString &id) {
    KhuVucService service;
    const KhuVuc* area = service.timtheoma(id.toStdString());
    return area ? QString::fromUtf8(area->gettenkhuvuc().c_str()) : QStringLiteral("Chưa phân khu");
}
QString GiaoDienDataService::datetoday() {
    return QDate::currentDate().toString("yyyy-MM-dd");
}