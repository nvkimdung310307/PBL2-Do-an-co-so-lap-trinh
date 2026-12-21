#include "DichVuMucCoc.h"
#include "services/BanService.h"

bool dichvumuccoc::laydanhsach(std::vector<doituongmuccoc>& danhsach) {
    std::vector<std::vector<std::string>> mangdulieu;
    if (!docfile("muccocdatban.txt", mangdulieu)) return false;
    danhsach.clear();
    for (const auto& hang : mangdulieu) {
        if (hang.size() >= 3) {
            doituongmuccoc dt;
            dt.madatban = hang[0];
            dt.makhuvuc = hang[1];
            dt.tiencoc = hang[2];
            danhsach.push_back(dt);
        }
    }
    return true;
}
bool dichvumuccoc::luudanhsach(const std::vector<doituongmuccoc>& danhsach) {
    std::vector<std::vector<std::string>> mangdulieu;
    for (const auto& dt : danhsach) {
        mangdulieu.push_back({dt.madatban, dt.makhuvuc, dt.tiencoc});
    }
    return ghifile("muccocdatban.txt", mangdulieu);
}
bool dichvumuccoc::chotcoc(const std::string& madatban, const std::string& maban, long long sotien) {
    if (madatban.empty() || maban.empty()) return false;
    BanService banservice;
    const Ban* ban = banservice.timban(maban);
    if (!ban) return true;
    std::vector<doituongmuccoc> danhsach;
    laydanhsach(danhsach);
    long long tiencoc = (sotien > 0) ? sotien : 0;
    doituongmuccoc dt;
    dt.madatban = madatban;
    dt.makhuvuc = ban->getmakhuvuc();
    dt.tiencoc = std::to_string(tiencoc);
    danhsach.push_back(dt);
    return luudanhsach(danhsach);
}