#include "DatBanService.h"
#include "data/TextFileManager.h"
#include "BanService.h"
#include "KhachHangService.h"
#include "NhanVienService.h"
#include "DatCocService.h"
#include "BodieuphoiBan.h"
#include "ChienLuocChonBan.h"
#include "../taikhoan/PhanQuyen.h"
#include <algorithm>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace{
using Rows = std::vector<TextFileManager::Row>;
const int THOI_LUONG_GIU_BAN_TRUOC_GIO_DEN = 60;
const int SO_PHUT_CHO_KHACH_DEN = 10;
std::string ngayhientai(){
    const std::time_t now = std::time(nullptr);
    const std::tm* local = std::localtime(&now);
    if (!local) return "";
    std::ostringstream out;
    out << std::put_time(local, "%Y-%m-%d");
    return out.str();
}
int phuttrongngay(const std::string& gio){
    if (gio.size() != 5 && gio.size() != 8) return -1;
    if (gio[2] != ':' || (gio.size() == 8 && gio[5] != ':')) return -1;
    auto laChuSo = [](char c) { return c >= '0' && c <= '9'; };
    if (!laChuSo(gio[0]) || !laChuSo(gio[1]) || !laChuSo(gio[3]) || !laChuSo(gio[4])) return -1;
    if (gio.size() == 8 && (!laChuSo(gio[6]) || !laChuSo(gio[7]))) return -1;
    const int hour = (gio[0] - '0') * 10 + (gio[1] - '0');
    const int minute = (gio[3] - '0') * 10 + (gio[4] - '0');
    if (hour > 23 || minute > 59) return -1;
    if (gio.size() == 8) {
        const int second = (gio[6] - '0') * 10 + (gio[7] - '0');
        if (second > 59) return -1;
    }
    return hour * 60 + minute;
}
bool ngayioshople(const std::string& date){
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') return false;
    for (size_t i = 0; i < date.size(); ++i) {
        if (i == 4 || i == 7) continue;
        if (date[i] < '0' || date[i] > '9') return false;
    }
    const int year = std::stoi(date.substr(0, 4));
    const int month = std::stoi(date.substr(5, 2));
    const int day = std::stoi(date.substr(8, 2));
    if (year < 1900 || month < 1 || month > 12) return false;
    static const int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    int maxDay = daysInMonth[month - 1];
    const bool leap = (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
    if (month == 2 && leap) maxDay = 29;
    return day >= 1 && day <= maxDay;
}
int phuthople(){
    const std::time_t now = std::time(nullptr);
    const std::tm* local = std::localtime(&now);
    if (!local) return -1;
    return local->tm_hour * 60 + local->tm_min;
}
bool trangthaiketthuc(const std::string& status){
    return status == "Đã hủy" || status == "Da huy" || status == "Không đến" || status == "Khong den" || status == "Hoàn thành" || status == "Hoan thanh";
}
bool trangthaidangdat(const std::string& status){
    return status == "Chờ đến" || status == "Cho den" || status == "Đã đặt" || status == "Da dat" || status == "Đã nhận bàn" || status == "Da nhan ban";
}
bool trangthaidanhan(const std::string& status){
    return status == "Đã nhận bàn" || status == "Da nhan ban";
}
bool docdanhsachdatban(std::vector<DatBan>& danhsach){
    Rows rows;
    if (!TextFileManager::read("DatBan.txt", rows)) return false;
    danhsach.clear();
    for (const auto& row : rows){
        if (row.size() < 9) return false;
        try{
            danhsach.emplace_back( row[0], row[1], row[2], row[3], row[4], row[5], std::stoi(row[6]), row[7], row[8], row.size() > 9 ? row[9] : std::string(), row.size() > 10 ? row[10] : std::string());
        }catch (...) { return false; }
    }
    return true;
}
bool ghidanhsachdatban(const std::vector<DatBan>& danhsach){
    Rows rows;
    for (const DatBan& item : danhsach){
        rows.push_back({ item.getmadatban(), item.getmakh(), item.getmaban(), item.getmanv(), item.getngaydat(), item.getgiodat(),std::to_string(item.getsonguoi()), item.gettrangthai(), item.getghichu(), item.getngaytao(), item.getgiotao()
        });
    }
    return TextFileManager::write("DatBan.txt", rows);
}
bool kiemtrathamchieu(const DatBan& datBan){
    KhachHangService khachhangservice;
    BanService banservice;
    if (!khachhangservice.timkhachhang(datBan.getmakh()))
        return false;
    const Ban* ban = banservice.timban(datBan.getmaban());
    if (!ban || datBan.getsonguoi() > ban->getsocho())
        return false;
    if (ban->gettrangthai() == "Bảo trì" || ban->gettrangthai() == "Bao tri")
        return false;
    if (!datBan.getmanv().empty()){
        NhanVienService nhanVienService;
        if (!nhanVienService.timtheoma(datBan.getmanv()))
            return false;
    }
    return true;
}
bool khunggiobitrung(int gioA, int gioB){
    if (gioA < 0 || gioB < 0) return true;
    const int batDauA = gioA - THOI_LUONG_GIU_BAN_TRUOC_GIO_DEN;
    const int ketThucA = gioA + SO_PHUT_CHO_KHACH_DEN;
    const int batDauB = gioB - THOI_LUONG_GIU_BAN_TRUOC_GIO_DEN;
    const int ketThucB = gioB + SO_PHUT_CHO_KHACH_DEN;
    return batDauA < ketThucB && batDauB < ketThucA;
}
bool kiemtrangayhople(const DatBan& datBan){
    const std::string& date = datBan.getngaydat();
    if (!ngayioshople(date)) return false;
    const int requestedMinute = phuttrongngay(datBan.getgiodat());
    if (requestedMinute < 0) return false;
    const std::string today = ngayhientai();
    if (today.empty() || date < today) return false;
    if (date == today && requestedMinute < phuthople())
        return false;
    return true;
}
bool colichtrung(const std::vector<DatBan>& danhsach, const DatBan& datBan, const std::string& boquama = ""){
    const int requestedMinute = phuttrongngay(datBan.getgiodat());
    for (const DatBan& other : danhsach){
        if (other.getmadatban() == boquama || other.getmaban() != datBan.getmaban() ||other.getngaydat() != datBan.getngaydat() || trangthaiketthuc(other.gettrangthai()))
            continue;
        if (trangthaidanhan(other.gettrangthai()))
            return true;
        if (khunggiobitrung(requestedMinute, phuttrongngay(other.getgiodat())))
            return true;
    }
    return false;
}
bool capnhattrangthaibantheolich(const std::vector<DatBan>& danhsach){
    const std::string today = ngayhientai();
    const int nowMinute = phuthople();
    if (today.empty() || nowMinute < 0) return false;
    BanService banService;
    const auto tables = banService.getdanhsachban();
    for (const Ban& table : tables){
        if (table.gettrangthai() == "Bảo trì" || table.gettrangthai() == "Bao tri")
            continue;
        bool hasReceived = false;
        bool hasReserved = false;
        for (const DatBan& booking : danhsach){
            if (booking.getmaban() != table.getmaban() || booking.getngaydat() != today || trangthaiketthuc(booking.gettrangthai()))
                continue;
            if (trangthaidanhan(booking.gettrangthai())){
                hasReceived = true;
                break;
            }
            const int arrival = phuttrongngay(booking.getgiodat());
            if (arrival >= 0 && nowMinute >= arrival - THOI_LUONG_GIU_BAN_TRUOC_GIO_DEN && nowMinute <= arrival + SO_PHUT_CHO_KHACH_DEN)
                hasReserved = true;
        }
        const std::string nextStatus = hasReceived ? "Đang sử dụng" : (hasReserved ? "Đã đặt" : "Trống");
        if (table.gettrangthai() != nextStatus && !banService.capnhattrangthai(table.getmaban(), nextStatus))
            return false;
    }
    return true;
}
bool luuVaDongBo(std::vector<DatBan>& danhsach){
    if (!ghidanhsachdatban(danhsach)) return false;
    return capnhattrangthaibantheolich(danhsach);
}
}

bool DatBanService::napdanhsachtext() const{
    return docdanhsachdatban(danhsachdatban);
}
bool DatBanService::ghidanhsachtext() const{
    return ghidanhsachdatban(danhsachdatban);
}
bool DatBanService::themdatban(const DatBan& datBan){
    if (!PhanQuyen::coquyennghiepvu(QStringLiteral("DAT_BAN")))
        return false;
    if (!datBan.hople() || !kiemtrangayhople(datBan) ||
        !kiemtrathamchieu(datBan))
        return false;
    std::vector<DatBan> danhsach;
    if (!docdanhsachdatban(danhsach)) return false;
    const bool daTonTai = std::any_of(danhsach.begin(), danhsach.end(), [&](const DatBan& item) {
            return item.getmadatban() == datBan.getmadatban();
        });
    if (daTonTai || colichtrung(danhsach, datBan)) return false;
    DatBan item = datBan;
    if (item.gettrangthai().empty()) item.settrangthai("Chờ cọc");
    const std::string& status = item.gettrangthai();
    if (status != "Chờ cọc" && status != "Cho coc" && status != "Chờ đến" && status != "Cho den" && status != "Đã đặt" && status != "Da dat" && status != "Đã nhận bàn" && status != "Da nhan ban")
        return false;
    if (item.getngaytao().empty() || item.getgiotao().empty()){
        const std::time_t now = std::time(nullptr);
        const std::tm* local = std::localtime(&now);
        if (!local) return false;
        std::ostringstream date, time;
        date << std::put_time(local, "%Y-%m-%d");
        time << std::put_time(local, "%H:%M");
        item.setngaytao(date.str());
        item.setgiotao(time.str());
    }
    danhsach.push_back(item);
    if (!luuVaDongBo(danhsach)) return false;
    return true;
}

bool DatBanService::xacnhanthucoc(const std::string& madatban){
    if (!PhanQuyen::coquyennghiepvu(QStringLiteral("DAT_BAN"))) return false;
    std::vector<DatBan> ds;
    if (!docdanhsachdatban(ds)) return false;
    auto it = std::find_if(ds.begin(), ds.end(), [&](const DatBan& x){ return x.getmadatban() == madatban; });
    if (it == ds.end() || (it->gettrangthai() != "Chờ cọc" && it->gettrangthai() != "Cho coc")) return false;
    it->settrangthai("Chờ đến");
    return luuVaDongBo(ds);
}
bool DatBanService::huydatban(const std::string& madatban){
    if (!PhanQuyen::coquyennghiepvu(QStringLiteral("DAT_BAN")))
        return false;
    std::vector<DatBan> danhsach;
    if (!docdanhsachdatban(danhsach)) return false;
    auto it = std::find_if(danhsach.begin(), danhsach.end(), [&](const DatBan& item) {
            return item.getmadatban() == madatban;
        });
    if (it == danhsach.end() || trangthaiketthuc(it->gettrangthai()) || trangthaidanhan(it->gettrangthai()))
        return false;
    it->settrangthai("Đã hủy");
    if (!luuVaDongBo(danhsach)) return false;
    // Hoàn cọc nếu thời điểm hủy cách giờ khách đến ít nhất 48 giờ.
    std::tm arrival = {};
    std::istringstream input(it->getngaydat() + " " + it->getgiodat());
    input >> std::get_time(&arrival, "%Y-%m-%d %H:%M");
    arrival.tm_isdst = -1;
    const std::time_t arrivalAt = input.fail() ? static_cast<std::time_t>(-1) : std::mktime(&arrival);
    const std::time_t nowAt = std::time(nullptr);
    if (arrivalAt != static_cast<std::time_t>(-1) &&
        std::difftime(arrivalAt, nowAt) >= 48 * 60 * 60) {
        if (!DatCocService().hoancoc(madatban)) return false;
    } else {
        if (!DatCocService().danhdaumatcoctheoban(madatban)) return false;
    }
    return true;
}
bool DatBanService::xacnhankhachden(const std::string& madatban){
    if (!PhanQuyen::coquyennghiepvu(QStringLiteral("DAT_BAN")))
        return false;
    std::vector<DatBan> danhsach;
    if (!docdanhsachdatban(danhsach)) return false;
    auto it = std::find_if(danhsach.begin(), danhsach.end(), [&](const DatBan& item) {
            return item.getmadatban() == madatban;
        });
    if (it == danhsach.end() || trangthaiketthuc(it->gettrangthai()) || it->getngaydat() != ngayhientai())
        return false;
    const int arrival = phuttrongngay(it->getgiodat());
    const int now = phuthople();
    if (arrival < 0 || now < 0) return false;
    if (now > arrival + SO_PHUT_CHO_KHACH_DEN){
        it->settrangthai("Không đến");
        if (!luuVaDongBo(danhsach)) return false;
        DatCocService().danhdaumatcoctheoban(madatban);
        return false;
    }
    if (now < arrival - 10) return false;
    it->settrangthai("Đã nhận bàn");
    if (!luuVaDongBo(danhsach)) return false;
    return true;
}
bool DatBanService::hoanthanhdatban(const std::string& madatban){
    if (!PhanQuyen::coquyennghiepvu(QStringLiteral("DAT_BAN")))
        return false;
    std::vector<DatBan> danhsach;
    if (!docdanhsachdatban(danhsach)) return false;
    auto it = std::find_if(danhsach.begin(), danhsach.end(), [&](const DatBan& item) {
            return item.getmadatban() == madatban;
        });
    if (it == danhsach.end() || !trangthaidanhan(it->gettrangthai()))
        return false;
    it->settrangthai("Hoàn thành");
    if (!luuVaDongBo(danhsach)) return false;
    return true;
}
bool DatBanService::capnhattrangthaitheothoigian(){
    std::vector<DatBan> danhsach;
    if (!docdanhsachdatban(danhsach)) return false;
    const std::string today = ngayhientai();
    const int now = phuthople();
    if (today.empty() || now < 0) return false;
    bool changed = false;
    std::vector<std::string> cacPhieuKhongDen;
    for (DatBan& booking : danhsach){
        if (trangthaiketthuc(booking.gettrangthai()) || trangthaidanhan(booking.gettrangthai()))
            continue;
        if (booking.gettrangthai() == "Chờ cọc" || booking.gettrangthai() == "Cho coc") {
            std::tm created = {};
            std::istringstream input(booking.getngaytao() + " " + booking.getgiotao());
            input >> std::get_time(&created, "%Y-%m-%d %H:%M");
            if (!input.fail()) {
                created.tm_isdst = -1;
                const std::time_t createdAt = std::mktime(&created);
                const std::time_t currentAt = std::time(nullptr);
                if (createdAt != static_cast<std::time_t>(-1) &&
                    std::difftime(currentAt, createdAt) >= 30 * 60) {
                    booking.settrangthai("Đã hủy");
                    changed = true;
                }
            }
            continue;
        }
        if (booking.getngaydat() < today){ 
            booking.settrangthai("Không đến");
            cacPhieuKhongDen.push_back(booking.getmadatban());
            changed = true;
            continue;
        }
        if (booking.getngaydat() != today) continue;
        const int arrival = phuttrongngay(booking.getgiodat());
        if (arrival < 0) continue;
        if (now > arrival + SO_PHUT_CHO_KHACH_DEN){
            booking.settrangthai("Không đến");
            cacPhieuKhongDen.push_back(booking.getmadatban());
            changed = true;
        }else if (now >= arrival - THOI_LUONG_GIU_BAN_TRUOC_GIO_DEN && booking.gettrangthai() != "Đã đặt"){
            booking.settrangthai("Đã đặt");
            changed = true;
        }else if (now < arrival - THOI_LUONG_GIU_BAN_TRUOC_GIO_DEN && booking.gettrangthai() != "Chờ đến"){
            booking.settrangthai("Chờ đến");
            changed = true;
        }
    }
    if (changed && !ghidanhsachdatban(danhsach)) return false;
    DatCocService datCocService;
    for (const std::string& madatban : cacPhieuKhongDen)
        if (!datCocService.danhdaumatcoctheoban(madatban)) return false;
    return capnhattrangthaibantheolich(danhsach);
}
bool DatBanService::chuyenbantext(const std::string& madatban, const std::string& mabanmoi){
    if (!PhanQuyen::coquyennghiepvu(QStringLiteral("DAT_BAN")))
        return false;
    std::vector<DatBan> danhsach;
    if (!docdanhsachdatban(danhsach)) return false;
    auto it = std::find_if(danhsach.begin(), danhsach.end(), [&](const DatBan& item) {
            return item.getmadatban() == madatban;
        });
    if (it == danhsach.end() || trangthaiketthuc(it->gettrangthai()))
        return false;
    BanService banService;
    const Ban* banMoi = banService.timban(mabanmoi);
    if (!banMoi || banMoi->getsocho() < it->getsonguoi() || banMoi->gettrangthai() == "Bảo trì" ||  banMoi->gettrangthai() == "Bao tri" ||
        (mabanmoi != it->getmaban() && (banMoi->gettrangthai() == "Đang sử dụng" || banMoi->gettrangthai() == "Dang su dung")))
        return false;
    DatBan changed = *it;
    changed.setmaban(mabanmoi);
    if (colichtrung(danhsach, changed, madatban)) return false;
    it->setmaban(mabanmoi);
    return luuVaDongBo(danhsach);
}
const DatBan* DatBanService::timdatban(const std::string& madatban) const{
    if (!napdanhsachtext()) return nullptr;
    auto it = std::find_if(danhsachdatban.begin(), danhsachdatban.end(),[&](const DatBan& item) { return item.getmadatban() == madatban; });
    return it == danhsachdatban.end() ? nullptr : &*it;
}
const std::vector<DatBan>& DatBanService::getdanhsachdatban() const{
    if (!napdanhsachtext()) danhsachdatban.clear();
    return danhsachdatban;
}
std::string DatBanService::taomadatban(int dodai) const{
    if (dodai < 1) dodai = 6;
    int solonnhat = 0;
    for (const DatBan& item : getdanhsachdatban()){
        const std::string& id = item.getmadatban();
        if (id.rfind("DB", 0) != 0) continue;
        try{
            solonnhat = std::max(solonnhat, std::stoi(id.substr(2)));
        }catch (...) {}
    }
    std::string number = std::to_string(solonnhat + 1);
    if (static_cast<int>(number.size()) < dodai)
        number.insert(0, dodai - number.size(), '0');
    return "DB" + number;
}
std::vector<Ban> DatBanService::laydanhsachbankhongtrunglich() {
    BanService banservice;
    std::vector<Ban> tatcaban = banservice.getdanhsachban();
    std::vector<Ban> danhsachbantrong;
    for (const auto& ban : tatcaban) {
        if (ban.gettrangthai() != "Bảo trì" && ban.gettrangthai() != "Bao tri" && 
            ban.gettrangthai() != "Đang sử dụng" && ban.gettrangthai() != "Dang su dung") {
            danhsachbantrong.push_back(ban);
        }
    }
    return danhsachbantrong;
}
void DatBanService::xulygoiban(int sokhach) {
    std::vector<Ban> danhsachbantrong = laydanhsachbankhongtrunglich(); 
    BoDieuPhoiBan dieuphoi;
    ChienLuocTietKiemCho chienluoctk; 
    dieuphoi.thietlapchienluoc(&chienluoctk);

    std::vector<Ban> ketqua = dieuphoi.laydanhsachbangoi(danhsachbantrong, sokhach);
}