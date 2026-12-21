#ifndef DATBAN_H
#define DATBAN_H
#include <iostream>
#include <string>

class DatBan{
private:
    std::string madatban;
    std::string makh;
    std::string maban;
    std::string manv;
    std::string ngaydat;
    std::string giodat;
    int songuoi;
    std::string trangthai;
    std::string ghichu;
    std::string ngaytao;
    std::string giotao;
public:
    DatBan();
    DatBan(std::string madatban, std::string makh, std::string maban, std::string manv, std::string ngaydat, std::string giodat, int songuoi, std::string trangthai, std::string ghichu, std::string ngaytao = "", std::string giotao = "");
    std::string getmadatban() const;
    std::string getmakh() const;
    std::string getmaban() const;
    std::string getmanv() const;
    std::string getngaydat() const;
    std::string getgiodat() const;
    int getsonguoi() const;
    std::string gettrangthai() const;
    std::string getghichu() const;
    std::string getngaytao() const;
    std::string getgiotao() const;
    void setmadatban(std::string madatban);
    void setmakh(std::string makh);
    void setmaban(std::string maban);
    void setmanv(std::string manv);
    void setngaydat(std::string ngaydat);
    void setgiodat(std::string giodat);
    void setsonguoi(int songuoi);
    void settrangthai(std::string trangthai);
    void setghichu(std::string ghichu);
    void setngaytao(std::string ngaytao);
    void setgiotao(std::string giotao);
    bool hople() const;
};
#endif