#include "NhanVienService.h"
#include "../taikhoan/TaiKhoanService.h"
#include "../taikhoan/PhanQuyen.h"
#include "data/TextFileManager.h"
#include <algorithm>
#include <cmath>
#include <iostream>

namespace {
using Rows = std::vector<TextFileManager::Row>;
bool loadNhanVien(std::vector<NhanVien>& ds)
{
    Rows rows;
    if (!TextFileManager::read("NhanVien.txt", rows)) return false;
    ds.clear();
    for (const auto& r : rows) {
        if (r.size() < 9) return false;
        try {
            ds.emplace_back(r[0], r[1], r[2], r[3], r[4], r[5], r[6], std::stod(r[7]), r[8]);
        } catch (...) { return false; }
    }
    return true;
}
}

bool NhanVienService::napdanhsachtext() const { return loadNhanVien(danhsachnhanvien); }
bool NhanVienService::ghidanhsachtext() const{
    Rows rows;
    for (const auto& nv : danhsachnhanvien)
        rows.push_back({nv.getmanv(), nv.gethoten(), nv.getgioitinh(), nv.getngaysinh(), nv.getsodienthoai(), nv.getemail(), nv.getchucvu(), std::to_string(nv.getluong()), nv.gettrangthai()});
    return TextFileManager::write("NhanVien.txt", rows);
}
bool NhanVienService::themnhanvien(const NhanVien& nv){
    if (!PhanQuyen::coquyennghiepvu(QStringLiteral("QUAN_LY_DANH_MUC"))) return false;
    const NguoiDung& nguoiDung = nv;
    if (!nguoiDung.hople() || nv.getmanv().empty() || !std::isfinite(nv.getluong()) || nv.getluong() < 0) return false;
    if (!napdanhsachtext()) return false;
    if (std::any_of(danhsachnhanvien.begin(), danhsachnhanvien.end(), [&](const NhanVien& x) {
        return x.getmanv() == nv.getmanv() || (!nv.getsodienthoai().empty() && x.getsodienthoai() == nv.getsodienthoai());
    })) 
    return false;
    danhsachnhanvien.push_back(nv);
    return ghidanhsachtext();
}
bool NhanVienService::suanhanvien(const std::string& id, const NhanVien& moi){
    if (!PhanQuyen::coquyennghiepvu(QStringLiteral("QUAN_LY_DANH_MUC"))) return false;
    if (!moi.hople() || !std::isfinite(moi.getluong()) || moi.getluong() < 0 || !napdanhsachtext()) return false;
    auto it = std::find_if(danhsachnhanvien.begin(), danhsachnhanvien.end(), [&](const NhanVien& x) { return x.getmanv() == id; });
    if (it == danhsachnhanvien.end()) return false;
    if (std::any_of(danhsachnhanvien.begin(), danhsachnhanvien.end(), [&](const NhanVien& x) {
        return &x != &*it && !moi.getsodienthoai().empty() && x.getsodienthoai() == moi.getsodienthoai();
    })) return false;
    *it = NhanVien(id, moi.gethoten(), moi.getgioitinh(), moi.getngaysinh(), moi.getsodienthoai(), moi.getemail(), moi.getchucvu(), moi.getluong(), moi.gettrangthai());
    return ghidanhsachtext();
}
bool NhanVienService::xoanhanvien(const std::string& id){
    if (!PhanQuyen::coquyennghiepvu(QStringLiteral("QUAN_LY_DANH_MUC"))) return false;
    if (!napdanhsachtext()) return false;
    Rows accounts;
    if (!TextFileManager::read("TaiKhoan.txt", accounts)) return false;
    for (const auto& row : accounts) if (row.size() >= 5 && row[4] == id) return false;
    Rows bookings, invoices;
    if (!TextFileManager::read("DatBan.txt", bookings) || !TextFileManager::read("HoaDon.txt", invoices)) return false;
    for (const auto& row : bookings) if (row.size() >= 4 && row[3] == id) return false;
    for (const auto& row : invoices) if (row.size() >= 3 && row[2] == id) return false;
    auto oldSize = danhsachnhanvien.size();
    danhsachnhanvien.erase(std::remove_if(danhsachnhanvien.begin(), danhsachnhanvien.end(), [&](const NhanVien& x) { return x.getmanv() == id; }), danhsachnhanvien.end());
    return oldSize != danhsachnhanvien.size() && ghidanhsachtext();
}
bool NhanVienService::capnhattrangthai(const std::string& id, const std::string& status){
    if (!PhanQuyen::coquyennghiepvu(QStringLiteral("QUAN_LY_DANH_MUC"))) return false;
    if (status.empty() || !napdanhsachtext()) return false;
    auto it = std::find_if(danhsachnhanvien.begin(), danhsachnhanvien.end(), [&](const NhanVien& x) { return x.getmanv() == id; });
    if (it == danhsachnhanvien.end()) return false;
    it->settrangthai(status);
    return ghidanhsachtext();
}
const NhanVien* NhanVienService::timtheoma(const std::string& id) const{
    if (!napdanhsachtext()) return nullptr;
    auto it = std::find_if(danhsachnhanvien.begin(), danhsachnhanvien.end(), [&](const NhanVien& x) { return x.getmanv() == id; });
    return it == danhsachnhanvien.end() ? nullptr : &*it;
}
const NhanVien* NhanVienService::timtheosodienthoai(const std::string& sdt) const{
    if (!napdanhsachtext()) return nullptr;
    auto it = std::find_if(danhsachnhanvien.begin(), danhsachnhanvien.end(), [&](const NhanVien& x) { return x.getsodienthoai() == sdt; });
    return it == danhsachnhanvien.end() ? nullptr : &*it;
}
const std::vector<NhanVien>& NhanVienService::getdanhsachnhanvien() const{
    if (!napdanhsachtext()) danhsachnhanvien.clear();
    return danhsachnhanvien;
}
std::string NhanVienService::taomanhanvien(int doDai) const{
    if (doDai < 1) doDai = 3;
    int maxId = 0;
    for (const auto& nv : getdanhsachnhanvien()) {
        const std::string& id = nv.getmanv();
        if (id.rfind("NV", 0) != 0) continue;
        try {
            const int value = std::stoi(id.substr(2));
            if (value > maxId) maxId = value;
        } catch (...) {}
    }
    std::string number = std::to_string(maxId + 1);
    if (static_cast<int>(number.size()) < doDai) number.insert(0, doDai - number.size(), '0');
    return "NV" + number;
}
std::vector<NhanVienTaiKhoanInfo> NhanVienService::getdanhsachnhanviencotaikhoan() const{
    TaiKhoanService taiKhoanService;
    const auto& accounts = taiKhoanService.getdanhsachtaikhoan();
    const auto& employees = getdanhsachnhanvien();
    std::vector<NhanVienTaiKhoanInfo> result;
    result.reserve(accounts.size());
    for (const auto& account : accounts) {
        const std::string role = account.getvaitro();
        if (role != u8"Nhân viên" && role != "NhanVien") continue;
        const auto employee = std::find_if(
            employees.begin(), employees.end(), [&](const NhanVien& item) {
                return item.getmanv() == account.getmanv();
            });
        if (employee != employees.end()) {
            result.push_back({*employee, account});
        }
    }
    return result;
}
TaoNhanVienTaiKhoanResult NhanVienService::taoNhanVienVaTaiKhoan( const TaoNhanVienTaiKhoanRequest& request){
    TaiKhoanService taiKhoanService;
    if (taiKhoanService.timtheotendangnhap(request.tendangnhap)) {
        return {TaoNhanVienTaiKhoanStatus::TenDangNhapDaTonTai, {}};
    }
    const std::string maNV = taomanhanvien();
    const std::string maTK = taiKhoanService.taomataikhoan();
    if (maNV.empty() || maTK.empty()) {
        return {TaoNhanVienTaiKhoanStatus::KhongTaoDuocMa, {}};
    }
    NhanVien nhanVien(maNV, request.hoten, request.gioitinh, request.ngaysinh, request.sodienthoai, request.email, request.chucvu, request.luong, "Đang làm");
    if (!themnhanvien(nhanVien)) {
        return {TaoNhanVienTaiKhoanStatus::LoiNhanVien, {}};
    }
    TaiKhoan taiKhoan(maTK, request.tendangnhap, request.matkhau, "NhanVien", maNV, "Hoạt động");
    if (!taiKhoanService.themtaikhoan(taiKhoan)) {
        xoanhanvien(maNV);
        return {TaoNhanVienTaiKhoanStatus::LoiTaiKhoan, {}};
    }
    return {TaoNhanVienTaiKhoanStatus::ThanhCong, maNV};
}
