#include "ChienLuocChonBan.h"
#include <algorithm> 

std::vector<Ban> ChienLuocMacDinh::tinhtoangoi(const std::vector<Ban>& danhsachbantrong, int sokhach) {
    std::vector<Ban> danhsachgoi;
    for (const auto& ban : danhsachbantrong) {
        if (ban.getsocho() >= sokhach) {
            danhsachgoi.push_back(ban);
        }
    }
    return danhsachgoi;
}
std::vector<Ban> ChienLuocTietKiemCho::tinhtoangoi(const std::vector<Ban>& danhsachbantrong, int sokhach) {
    std::vector<Ban> danhsachgoi;
    for (const auto& ban : danhsachbantrong) {
        if (ban.getsocho() >= sokhach) {
            danhsachgoi.push_back(ban);
        }
    }
    std::sort(danhsachgoi.begin(), danhsachgoi.end(), [sokhach](const Ban& a, const Ban& b) {
        return (a.getsocho() - sokhach) < (b.getsocho() - sokhach); 
    });
    return danhsachgoi;
}
std::vector<Ban> ChienLuocKhongGianRong::tinhtoangoi(const std::vector<Ban>& danhsachbantrong, int sokhach) {
    std::vector<Ban> danhsachgoi;
    for (const auto& ban : danhsachbantrong) {
        if (ban.getsocho() >= sokhach) {
            danhsachgoi.push_back(ban);
        }
    }
    std::sort(danhsachgoi.begin(), danhsachgoi.end(), [](const Ban& a, const Ban& b) {
        return a.getsocho() > b.getsocho();
    });
    return danhsachgoi;
}