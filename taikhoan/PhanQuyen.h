#ifndef PHANQUYEN_H
#define PHANQUYEN_H
#include "../oop/TaiKhoan.h"
#include <QString>
#include <string>

class PhanQuyen{
public:
    static bool admin(const TaiKhoan& tk);
    static bool nhanvien(const TaiKhoan& tk);
    static QString xacdinhvaitrogiaodien(const TaiKhoan& tk, const QString& chucvunhanvien = QString());
    static bool coquyentruycaptrang(const QString& vaitro, int pageindex);
    static void nhanvaitrohientai(const QString& vaitro);
    static void dangxuat();
    static QString vaitrohientai();
    static bool coquyennghiepvu(const QString& maquyen);
};
#endif
