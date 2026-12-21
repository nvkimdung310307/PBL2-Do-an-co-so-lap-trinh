#include "BoDieuPhoiBan.h"

BoDieuPhoiBan::BoDieuPhoiBan() : chienluochientai(nullptr) {}
void BoDieuPhoiBan::thietlapchienluoc(ChienLuocChonBan* chienluoc) {
    chienluochientai = chienluoc;
}
std::vector<Ban> BoDieuPhoiBan::laydanhsachbangoi(const std::vector<Ban>& danhsachbantrong, int sokhach) {
    if (chienluochientai == nullptr) {
        return std::vector<Ban>(); 
    }
    return chienluochientai->tinhtoangoi(danhsachbantrong, sokhach); 
}