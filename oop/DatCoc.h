#ifndef DATCOC_H
#define DATCOC_H
#include <string>

class DatCoc {
private:
    std::string madatcoc;
    std::string madatban;
    long long sotien;
    std::string ngaydatcoc;
    std::string trangthai;
public:
    static const std::string chuadatcoc;
    static const std::string dadatcoc;
    static const std::string dahoancoc;
    static const std::string matcoc;
    DatCoc();
    DatCoc(const std::string& madatcoc, const std::string& madatban, long long sotien, const std::string& ngaydatcoc = "", const std::string& trangthai = dadatcoc);
    std::string getmadatcoc() const;
    std::string getmadatban() const;
    long long getsotien() const;
    std::string getngaydatcoc() const;
    std::string gettrangthai() const;
    void setmadatcoc(const std::string& madatcoc);
    void setmadatban(const std::string& madatban);
    void setsotien(long long sotien);
    void setngaydatcoc(const std::string& ngaydatcoc);
    void settrangthai(const std::string& trangthai);
    bool hople() const;
    bool sotienhople() const;
    bool trangthaihople() const;
    bool ngaydatcochople() const;
};
#endif
