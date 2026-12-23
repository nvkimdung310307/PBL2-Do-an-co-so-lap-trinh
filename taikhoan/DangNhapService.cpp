#include "DangNhapService.h"
#include "PasswordUtils.h"
#include <QString>
using namespace std;

DangNhapService::DangNhapService(TaiKhoanService& service) : taikhoanservice(service) {}
const TaiKhoan* DangNhapService::dangnhap(const string& tendangnhap,const string& matkhau) {
    if(tendangnhap.empty() || matkhau.empty())  return nullptr;
    const TaiKhoan* timthay =taikhoanservice.timtheotendangnhap(tendangnhap);
        if(!timthay)  return nullptr; 
    const TaiKhoan tkbandau=*timthay;
    if(tkbandau.gettrangthai()!="Hoạt động" && tkbandau.gettrangthai()!="HoatDong")  return nullptr;
    const QString nhap=QString::fromUtf8(matkhau.c_str());
    const QString luu=QString::fromUtf8(tkbandau.getmatkhau().c_str());
    if(!PasswordUtils::ktranhapmk(nhap,luu)) return nullptr;
    if(!PasswordUtils::ktramahoa(luu)) {
            if (!taikhoanservice.nangcapmatkhaucu(tkbandau.getmatk(), matkhau))  return nullptr;
        }
    taikhoandangnhap=TaiKhoan(tkbandau.getmatk(),tkbandau.gettendangnhap(),"",tkbandau.getvaitro(),tkbandau.getmanv(),tkbandau.gettrangthai());
    return &taikhoandangnhap;
}
