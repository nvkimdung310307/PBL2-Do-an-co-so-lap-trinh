#include "NguoiDung.h"
using std::string;

NguoiDung::NguoiDung(): madinhdanh(""), hoten(""), sodienthoai(""){
}
NguoiDung::NguoiDung(const string& ma, const string& ten, const string& sodt) : madinhdanh(ma), hoten(ten), sodienthoai(sodt){
}
string NguoiDung::getmadinhdanh() const{
    return madinhdanh;
}
string NguoiDung::gethoten() const{
    return hoten;
}
string NguoiDung::getsodienthoai() const{
    return sodienthoai;
}
void NguoiDung::setmadinhdanh(const string& ma){
    madinhdanh = ma;
}
void NguoiDung::sethoten(const string& ten){
    hoten = ten;
}
void NguoiDung::setsodienthoai(const string& sodt){
    sodienthoai = sodt;
}
