#ifndef TAIKHOAN_H
#define TAIKHOAN_H
#include <iostream>
#include <string>

class TaiKhoan{
private:
    std::string matk;
    std::string tendangnhap;
    std::string matkhau;
    std::string vaitro;
    std::string manv;
    std::string trangthai;
public:
    TaiKhoan();
    TaiKhoan(std::string matk, std::string tendangnhap, std::string matkhau, std::string vaitro, std::string manv, std::string trangthai);
    std::string getmatk() const;
    std::string gettendangnhap() const;
    std::string getmatkhau() const;
    std::string getvaitro() const;
    std::string getmanv() const;
    std::string gettrangthai() const;
    void setmatk(std::string matk);
    void settendangnhap(std::string tendangnhap);
    void setmatkhau(std::string matkhau);
    void setvaitro(std::string vaitro);
    void setmanv(std::string manv);
    void settrangthai(std::string trangthai);
    bool hople() const;
};
#endif