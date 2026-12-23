#ifndef TAIKHOANSERVICE_H
#define TAIKHOANSERVICE_H
#include "../oop/TaiKhoan.h"
#include <string>
#include <vector>

class TaiKhoanService {
private:
    mutable std::vector<TaiKhoan> danhsachtaikhoan;
    bool napdanhsachtxt() const;
    bool ghidanhsachtxt() const;
public:
    bool themtaikhoan(const TaiKhoan& tk);
    bool xoataikhoan(const std::string& matk);
    bool doimatkhau(const std::string& matk, const std::string& matkhaucu, const std::string& matkhaumoi);
    bool caplaimatkhau(const std::string& matk, const std::string& matkhaumoi);
    bool nangcapmatkhaucu(const std::string& matk, const std::string& matkhaucu);
    bool capnhatvaitro(const std::string& matk, const std::string& vaitromoi);
    bool capnhattrangthai(const std::string& matk, const std::string& trangthaimoi);
    const TaiKhoan* timtheoma(const std::string& matk) const;
    const TaiKhoan* timtheotendangnhap(const std::string& tendangnhap) const;
    const std::vector<TaiKhoan>& getdanhsachtaikhoan() const;
    std::string taomataikhoan() const;
};
#endif
