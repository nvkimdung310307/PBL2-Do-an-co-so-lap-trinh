#ifndef DICH_VU_MUC_COC_H
#define DICH_VU_MUC_COC_H
#include "TextFileManager.h"
#include <string>
#include <vector>

struct doituongmuccoc {
    std::string madatban;
    std::string makhuvuc;
    std::string tiencoc;
};
class dichvumuccoc : public textfilemanager {
public:
    bool laydanhsach(std::vector<doituongmuccoc>& danhsach);
    bool luudanhsach(const std::vector<doituongmuccoc>& danhsach);
    bool chotcoc(const std::string& madatban, const std::string& maban, long long sotien);
};
#endif