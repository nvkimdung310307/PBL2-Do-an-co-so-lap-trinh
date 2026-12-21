#include "Ban.h"
using std::string;

Ban::Ban(){
    maban = "";
    tenban = "";
    socho = 0;
    trangthai = "";
    makhuvuc = "";
}
Ban::Ban(string maban, string tenban, int socho, string trangthai, string makhuvuc){
    this->maban = maban;
    this->tenban = tenban;
    this->socho = socho;
    this->trangthai = trangthai;
    this->makhuvuc = makhuvuc;
}
string Ban::getmaban() const{
    return maban;
}
string Ban::gettenban() const{
    return tenban;
}
int Ban::getsocho() const{
    return socho;
}
string Ban::gettrangthai() const{
    return trangthai;
}
string Ban::getmakhuvuc() const{
    return makhuvuc;
}
void Ban::setmaban(string maban){
    this->maban = maban;
}
void Ban::settenban(string tenban){
    this->tenban = tenban;
}
void Ban::setsocho(int socho){
    this->socho = socho;
}
void Ban::settrangthai(string trangthai){
    this->trangthai = trangthai;
}
void Ban::setmakhuvuc(string makhuvuc){
    this->makhuvuc = makhuvuc;
}
bool Ban::hople() const{
    return !maban.empty() && !tenban.empty() && socho > 0 && !makhuvuc.empty();
}