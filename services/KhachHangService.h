#ifndef KHACH_HANG_SERVICE_H
#define KHACH_HANG_SERVICE_H
#include <QString>
#include <string>
#include <vector>
#include "../oop/KhachHang.h"

class KhachHangService{
private:
    mutable std::vector<KhachHang> danhsachkhachhang;
    QString loicuoicung;
    bool napdanhsachtext() const;
    bool ghidanhsachtext() const;
public:
    bool themkhachhang(const KhachHang& khachhang);
    bool suakhachhang(const std::string& makh, const KhachHang& khachhangmoi);
    const KhachHang* timkhachhang(const std::string& makh) const;
    const KhachHang* timtheosodienthoai( const std::string& sodienthoai) const;
    const std::vector<KhachHang>& getdanhsachkhachhang() const;
    std::string taomakhachhang(int dodai = 6) const;
    QString getloicuoicung() const { return loicuoicung; }
};
#endif
