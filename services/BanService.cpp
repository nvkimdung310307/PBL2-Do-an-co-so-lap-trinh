#include "BanService.h"
#include "data/TextFileManager.h"
#include "KhuVucService.h"
#include "../taikhoan/PhanQuyen.h"
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <ctime>
#include <QString>

namespace {
const char* file_ban = "Ban.txt";
std::string chuanhoatrangthai(const std::string& trangthai) {
    if (trangthai == "Trong") return "Trống";
    if (trangthai == "Da dat") return "Đã đặt";
    if (trangthai == "Dang su dung") return "Đang sử dụng";
    if (trangthai == "Bao tri") return "Bảo trì";
    return trangthai;
}
bool trangthaihopLe(const std::string& trangthai) {
    const std::string ketqua = chuanhoatrangthai(trangthai);
    return ketqua == "Trống" || ketqua == "Đã đặt" || ketqua == "Đang sử dụng" || ketqua == "Bảo trì";
}
bool docdanhsachban(std::vector<Ban>& danhsach) {
    std::vector<TextFileManager::Row> rows;
    if (!TextFileManager::read(file_ban, rows)) return false;
    danhsach.clear();
    for (const auto& row : rows) {
        if (row.size() < 5) return false;
        try {
            const int socho = std::stoi(row[2]);
            danhsach.emplace_back( row[0], row[1], socho, chuanhoatrangthai(row[3]), row[4]);
        }catch (...) {
            return false;
        }
    }
    return true;
}
bool ghidanhsachban(const std::vector<Ban>& danhsach) {
    std::vector<TextFileManager::Row> rows;
    for (const Ban& ban : danhsach) {
        rows.push_back({ ban.getmaban(), ban.gettenban(), std::to_string(ban.getsocho()), chuanhoatrangthai(ban.gettrangthai()), ban.getmakhuvuc() });
    }
    return TextFileManager::write(file_ban, rows);
}
bool codatbandanghoatdong(const std::string& maban, bool chitronghomnay = false) {
    std::vector<TextFileManager::Row> rows;
    if (!TextFileManager::read("DatBan.txt", rows)) return true;
    const std::time_t thoigian = std::time(nullptr);
    const std::tm* hientai = std::localtime(&thoigian);
    std::ostringstream homnay;
    if (hientai) homnay << std::put_time(hientai, "%Y-%m-%d");
    for (const auto& row : rows) {
        if (row.size() < 8 || row[2] != maban) continue;
        if (chitronghomnay && (row.size() < 5 || row[4] != homnay.str()))  continue;
        const std::string& trangthai = row[7];
        if (trangthai == "Đã nhận bàn" || trangthai == "Da nhan ban") {
            return true;
        }
        if (trangthai == "Chờ đến" || trangthai == "Cho den" || trangthai == "Đã đặt" || trangthai == "Da dat") {
            if (!chitronghomnay) return true;
            if (row.size() < 6) return true;
            try {
                const std::size_t vitri_hai_cham = row[5].find(':');
                if (vitri_hai_cham == std::string::npos) 
                    return true;
                const int gio = std::stoi( row[5].substr(0, vitri_hai_cham));
                const std::size_t vitri_hai_cham_tiep =
                    row[5].find(':', vitri_hai_cham + 1);
                const int phut = std::stoi(
                    row[5].substr( vitri_hai_cham + 1, vitri_hai_cham_tiep == std::string::npos ? std::string::npos : vitri_hai_cham_tiep - vitri_hai_cham - 1));
                if (gio < 0 || gio > 23 || phut < 0 || phut > 59) {
                    return true;
                }
                const int thoidiemdat = gio * 60 + phut;
                const int thoidiemhientai = hientai ? hientai->tm_hour * 60 + hientai->tm_min : -1;
                if (thoidiemhientai < 0) return true;
                if (thoidiemhientai >= thoidiemdat - 60 && thoidiemhientai <= thoidiemdat + 10) {
                    return true;
                }
            }catch (...) {
                return true;
            }
        }
    }
    return false;
}
bool colichdatganban(const std::string& maban) {
    std::vector<TextFileManager::Row> rows;
    if (!TextFileManager::read("DatBan.txt", rows)) return true;
    for (const auto& row : rows) {
        if (row.size() < 8 || row[2] != maban) continue;
        const std::string& status = row[7];
        if (status == "Đã hủy" || status == "Da huy" || status == "Không đến" || status == "Khong den" || status == "Hoàn thành" || status == "Hoan thanh") continue;
        return true;
    }
    return false;
}
}

bool BanService::napdanhsachtext() const {
    return docdanhsachban(danhsachban);
}
bool BanService::ghidanhsachtext() const {
    return ghidanhsachban(danhsachban);
}
std::string BanService::taomaban(const std::string& makhuvuc) const {
    if (makhuvuc.empty() || !napdanhsachtext()) return "";
    std::string tiento = makhuvuc;
    if (tiento.size() < 2) {
        tiento.insert(0, 2 - tiento.size(), '0');
    }
    tiento = "B" + tiento;
    int solonnhat = 0;
    for (const Ban& ban : danhsachban) {
        const std::string& ma = ban.getmaban();
        if (ma.rfind(tiento, 0) != 0) continue;
        try {
            solonnhat = std::max( solonnhat, std::stoi(ma.substr(tiento.size())) );
        }catch (...) {}
    }
    std::ostringstream ketqua;
    ketqua << tiento << std::setw(2) << std::setfill('0') << solonnhat + 1;
    return ketqua.str();
}
bool BanService::themban(const Ban& ban) {
    if (!PhanQuyen::coquyennghiepvu(QStringLiteral("QUAN_LY_DANH_MUC"))) {
        return false;
    }
    if (ban.gettenban().empty() || ban.getsocho() <= 0 || ban.getmakhuvuc().empty()) {
        return false;
    }
    const std::string trangthai = chuanhoatrangthai(ban.gettrangthai());
    if (trangthai != "Trống" && trangthai != "Bảo trì") return false;
    KhuVucService khuvucservice;
    if (!khuvucservice.timtheoma(ban.getmakhuvuc())) return false;
    if (!napdanhsachtext()) return false;
    const std::string maban = ban.getmaban().empty() ? taomaban(ban.getmakhuvuc()) : ban.getmaban();
    if (maban.empty()) return false;
    const bool datontai = std::any_of(
        danhsachban.begin(), danhsachban.end(), [&](const Ban& item){
            return item.getmaban() == maban;
        }
    );
    if (datontai) return false;
    danhsachban.emplace_back( maban, ban.gettenban(), ban.getsocho(), trangthai, ban.getmakhuvuc() );
    return ghidanhsachtext();
}

bool BanService::xoaban(const std::string& maban) {
    if (!PhanQuyen::coquyennghiepvu(QStringLiteral("QUAN_LY_DANH_MUC"))) {
        return false;
    }
    if (!napdanhsachtext()) return false;
    auto it = std::find_if( danhsachban.begin(), danhsachban.end(), [&](const Ban& item) {
            return item.getmaban() == maban;
        }
    );
    if (it == danhsachban.end() || chuanhoatrangthai(it->gettrangthai()) != "Trống") {
        return false;
    }
    if (colichdatganban(maban)) return false;
    danhsachban.erase(it);
    return ghidanhsachtext();
}
const Ban* BanService::timban(const std::string& maban) const {
    if (!napdanhsachtext()) return nullptr;
    auto it = std::find_if( danhsachban.begin(), danhsachban.end(),[&](const Ban& item) {
            return item.getmaban() == maban;
        }
    );
    return it == danhsachban.end() ? nullptr : &(*it);
}
const std::vector<Ban>& BanService::getdanhsachban() const {
    if (!napdanhsachtext()) danhsachban.clear();
    return danhsachban;
}
bool BanService::capnhattrangthai(const std::string& maban, const std::string& trangthai) {
    const std::string trangthai_moi = chuanhoatrangthai(trangthai);
    if (!trangthaihopLe(trangthai_moi) || !napdanhsachtext()) {
        return false;
    }
    auto it = std::find_if( danhsachban.begin(), danhsachban.end(),[&](const Ban& item) {
            return item.getmaban() == maban;
        }
    );
    if (it == danhsachban.end()) return false;
    if (trangthai_moi == "Trống" && codatbandanghoatdong(maban, true)) {
        return false;
    }
    if (trangthai_moi == "Bảo trì" && codatbandanghoatdong(maban)) {
        return false;
    }
    it->settrangthai(trangthai_moi);
    return ghidanhsachtext();
}