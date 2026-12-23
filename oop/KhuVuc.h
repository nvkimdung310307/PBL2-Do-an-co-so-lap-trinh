#ifndef KHUVUC_H
#define KHUVUC_H
#include <string>

class KhuVuc{
private:
    std::string makhuvuc;
    std::string tenkhuvuc;
public:
    KhuVuc();
    KhuVuc(std::string makhuvuc, std::string tenkhuvuc);
    std::string getmakhuvuc() const;
    std::string gettenkhuvuc() const;
    void setmakhuvuc(std::string makhuvuc);
    void settenkhuvuc(std::string tenkhuvuc);
    bool hople() const;
};
#endif