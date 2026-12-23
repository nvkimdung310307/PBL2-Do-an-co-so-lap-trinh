#include "KhachHangService.h"
#include "data/TextFileManager.h"
#include "../taikhoan/PhanQuyen.h"
#include <algorithm>
#include <iostream>

namespace{
using Rows = std::vector<TextFileManager::Row>;
bool docKhachHang(std::vector<KhachHang>& danhSach){
    Rows rows;
    if (!TextFileManager::read("KhachHang.txt", rows)) return false;
    danhSach.clear();
    for (const auto& row : rows){
        if (row.size() < 3) return false;
        danhSach.emplace_back(row[0], row[1], row[2]);
    }
    return true;
}
bool ghiKhachHang(const std::vector<KhachHang>& danhSach){
    Rows rows;
    for (const KhachHang& khachHang : danhSach){
        rows.push_back({ khachHang.getmakh(), khachHang.gethoten(), khachHang.getsodienthoai() });
    }
    return TextFileManager::write("KhachHang.txt", rows);
}
bool sodienthoaidatontai(const std::vector<KhachHang>& danhSach, const std::string& sodienthoai, const std::string& boQuaMa = ""){
    if (sodienthoai.empty()) return false;
    return std::any_of(danhSach.begin(), danhSach.end(),[&](const KhachHang& item) {
            return item.getmakh() != boQuaMa && item.getsodienthoai() == sodienthoai;
        });
}
}

bool KhachHangService::napdanhsachtext() const{
    return docKhachHang(danhsachkhachhang);
}
bool KhachHangService::ghidanhsachtext() const{
    return ghiKhachHang(danhsachkhachhang);
}
bool KhachHangService::themkhachhang(const KhachHang& khachHang){
    loicuoicung.clear();
    if (!PhanQuyen::coquyennghiepvu(QStringLiteral("KHACH_HANG")) && !PhanQuyen::coquyennghiepvu(QStringLiteral("DAT_BAN"))){
        loicuoicung = QStringLiteral("Bạn không có quyền thêm khách hàng.");
        return false;
    }
    if (!khachHang.hople()){
        loicuoicung = QStringLiteral("Vui lòng nhập đầy đủ mã, họ tên và số điện thoại.");
        return false;
    }
    if (!napdanhsachtext()){
        loicuoicung = TextFileManager::lastErrorMessage();
        return false;
    }
    const bool trungma = std::any_of( danhsachkhachhang.begin(), danhsachkhachhang.end(), [&](const KhachHang& item) {
        return item.getmakh() == khachHang.getmakh();
    });
    if (trungma){
        loicuoicung = QStringLiteral("Mã khách hàng đã tồn tại.");
        return false;
    }
    if (sodienthoaidatontai(danhsachkhachhang, khachHang.getsodienthoai())){
        loicuoicung = QStringLiteral("Số điện thoại đã được sử dụng.");
        return false;
    }
    danhsachkhachhang.push_back(khachHang);
    if (!ghidanhsachtext()){
        loicuoicung = TextFileManager::lastErrorMessage();
        return false;
    }
    return true;
}
bool KhachHangService::suakhachhang(const std::string& makh, const KhachHang& khachHangMoi){
    loicuoicung.clear();
    if (!PhanQuyen::coquyennghiepvu(QStringLiteral("KHACH_HANG")) && !PhanQuyen::coquyennghiepvu(QStringLiteral("DAT_BAN"))) {
        loicuoicung = QStringLiteral("Bạn không có quyền cập nhật khách hàng.");
        return false;
    }
    if (!khachHangMoi.hople()){
        loicuoicung = QStringLiteral("Thông tin khách hàng không hợp lệ.");
        return false;
    }
    if (!napdanhsachtext()){
        loicuoicung = TextFileManager::lastErrorMessage();
        return false;
    }
    auto it = std::find_if( danhsachkhachhang.begin(), danhsachkhachhang.end(), [&](const KhachHang& item) { return item.getmakh() == makh; });
    if (it == danhsachkhachhang.end()){
        loicuoicung = QStringLiteral("Không tìm thấy khách hàng.");
        return false;
    }
    if (sodienthoaidatontai(danhsachkhachhang, khachHangMoi.getsodienthoai(), makh)){
        loicuoicung = QStringLiteral("Số điện thoại đã thuộc khách hàng khác.");
        return false;
    }
    *it = KhachHang(makh, khachHangMoi.gethoten(), khachHangMoi.getsodienthoai());
    if (!ghidanhsachtext()){
        loicuoicung = TextFileManager::lastErrorMessage();
        return false;
    }
    return true;
}
const KhachHang* KhachHangService::timkhachhang( const std::string& makh) const{
    if (!napdanhsachtext()) return nullptr;
    auto it = std::find_if( danhsachkhachhang.begin(), danhsachkhachhang.end(), [&](const KhachHang& item) { return item.getmakh() == makh; });
    return it == danhsachkhachhang.end() ? nullptr : &*it;
}
const KhachHang* KhachHangService::timtheosodienthoai( const std::string& sodienthoai) const{
    if (!napdanhsachtext()) return nullptr;
    auto it = std::find_if( danhsachkhachhang.begin(), danhsachkhachhang.end(), [&](const KhachHang& item) {
            return item.getsodienthoai() == sodienthoai;
        });
    return it == danhsachkhachhang.end() ? nullptr : &*it;
}
const std::vector<KhachHang>&
KhachHangService::getdanhsachkhachhang() const{
    if (!napdanhsachtext()) danhsachkhachhang.clear();
    return danhsachkhachhang;
}
std::string KhachHangService::taomakhachhang(int dodai) const{
    if (dodai < 1) dodai = 6;
    int soLonNhat = 0;
    for (const KhachHang& khachHang : getdanhsachkhachhang()){
        const std::string& id = khachHang.getmakh();
        if (id.rfind("KH", 0) != 0) continue;
        try{
            soLonNhat = std::max(soLonNhat, std::stoi(id.substr(2)));
        }catch (...) {}
    }
    std::string number = std::to_string(soLonNhat + 1);
    if (static_cast<int>(number.size()) < dodai)
        number.insert(0, dodai - number.size(), '0');
    return "KH" + number;
}

