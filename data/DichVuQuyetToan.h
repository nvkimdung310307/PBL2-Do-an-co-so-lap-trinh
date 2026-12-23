#ifndef DICH_VU_QUYET_TOAN_H
#define DICH_VU_QUYET_TOAN_H
#include "TextFileManager.h"
#include <string>
#include <vector>

struct doituongquyettoan {
    std::string madatban;
    std::string tongbill;
    std::string tiencoc;
    std::string khachnopthem;
    std::string tienhoanlai;
    std::string thoigian;
};
class dichvuquyettoan : public textfilemanager {
public:
    bool laydanhsach(std::vector<doituongquyettoan>& danhsach);
    bool luudanhsach(const std::vector<doituongquyettoan>& danhsach);
};
#endif