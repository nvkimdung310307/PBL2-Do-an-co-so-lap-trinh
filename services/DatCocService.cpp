#include "DatCocService.h"
#include "data/TextFileManager.h"
#include "DatBanService.h"
#include "BanService.h"
#include "data/GiaoDienDataService.h"
#include <algorithm>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <unordered_map>
#include <unordered_set>

namespace{
using Rows = std::vector<TextFileManager::Row>;
bool laTrangThaiDatCochople(const std::string& trangThai){
    return trangThai == "Da dat coc" || trangThai == "Đã đặt cọc" || trangThai == "Da hoan coc" || trangThai == "Đã hoàn cọc" || trangThai == "Mat coc" || trangThai == "Mất cọc";
}
bool ngayISOhople(const std::string& ngay){
    if (ngay.size() != 10 || ngay[4] != '-' || ngay[7] != '-') return false;
    for (size_t i = 0; i < ngay.size(); ++i){
        if (i == 4 || i == 7) continue;
        if (ngay[i] < '0' || ngay[i] > '9') return false;
    }
    const int nam = std::stoi(ngay.substr(0, 4));
    const int thang = std::stoi(ngay.substr(5, 2));
    const int ngayTrongThang = std::stoi(ngay.substr(8, 2));
    if (nam < 1900 || thang < 1 || thang > 12) return false;
    static const int soNgay[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int toiDa = soNgay[thang - 1];
    const bool namNhuan = nam % 400 == 0 || (nam % 4 == 0 && nam % 100 != 0);
    if (thang == 2 && namNhuan) toiDa = 29;
    return ngayTrongThang >= 1 && ngayTrongThang <= toiDa;
}
bool docDanhSach(std::vector<DatCoc>& danhSach){
    Rows rows;
    if (!TextFileManager::read("DatCoc.txt", rows)) return false;
    danhSach.clear();
    for (const auto& row : rows){
        if (row.size() < 5) return false;
        try{
            DatCoc item(row[0], row[1], std::stoll(row[2]), row[3], row[4]);
            if (!item.hople()) return false;
            danhSach.push_back(item);
        }catch (...) { return false; }
    }
    return true;
}
}

bool DatCocService::napdanhsachtext() const{
    return docDanhSach(danhsachdatcoc);
}
bool DatCocService::ghidanhsachtext() const{
    Rows rows;
    for (const DatCoc& item : danhsachdatcoc){
        rows.push_back({item.getmadatcoc(), item.getmadatban(), std::to_string(item.getsotien()), item.getngaydatcoc(), item.gettrangthai()});
    }return TextFileManager::write("DatCoc.txt", rows);
}
bool DatCocService::dulieudatcochople(const DatCoc& datCoc) const{
    if (!datCoc.hople() || datCoc.getsotien() <= 0 ||!laTrangThaiDatCochople(datCoc.gettrangthai()) || !ngayISOhople(datCoc.getngaydatcoc()))
        return false;
    DatBanService datBanService;
    return datBanService.timdatban(datCoc.getmadatban()) != nullptr;
}
bool DatCocService::themdatcoc(const DatCoc& datCoc){
    if (!napdanhsachtext()) return false;
    DatCoc moi = datCoc;
    if (moi.getmadatcoc().empty()) moi.setmadatcoc(taomadatcoc());
    if (!dulieudatcochople(moi)) return false;
    for (const DatCoc& item : danhsachdatcoc){
        if (item.getmadatcoc() == moi.getmadatcoc() || item.getmadatban() == moi.getmadatban())
            return false;
    }
    danhsachdatcoc.push_back(moi);
    if (ghidanhsachtext()) return true;
    danhsachdatcoc.pop_back();
    return false;
}

long long DatCocService::mucCocMacDinh() const { return 50000; }

bool DatCocService::xacnhanthucoc(const std::string& maDatBan){
    if (!napdanhsachtext()) return false;
    for (const auto& item : danhsachdatcoc)
        if (item.getmadatban() == maDatBan) return false;
    GiaoDienDataService::Rows snapshots;
    if (!GiaoDienDataService::laymuccocdatban(snapshots)) return false;
    long long amount = 0;
    for (const auto& row : snapshots) if (row.size() >= 3 && row[0] == maDatBan) {
        try { amount = std::stoll(row[2]); } catch (...) { return false; }
    }
    if (amount <= 0) return false;
    DatBanService bookingService;
    const DatBan* booking = bookingService.timdatban(maDatBan);
    if (!booking || (booking->gettrangthai() != "Chờ cọc" && booking->gettrangthai() != "Cho coc")) return false;
    const std::time_t now = std::time(nullptr);
    const std::tm* local = std::localtime(&now);
    if (!local) return false;
    std::ostringstream date; date << std::put_time(local, "%Y-%m-%d");
    DatCoc deposit(taomadatcoc(), maDatBan, amount, date.str(), DatCoc::dadatcoc);
    if (!themdatcoc(deposit)) return false;
    if (!GiaoDienDataService::chotmuccocchodatban(maDatBan,
            booking->getmaban(), amount)) {
        // Không xóa giao dịch đã ghi nếu snapshot không cập nhật được.
        return false;
    }
    return bookingService.xacnhanthucoc(maDatBan);
}
bool DatCocService::hoancoc(const std::string& maDatBan){
    if (!napdanhsachtext()) return false;
    auto it = std::find_if(danhsachdatcoc.begin(), danhsachdatcoc.end(),
        [&](const DatCoc& item){ return item.getmadatban() == maDatBan; });
    if (it == danhsachdatcoc.end()) return true;
    if (it->gettrangthai() == DatCoc::dahoancoc) return true;
    if (it->gettrangthai() != DatCoc::dadatcoc) return false;
    const std::string old = it->gettrangthai();
    it->settrangthai(DatCoc::dahoancoc);
    if (ghidanhsachtext()) return true;
    it->settrangthai(old);
    return false;
}
bool DatCocService::capnhattrangthai(const std::string& madatcoc, const std::string& trangthaimoi){
    if (!napdanhsachtext() || !laTrangThaiDatCochople(trangthaimoi)) return false;
    auto it = std::find_if(danhsachdatcoc.begin(), danhsachdatcoc.end(), [&](const DatCoc& item) { return item.getmadatcoc() == madatcoc; });
    if (it == danhsachdatcoc.end()) return false;
    const std::string trangThaiCu = it->gettrangthai();
    it->settrangthai(trangthaimoi);
    if (it->hople() && ghidanhsachtext()) return true;
    it->settrangthai(trangThaiCu);
    return false;
}
bool DatCocService::danhdaumatcoctheoban(const std::string& maDatBan){
    if (!napdanhsachtext()) return false;
    auto it = std::find_if(danhsachdatcoc.begin(), danhsachdatcoc.end(), [&](const DatCoc& item) { return item.getmadatban() == maDatBan; });
    if (it == danhsachdatcoc.end()) return true;
    if (it->gettrangthai() == DatCoc::matcoc) return true;
    if (it->gettrangthai() != DatCoc::dadatcoc) return false;
    const std::string trangThaiCu = it->gettrangthai();
    it->settrangthai(DatCoc::matcoc);
    if (ghidanhsachtext()) return true;
    it->settrangthai(trangThaiCu);
    return false;
}
const DatCoc* DatCocService::timtheodatban(const std::string& maDatBan) const{
    if (!napdanhsachtext()) return nullptr;
    auto it = std::find_if(danhsachdatcoc.begin(), danhsachdatcoc.end(), [&](const DatCoc& item) { return item.getmadatban() == maDatBan; });
    return it == danhsachdatcoc.end() ? nullptr : &*it;
}
const std::vector<DatCoc>& DatCocService::getdanhsachdatcoc() const{
    if (!napdanhsachtext()) danhsachdatcoc.clear();
    return danhsachdatcoc;
}
std::string DatCocService::taomadatcoc(int doDai) const{
    if (doDai < 1) doDai = 6;
    int soLonNhat = 0;
    for (const DatCoc& item : getdanhsachdatcoc()){
        const std::string& ma = item.getmadatcoc();
        if (ma.rfind("DC", 0) != 0) continue;
        try { soLonNhat = std::max(soLonNhat, std::stoi(ma.substr(2))); }
        catch (...) {}
    }
    std::ostringstream out;
    out << "DC" << std::setw(doDai) << std::setfill('0') << soLonNhat + 1;
    return out.str();
}
std::vector<DatCocChoThuInfo> DatCocService::getdanhsachchothutiencoc() const{
    GiaoDienDataService::Rows snapshots;
    if (!GiaoDienDataService::laymuccocdatban(snapshots)) return {};
    std::unordered_map<std::string, long long> amountByBooking;
    for (const auto& row : snapshots) {
        if (row.size() < 3) continue;
        try {
            amountByBooking[row[0]] = std::stoll(row[2]);
        } catch (...) { }
    }
    DatBanService bookingService;
    BanService tableService;
    const auto& bookings = bookingService.getdanhsachdatban();
    const auto& deposits = getdanhsachdatcoc();
    std::unordered_set<std::string> bookingsWithDeposit;
    bookingsWithDeposit.reserve(deposits.size());
    for (const auto& deposit : deposits) {
        bookingsWithDeposit.insert(deposit.getmadatban());
    }
    std::vector<DatCocChoThuInfo> result;
    result.reserve(bookings.size());
    for (const auto& booking : bookings) {
        const std::string status = booking.gettrangthai();
        if (status == "Đã hủy" || status == "Da huy" || status == "Không đến" || status == "Khong den" || status == "Hoàn thành") {
            continue;
        }
        if (bookingsWithDeposit.find(booking.getmadatban()) != bookingsWithDeposit.end()) continue;
        const Ban* table = tableService.timban(booking.getmaban());
        if (!table) continue;
        const auto amount = amountByBooking.find(booking.getmadatban());
        if (amount == amountByBooking.end() || amount->second <= 0) continue;
        result.push_back({booking.getmadatban(), booking.getmakh(), booking.getmaban(), table->getmakhuvuc(), booking.getngaydat(), booking.getgiodat(), amount->second });
    }
    return result;
}