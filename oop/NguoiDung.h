#ifndef NGUOIDUNG_H
#define NGUOIDUNG_H
#include <string>

class NguoiDung{
private:
    std::string madinhdanh;
    std::string hoten;
    std::string sodienthoai;
protected:
    void setmadinhdanh(const std::string& ma);
public:
    void sethoten(const std::string& ten);
    void setsodienthoai(const std::string& sodt);
    NguoiDung();
    NguoiDung(const std::string& ma, const std::string& ten, const std::string& sodt);
    virtual ~NguoiDung() = default;
    std::string getmadinhdanh() const;
    std::string gethoten() const;
    std::string getsodienthoai() const;
    virtual bool hople() const = 0;
};
#endif
