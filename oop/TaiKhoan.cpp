#include "TaiKhoan.h"
using std::string;

TaiKhoan::TaiKhoan(){
    matk = "";
    tendangnhap = "";
    matkhau = "";
    vaitro = "";
    manv = "";
    trangthai = "";
}
TaiKhoan::TaiKhoan(string matk, string tendangnhap, string matkhau, string vaitro, string manv, string trangthai){
    this->matk = matk;
    this->tendangnhap = tendangnhap;
    this->matkhau = matkhau;
    this->vaitro = vaitro;
    this->manv = manv;
    this->trangthai = trangthai;
}
string TaiKhoan::getmatk() const{
    return matk;
}
string TaiKhoan::gettendangnhap() const{
    return tendangnhap;
}
string TaiKhoan::getmatkhau() const{
    return matkhau;
}
string TaiKhoan::getvaitro() const{
    return vaitro;
}
string TaiKhoan::getmanv() const{
    return manv;
}
string TaiKhoan::gettrangthai() const{
    return trangthai;
}
void TaiKhoan::setmatk(string matk){
    this->matk = matk;
}
void TaiKhoan::settendangnhap(string tendangnhap){
    this->tendangnhap = tendangnhap;
}
void TaiKhoan::setmatkhau(string matkhau){
    this->matkhau = matkhau;
}
void TaiKhoan::setvaitro(string vaitro){
    this->vaitro = vaitro;
}
void TaiKhoan::setmanv(string manv){
    this->manv = manv;
}
void TaiKhoan::settrangthai(string trangthai){
    this->trangthai = trangthai;
}
bool TaiKhoan::hople() const{
    return !matk.empty() && !tendangnhap.empty() && !matkhau.empty() && !vaitro.empty() && !manv.empty();
}