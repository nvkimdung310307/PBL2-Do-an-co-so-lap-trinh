#include "DatCoc.h"
#include <cctype>

const std::string DatCoc::chuadatcoc = "Chua dat coc";
const std::string DatCoc::dadatcoc = "Da dat coc";
const std::string DatCoc::dahoancoc = "Da hoan coc";
const std::string DatCoc::matcoc = "Mat coc";
namespace {
bool laSo(const std::string& s, std::size_t batdau, std::size_t dodai) {
    if (batdau + dodai > s.size()) return false;
    for (std::size_t i = batdau; i < batdau + dodai; ++i) {
        if (!std::isdigit(static_cast<unsigned char>(s[i]))) return false;
    }
    return true;
}
bool laNamNhuan(int nam) {
    return nam % 400 == 0 || (nam % 4 == 0 && nam % 100 != 0);
}
}
DatCoc::DatCoc()
    : madatcoc(""), madatban(""), sotien(0),
      ngaydatcoc(""), trangthai(chuadatcoc) {}
DatCoc::DatCoc(const std::string& madatcoc,
               const std::string& madatban,
               long long sotien,
               const std::string& ngaydatcoc,
               const std::string& trangthai)
    : madatcoc(madatcoc),
      madatban(madatban),
      sotien(sotien),
      ngaydatcoc(ngaydatcoc),
      trangthai(trangthai) {}
std::string DatCoc::getmadatcoc() const { return madatcoc; }
std::string DatCoc::getmadatban() const { return madatban; }
long long DatCoc::getsotien() const { return sotien; }
std::string DatCoc::getngaydatcoc() const { return ngaydatcoc; }
std::string DatCoc::gettrangthai() const { return trangthai; }
void DatCoc::setmadatcoc(const std::string& madatcoc) {
    this->madatcoc = madatcoc;
}
void DatCoc::setmadatban(const std::string& madatban) {
    this->madatban = madatban;
}
void DatCoc::setsotien(long long sotien) {
    this->sotien = sotien;
}
void DatCoc::setngaydatcoc(const std::string& ngaydatcoc) {
    this->ngaydatcoc = ngaydatcoc;
}
void DatCoc::settrangthai(const std::string& trangthai) {
    this->trangthai = trangthai;
}
bool DatCoc::trangthaihople() const {
    return trangthai == chuadatcoc || trangthai == dadatcoc ||
           trangthai == dahoancoc || trangthai == matcoc;
}
bool DatCoc::sotienhople() const {
    if (sotien < 0) return false;
    if (trangthai == chuadatcoc) return sotien == 0;
    if (trangthai == dadatcoc || trangthai == dahoancoc || trangthai == matcoc)
        return sotien > 0;
    return false;
}
bool DatCoc::ngaydatcochople() const {
    if (trangthai == chuadatcoc && ngaydatcoc.empty()) 
        return true;
    if (ngaydatcoc.size() != 10 || ngaydatcoc[4] != '-' || ngaydatcoc[7] != '-')
        return false;
    if (!laSo(ngaydatcoc, 0, 4) || !laSo(ngaydatcoc, 5, 2) || !laSo(ngaydatcoc, 8, 2))
        return false;
    const int nam = std::stoi(ngaydatcoc.substr(0, 4));
    const int thang = std::stoi(ngaydatcoc.substr(5, 2));
    const int ngay = std::stoi(ngaydatcoc.substr(8, 2));
    if (nam < 1 || thang < 1 || thang > 12 || ngay < 1)
        return false;
    const int songaytrongthang[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int gioihan = songaytrongthang[thang - 1];
    if (thang == 2 && laNamNhuan(nam))  
        gioihan = 29;
        return ngay <= gioihan;
}
bool DatCoc::hople() const {
    if (madatcoc.empty() || madatban.empty()) return false;
    return trangthaihople() && sotienhople() && ngaydatcochople();
}
