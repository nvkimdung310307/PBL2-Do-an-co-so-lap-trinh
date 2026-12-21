#include "ChuyenBanService.h"
#include <iostream>
using namespace std;

ChuyenBanService::ChuyenBanService(BanService& bs, DatBanService& dbs) : banservice(bs), datbanservice(dbs) {}
bool ChuyenBanService::ChuyenBan(const string& madatban, const string& mabanmoi) {
    if (madatban.empty() || mabanmoi.empty()) return false;
    const bool ok = datbanservice.chuyenbantext(madatban, mabanmoi);
    if (ok) cout << "Chuyen ban thanh cong: " << madatban << " -> " << mabanmoi << '\n';
    return ok;
}
