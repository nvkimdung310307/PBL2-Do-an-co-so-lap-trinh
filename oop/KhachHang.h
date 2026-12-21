#ifndef KHACHHANG_H
#define KHACHHANG_H
#include "NguoiDung.h"
#include <string>

class KhachHang : public NguoiDung{
public:
    KhachHang();
    KhachHang(std::string makh, std::string hoten, std::string sodienthoai);
    std::string getmakh() const;
    void setmakh(std::string makh);
    bool hople() const override;
};
#endif
