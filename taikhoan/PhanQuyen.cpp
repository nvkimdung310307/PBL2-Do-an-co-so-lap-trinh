#include "PhanQuyen.h"

namespace {
    QString g_vaitroPhien;
    std::string chuanhoavaitro(const std::string& role) {
        if (role == "Admin" || role == "Quản lý") return "Admin";
        if (role == "NhanVien" || role == "Nhân viên") return "NhanVien";
        return role;
    }
}
QString PhanQuyen::vaitrohientai(){
    return g_vaitroPhien;
}
bool PhanQuyen::admin(const TaiKhoan& tk){
    return chuanhoavaitro(tk.getvaitro()) == "Admin";
}
bool PhanQuyen::nhanvien(const TaiKhoan& tk){
    return chuanhoavaitro(tk.getvaitro()) == "NhanVien";
}
QString PhanQuyen::xacdinhvaitrogiaodien(const TaiKhoan& tk, const QString& chucvunhanvien){
    if (admin(tk)) return QStringLiteral("Admin");
    if (!nhanvien(tk)) return QString();
    const QString job = chucvunhanvien.trimmed().toCaseFolded();
    if (job.contains(QStringLiteral("thu ngân")) ||
        job.contains(QStringLiteral("thu ngan")))
        return QStringLiteral("Admin");
    if (job.contains(QStringLiteral("phục vụ")) || job.contains(QStringLiteral("phuc vu")) || job == QStringLiteral("nhân viên") || job == QStringLiteral("nhan vien"))
        return QStringLiteral("PhucVu");
    return QString();
}
bool PhanQuyen::coquyentruycaptrang(const QString& vaitro, int pageindex){
    const QString role = vaitro.trimmed().toCaseFolded();
    const bool Admin = role == QStringLiteral("admin") || role == QStringLiteral("quản lý") || role == QStringLiteral("quan ly") || role == QStringLiteral("quanly");
    const bool Order = role == QStringLiteral("phucvu") || role == QStringLiteral("phục vụ") || role == QStringLiteral("phuc vu");
    if(Admin) { return pageindex == 0 || pageindex == 2 || pageindex == 3 || pageindex == 4;}
    if(Order)  {return pageindex == 0 || pageindex == 1; }
    return false;
}
void PhanQuyen::nhanvaitrohientai(const QString& vaitro){
    if (vaitro == QStringLiteral("Admin") || vaitro == QStringLiteral("PhucVu"))
        g_vaitroPhien = vaitro;
    else  g_vaitroPhien.clear();
}
void PhanQuyen::dangxuat(){
    g_vaitroPhien.clear();
}
bool PhanQuyen::coquyennghiepvu(const QString& maquyen){
    if (g_vaitroPhien.isEmpty()) return false;
    if (g_vaitroPhien == QStringLiteral("Admin")) return true;
    if (maquyen == QStringLiteral("KHACH_HANG"))
        return g_vaitroPhien == QStringLiteral("PhucVu");
    if (maquyen == QStringLiteral("DAT_BAN"))
        return g_vaitroPhien == QStringLiteral("PhucVu");
    if (maquyen == QStringLiteral("CHUYEN_BAN") || maquyen == QStringLiteral("CAP_NHAT_TRANG_THAI_BAN"))
        return g_vaitroPhien == QStringLiteral("PhucVu");
    if (maquyen == QStringLiteral("THANH_TOAN"))
        return g_vaitroPhien == QStringLiteral("Admin");
    return false;
}
