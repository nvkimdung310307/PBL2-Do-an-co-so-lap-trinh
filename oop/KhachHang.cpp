#include "KhachHang.h"
using std::string;

KhachHang::KhachHang(): NguoiDung(){
}
KhachHang::KhachHang(string makh, string hoten, string sodienthoai): NguoiDung(makh, hoten, sodienthoai){
}
string KhachHang::getmakh() const{
    return getmadinhdanh();
}
void KhachHang::setmakh(string makh){
    setmadinhdanh(makh);
}
bool KhachHang::hople() const{
    return !getmakh().empty() && !gethoten().empty() && !getsodienthoai().empty();
}
