#ifndef KHU_VUC_SERVICE_H
#define KHU_VUC_SERVICE_H
#include <string>
#include <vector>
#include "../oop/KhuVuc.h"

class KhuVucService{
private:
    mutable std::vector<KhuVuc> danhsachkhuvuc;
    bool napdanhsachtext() const;
    bool ghidanhsachtext() const;
public:
    bool themkhuvuc(const KhuVuc& khuvuc);
    bool xoakhuvuc(const std::string& makhuvuc);
    const KhuVuc* timtheoma(const std::string& makhuvuc) const;
    const std::vector<KhuVuc>& getdanhsachkhuvuc() const;
};
#endif
