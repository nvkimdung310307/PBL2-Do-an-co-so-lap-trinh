#ifndef BAN_H
#define BAN_H
#include <string>

class Ban{
private:
    std::string maban;
    std::string tenban;
    int socho;
    std::string trangthai;
    std::string makhuvuc;
public:
    Ban();
    Ban(std::string maban, std::string tenban, int socho, std::string trangthai, std::string makhuvuc);
    std::string getmaban() const;
    std::string gettenban() const;
    int getsocho() const;
    std::string gettrangthai() const;
    std::string getmakhuvuc() const;
    void setmaban(std::string maban);
    void settenban(std::string tenban);
    void setsocho(int socho);
    void settrangthai(std::string trangthai);
    void setmakhuvuc(std::string makhuvuc);
    bool hople() const;
};
#endif