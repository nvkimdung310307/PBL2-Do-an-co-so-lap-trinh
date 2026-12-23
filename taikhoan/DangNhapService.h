#ifndef DANGNHAPSERVICE_H
#define DANGNHAPSERVICE_H
#include "TaiKhoanService.h"
#include "../oop/TaiKhoan.h"
#include <string>

class DangNhapService{
private:
    TaiKhoanService& taikhoanservice;
    TaiKhoan taikhoandangnhap;
public:
    explicit DangNhapService(TaiKhoanService& service);
    const TaiKhoan* dangnhap( const std::string& tendangnhap, const std::string& matkhau);
};
#endif
