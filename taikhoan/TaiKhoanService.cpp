#include "TaiKhoanService.h"
#include "PhanQuyen.h"
#include "PasswordUtils.h"
#include "../data/TextFileManager.h"
#include "../services/NhanVienService.h"
#include <QString>
#include <algorithm>
#include <cstdlib>
#include <cstdio>
using namespace std;

namespace {
const char* FILE_NAME = "TaiKhoan.txt";
QString qstr(const string& s) { return QString::fromUtf8(s.c_str()); 
}
string vaitro(const string& r) {
    if (r == "Quản lý" || r == "Admin") return "Admin";
    if (r == "Nhân viên" || r == "NhanVien") return "NhanVien";
    return r;
}
string trangthai(const string& s) {
    if (s == "Hoạt động" || s == "HoatDong") return "Hoạt động";
    if (s == "Bị khóa" || s == "BiKhoa" || s == "Bi khoa") return "Bị khóa";
    return s;
}
bool admin(const TaiKhoan& tk) { return vaitro(tk.getvaitro()) == "Admin"; }
bool hoatdong(const TaiKhoan& tk) { return trangthai(tk.gettrangthai()) == "Hoạt động"; }
}

bool TaiKhoanService::napdanhsachtxt() const {
    vector<TextFileManager::Row> rows;
    if (!TextFileManager::read(FILE_NAME, rows)) return false;
    vector<TaiKhoan> fresh;
    for (const auto& r : rows) if (r.size() >= 6)
        fresh.emplace_back(r[0],r[1],r[2],vaitro(r[3]),r[4],trangthai(r[5]));
    danhsachtaikhoan.swap(fresh);
    return true;
}
bool TaiKhoanService::ghidanhsachtxt() const {
    vector<TextFileManager::Row> rows;
    for (const auto& tk : danhsachtaikhoan)
        rows.push_back({tk.getmatk(),tk.gettendangnhap(),tk.getmatkhau(),vaitro(tk.getvaitro()),tk.getmanv(), trangthai(tk.gettrangthai())});
    return TextFileManager::write(FILE_NAME, rows);
}
bool TaiKhoanService::themtaikhoan(const TaiKhoan& tk) {
    if (!PhanQuyen::coquyennghiepvu(QStringLiteral("QUAN_LY_DANH_MUC"))) return false;
    if (!tk.hople() || tk.getmatkhau().size()<10 || timtheoma(tk.getmatk()) || timtheotendangnhap(tk.gettendangnhap())) return false;
    NhanVienService employeeService;
    if (!employeeService.timtheoma(tk.getmanv())) return false;
    if (vaitro(tk.getvaitro())!="Admin" && vaitro(tk.getvaitro())!="NhanVien") return false;
    if (trangthai(tk.gettrangthai())!="Hoạt động" && trangthai(tk.gettrangthai())!="Bị khóa") return false;
    if (!napdanhsachtxt()) return false;
    danhsachtaikhoan.emplace_back(tk.getmatk(),tk.gettendangnhap(),PasswordUtils::mahoamk(qstr(tk.getmatkhau())).toUtf8().toStdString(),vaitro(tk.getvaitro()),tk.getmanv(),trangthai(tk.gettrangthai()));
    return ghidanhsachtxt();
}
bool TaiKhoanService::xoataikhoan(const string& maTK) {
    if (!PhanQuyen::coquyennghiepvu(QStringLiteral("QUAN_LY_DANH_MUC"))) return false;
    if (!napdanhsachtxt()) return false;
    auto it=find_if(danhsachtaikhoan.begin(),danhsachtaikhoan.end(),[&](const TaiKhoan& t){return t.getmatk()==maTK;});
    if(it==danhsachtaikhoan.end()) return false;
    if(admin(*it)&&hoatdong(*it)) {
        int activeAdmins=0; for(const auto& t:danhsachtaikhoan) if(admin(t)&&hoatdong(t)) ++activeAdmins;
        if(activeAdmins<=1) return false;
    }
    danhsachtaikhoan.erase(it); return ghidanhsachtxt();
}
bool TaiKhoanService::caplaimatkhau(const string& maTK,const string& moi) {
    if(moi.size() < 10 || !napdanhsachtxt()) return false;
    for(auto& tk:danhsachtaikhoan) if(tk.getmatk()==maTK && hoatdong(tk)) {
        tk.setmatkhau(PasswordUtils::mahoamk(qstr(moi)).toUtf8().toStdString()); return ghidanhsachtxt();
    }
    return false;
}
bool TaiKhoanService::nangcapmatkhaucu(const string& maTK, const string& matKhauCu) {
    if (matKhauCu.empty() || !napdanhsachtxt()) return false;
    for (auto& tk : danhsachtaikhoan) {
        if (tk.getmatk() != maTK || !hoatdong(tk)) continue;
        const QString stored = qstr(tk.getmatkhau());
        if (PasswordUtils::ktramahoa(stored) || stored != qstr(matKhauCu))
            return false;
        tk.setmatkhau(PasswordUtils::mahoamk(stored).toUtf8().toStdString());
        return ghidanhsachtxt();
    }
    return false;
}
bool TaiKhoanService::doimatkhau(const string& maTK,const string& cu,const string& moi) {
    if(moi.size() < 10 || !napdanhsachtxt()) return false;
    for(auto& tk:danhsachtaikhoan) if(tk.getmatk()==maTK && hoatdong(tk)) {
        if(!PasswordUtils::ktranhapmk(qstr(cu),qstr(tk.getmatkhau()))) return false;
        tk.setmatkhau(PasswordUtils::mahoamk(qstr(moi)).toUtf8().toStdString()); return ghidanhsachtxt();
    }
    return false;
}
bool TaiKhoanService::capnhatvaitro(const string& maTK,const string& vaiTroMoi) {
    const string role=vaitro(vaiTroMoi); if(role!="Admin"&&role!="NhanVien") return false;
    if(!napdanhsachtxt()) return false;
    for(auto& tk:danhsachtaikhoan) if(tk.getmatk()==maTK) {
        if(admin(tk)&&hoatdong(tk)&&role!="Admin") { int n=0;for(const auto& t:danhsachtaikhoan)if(admin(t)&&hoatdong(t))++n;if(n<=1)return false; }
        tk.setvaitro(role); return ghidanhsachtxt();
    }
    return false;
}
bool TaiKhoanService::capnhattrangthai(const string& maTK,const string& trangThaiMoi) {
    const string status=trangthai(trangThaiMoi);if(status!="Hoạt động"&&status!="Bị khóa")return false;
    if(!napdanhsachtxt())return false;
    for(auto& tk:danhsachtaikhoan)if(tk.getmatk()==maTK){
        if(admin(tk)&&hoatdong(tk)&&status!="Hoạt động"){int n=0;for(const auto& t:danhsachtaikhoan)if(admin(t)&&hoatdong(t))++n;if(n<=1)return false;}
        tk.settrangthai(status);return ghidanhsachtxt();
    }
    return false;
}
const TaiKhoan* TaiKhoanService::timtheoma(const string& maTK) const {
    if (!napdanhsachtxt()) return nullptr;
    for (const auto& tk : danhsachtaikhoan) if (tk.getmatk()==maTK) return &tk;
    return nullptr;
}
const TaiKhoan* TaiKhoanService::timtheotendangnhap(const string& ten) const {
    if (!napdanhsachtxt()) return nullptr;
    for (const auto& tk : danhsachtaikhoan) if (QString::compare(qstr(tk.gettendangnhap()),qstr(ten),Qt::CaseInsensitive)==0) return &tk;
    return nullptr;
}
const vector<TaiKhoan>& TaiKhoanService::getdanhsachtaikhoan() const { napdanhsachtxt(); return danhsachtaikhoan; }
string TaiKhoanService::taomataikhoan() const {
    if (!napdanhsachtxt()) return "";
    int maxId=0;
    for(const auto& tk:danhsachtaikhoan){const auto& id=tk.getmatk();if(id.rfind("TK",0)==0)maxId=max(maxId,atoi(id.substr(2).c_str()));}
    char buf[32]; snprintf(buf,sizeof(buf),"TK%03d",maxId+1); return buf;
}