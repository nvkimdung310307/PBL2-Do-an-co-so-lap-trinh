#include "NhanVien.h"
#include <cmath>
using std::string;

NhanVien::NhanVien(): NguoiDung(), gioitinh(""), ngaysinh(""), email(""), chucvu(""), luong(0), trangthai(""){
}
NhanVien::NhanVien(string manv, string hoten, string gioitinh, string ngaysinh, string sodienthoai, string email, string chucvu, double luong, string trangthai)
    : NguoiDung(manv, hoten, sodienthoai), gioitinh(gioitinh), ngaysinh(ngaysinh), email(email), chucvu(chucvu), luong(luong), trangthai(trangthai){
}
string NhanVien::getmanv() const{
    return getmadinhdanh();
}
string NhanVien::getgioitinh() const { return gioitinh; }
string NhanVien::getngaysinh() const { return ngaysinh; }
string NhanVien::getemail() const { return email; }
string NhanVien::getchucvu() const { return chucvu; }
double NhanVien::getluong() const { return luong; }
string NhanVien::gettrangthai() const { return trangthai; }
void NhanVien::setmanv(string manv) { setmadinhdanh(manv); }
void NhanVien::setgioitinh(string x) { gioitinh = x; }
void NhanVien::setngaysinh(string x) { ngaysinh = x; }
void NhanVien::setemail(string x) { email = x; }
void NhanVien::setchucvu(string x) { chucvu = x; }
void NhanVien::setluong(double x) { luong = x; }
void NhanVien::settrangthai(string x) { trangthai = x; }
bool NhanVien::hople() const{
    return !getmanv().empty() && !gethoten().empty() && std::isfinite(luong) && luong >= 0;
}
