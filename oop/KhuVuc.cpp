#include "KhuVuc.h"
using std::string;

KhuVuc::KhuVuc(){
    makhuvuc = "";
    tenkhuvuc = "";
}
KhuVuc::KhuVuc(string makhuvuc, string tenkhuvuc){
    this->makhuvuc = makhuvuc;
    this->tenkhuvuc = tenkhuvuc;
}
string KhuVuc::getmakhuvuc() const{
    return makhuvuc;
}
string KhuVuc::gettenkhuvuc() const{
    return tenkhuvuc;
}
void KhuVuc::setmakhuvuc(string makhuvuc){
    this->makhuvuc = makhuvuc;
}
void KhuVuc::settenkhuvuc(string tenkhuvuc){
    this->tenkhuvuc = tenkhuvuc;
}
bool KhuVuc::hople() const{
    return !makhuvuc.empty() && !tenkhuvuc.empty();
}