#ifndef NHAN_VIEN_SERVICE_H
#define NHAN_VIEN_SERVICE_H
#include <string>
#include <vector>
#include "../oop/NhanVien.h"
#include "../oop/TaiKhoan.h"

struct NhanVienTaiKhoanInfo {
    NhanVien nhanvien;
    TaiKhoan taikhoan;
};
enum class TaoNhanVienTaiKhoanStatus {
    ThanhCong,
    TenDangNhapDaTonTai,
    LoiNhanVien,
    LoiTaiKhoan,
    KhongTaoDuocMa
};
struct TaoNhanVienTaiKhoanRequest {
    std::string hoten;
    std::string tendangnhap;
    std::string matkhau;
    std::string gioitinh;
    std::string ngaysinh;
    std::string sodienthoai;
    std::string email;
    std::string chucvu;
    double luong = 0;
};
struct TaoNhanVienTaiKhoanResult {
    TaoNhanVienTaiKhoanStatus status = TaoNhanVienTaiKhoanStatus::LoiNhanVien;
    std::string manhanvien;
};
class NhanVienService{
private:
    mutable std::vector<NhanVien> danhsachnhanvien;
    bool napdanhsachtext() const;
    bool ghidanhsachtext() const;
public:
    bool themnhanvien(const NhanVien& nhanvien);
    bool suanhanvien(const std::string& manv, const NhanVien& nhanvienmoi);
    bool xoanhanvien(const std::string& manv);
    bool capnhattrangthai(const std::string& manv, const std::string& trangthai);
    const NhanVien* timtheoma(const std::string& manv) const;
    const NhanVien* timtheosodienthoai(const std::string& sodienthoai) const;
    const std::vector<NhanVien>& getdanhsachnhanvien() const;
    std::string taomanhanvien(int dodai = 3) const;
    std::vector<NhanVienTaiKhoanInfo> getdanhsachnhanviencotaikhoan() const;
    TaoNhanVienTaiKhoanResult taoNhanVienVaTaiKhoan(const TaoNhanVienTaiKhoanRequest& request);
};

#endif
