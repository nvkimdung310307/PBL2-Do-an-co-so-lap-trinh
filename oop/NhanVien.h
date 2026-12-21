#ifndef NHANVIEN_H
#define NHANVIEN_H
#include "NguoiDung.h"
#include <string>

class NhanVien : public NguoiDung{
private:
    std::string gioitinh;
    std::string ngaysinh;
    std::string email;
    std::string chucvu;
    double luong;
    std::string trangthai;
public:
    NhanVien();
    NhanVien(std::string manv, std::string hoten, std::string gioitinh, std::string ngaysinh, std::string sodienthoai, std::string email, std::string chucvu, double luong, std::string trangthai);
    std::string getmanv() const;
    std::string getgioitinh() const;
    std::string getngaysinh() const;
    std::string getemail() const;
    std::string getchucvu() const;
    double getluong() const;
    std::string gettrangthai() const;
    void setmanv(std::string manv);
    void setgioitinh(std::string gioitinh);
    void setngaysinh(std::string ngaysinh);
    void setemail(std::string email);
    void setchucvu(std::string chucvu);
    void setluong(double luong);
    void settrangthai(std::string trangthai);
    bool hople() const override;
};
#endif
