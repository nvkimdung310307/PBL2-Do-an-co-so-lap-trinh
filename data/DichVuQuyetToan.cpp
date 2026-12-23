#include "DichVuQuyetToan.h"

bool dichvuquyettoan::laydanhsach(std::vector<doituongquyettoan>& danhsach) {
    std::vector<std::vector<std::string>> mangdulieu;
    if (!docfile("QuyetToanDatCoc.txt", mangdulieu)) return false;
    danhsach.clear();
    for (const auto& hang : mangdulieu) {
        if (hang.size() >= 6) {
            doituongquyettoan dt;
            dt.madatban = hang[0];
            dt.tongbill = hang[1];
            dt.tiencoc = hang[2];
            dt.khachnopthem = hang[3];
            dt.tienhoanlai = hang[4];
            dt.thoigian = hang[5];
            danhsach.push_back(dt);
        }
    }
    return true;
}
bool dichvuquyettoan::luudanhsach(const std::vector<doituongquyettoan>& danhsach) {
    std::vector<std::vector<std::string>> mangdulieu;
    for (const auto& dt : danhsach) {
        mangdulieu.push_back({
            dt.madatban, dt.tongbill, dt.tiencoc,
            dt.khachnopthem, dt.tienhoanlai, dt.thoigian
        });
    }
    return ghifile("QuyetToanDatCoc.txt", mangdulieu);
}