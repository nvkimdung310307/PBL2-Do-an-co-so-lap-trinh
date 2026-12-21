#include "BaoCaoService.h"
#include "DatBanService.h"
#include "DatCocService.h"
#include "data/GiaoDienDataService.h"
#include "KhachHangService.h"
#include <algorithm>

BaoCaoTongQuan BaoCaoService::thongke(const QDate& tungay, const QDate& denngay, const QString& tukhoa) const {
    BaoCaoTongQuan result;
    const QDate from = tungay.isValid() ? tungay : QDate(1900, 1, 1);
    const QDate to = denngay.isValid() ? denngay : QDate(9999, 12, 31);
    const QString term = tukhoa.trimmed();
    GiaoDienDataService::Rows settlements;
    if (GiaoDienDataService::laylichsuquyettoan(settlements)) {
        for (const auto& row : settlements) {
            if (row.size() < 6) continue;
            const QDate date = QDate::fromString(QString::fromStdString(row[5]).left(10), "yyyy-MM-dd");
            if (!date.isValid() || date < from || date > to) continue;
            bool ok = false;
            const qlonglong amount = QString::fromStdString(row[1]).toLongLong(&ok);
            if (ok) result.doanhThu += amount;
        }
    }
    for (const auto& deposit : DatCocService().getdanhsachdatcoc()) {
        const QDate date = QDate::fromString(QString::fromStdString(deposit.getngaydatcoc()), "yyyy-MM-dd");
        const QString state = QString::fromUtf8(deposit.gettrangthai().c_str());
        if (date >= from && date <= to && (state == "Da dat coc" || state == "Đã đặt cọc" || state == "Mat coc" || state == "Mất cọc"))
            result.tiencocdathu += deposit.getsotien();
    }
    const auto bookings = DatBanService().getdanhsachdatban();
    KhachHangService customers;
    for (auto it = bookings.rbegin(); it != bookings.rend(); ++it) {
        const auto& booking = *it;
        const QString dateText = QString::fromUtf8(booking.getngaydat().c_str());
        const QDate date = QDate::fromString(dateText, "yyyy-MM-dd");
        if (!date.isValid() || date < from || date > to) continue;
        const QString idkhach = QString::fromUtf8(booking.getmakh().c_str());
        const QString idban = QString::fromUtf8(booking.getmaban().c_str());
        const QString customerName = GiaoDienDataService::customername(idkhach);
        const KhachHang* customer = customers.timkhachhang(idkhach.toStdString());
        const QString sdt = customer ? QString::fromUtf8(customer->getsodienthoai().c_str()) : QStringLiteral("-");
        const QString ban = GiaoDienDataService::tablename(idban) + " (" + idban + ")";
        const QString thoigian = QString::fromUtf8(booking.getgiodat().c_str());
        const QString dem = QString::number(booking.getsonguoi());
        const QString trangthai = QString::fromUtf8(booking.gettrangthai().c_str());
        ++result.tongluotdat;
        if (!term.isEmpty()) {
            const QString haystack = QStringList{QString::fromUtf8(booking.getmadatban().c_str()),
                customerName, sdt, ban, dateText, thoigian, dem, trangthai}.join(' ');
            if (!haystack.contains(term, Qt::CaseInsensitive)) continue;
        }
        result.danhsach.push_back({QString::fromUtf8(booking.getmadatban().c_str()), customerName, sdt, ban, dateText, thoigian, dem, trangthai});
    }
    return result;
}
