#include "DatBan.h"
using std::string;

DatBan::DatBan(){
    madatban = "";
    makh = "";
    maban = "";
    manv = "";
    ngaydat = "";
    giodat = "";
    songuoi = 0;
    trangthai = "";
    ghichu = "";
    ngaytao = "";
    giotao = "";
}
DatBan::DatBan(string madatban, string makh, string maban, string manv, string ngaydat, string giodat, int songuoi, string trangthai, string ghichu, string ngaytao, string giotao){
    this->madatban = madatban;
    this->makh = makh;
    this->maban = maban;
    this->manv = manv;
    this->ngaydat = ngaydat;
    this->giodat = giodat;
    this->songuoi = songuoi;
    this->trangthai = trangthai;
    this->ghichu = ghichu;
    this->ngaytao = ngaytao;
    this->giotao = giotao;
}
string DatBan::getmadatban() const{
    return madatban;
}
string DatBan::getmakh() const{
    return makh;
}
string DatBan::getmaban() const{
    return maban;
}
string DatBan::getmanv() const{
    return manv;
}
string DatBan::getngaydat() const{
    return ngaydat;
}
string DatBan::getgiodat() const{
    return giodat;
}
int DatBan::getsonguoi() const{
    return songuoi;
}
string DatBan::gettrangthai() const{
    return trangthai;
}
string DatBan::getghichu() const{
    return ghichu;
}
string DatBan::getngaytao() const{
    return ngaytao;
}
string DatBan::getgiotao() const{
    return giotao;
}
void DatBan::setmadatban(string madatban){
    this->madatban = madatban;
}
void DatBan::setmakh(string makh){
    this->makh = makh;
}
void DatBan::setmaban(string maban){
    this->maban = maban;
}
void DatBan::setmanv(string manv){
    this->manv = manv;
}
void DatBan::setngaydat(string ngaydat){
    this->ngaydat = ngaydat;
}
void DatBan::setgiodat(string giodat){
    this->giodat = giodat;
}
void DatBan::setsonguoi(int songuoi){
    this->songuoi = songuoi;
}
void DatBan::settrangthai(string trangthai){
    this->trangthai = trangthai;
}
void DatBan::setghichu(string ghichu){
    this->ghichu = ghichu;
}
void DatBan::setngaytao(string ngaytao){
    this->ngaytao = ngaytao;
}
void DatBan::setgiotao(string giotao){
    this->giotao = giotao;
}
bool DatBan::hople() const{
    return !madatban.empty() && !makh.empty() && !maban.empty() && !ngaydat.empty() && !giodat.empty() && songuoi > 0;
}