#ifndef DAT_COC_SERVICE_H
#define DAT_COC_SERVICE_H
#include <string>
#include <vector>
#include "../oop/DatCoc.h"

struct DatCocChoThuInfo {
    std::string madatban;
    std::string makhachhang;
    std::string maban;
    std::string makhuvuc;
    std::string ngaydat;
    std::string giodat;
    long long sotien = 0;
};
class DatCocService{
private:
    mutable std::vector<DatCoc> danhsachdatcoc;
    bool napdanhsachtext() const;
    bool ghidanhsachtext() const;
    std::string taomadatcoc(int dodai = 6) const;
    bool dulieudatcochople(const DatCoc& datcoc) const;
public:
    bool themdatcoc(const DatCoc& datcoc);
    bool xacnhanthucoc(const std::string& madatban);
    bool hoancoc(const std::string& madatban);
    long long mucCocMacDinh() const;
    bool capnhattrangthai(const std::string& madatcoc, const std::string& trangthaimoi);
    bool danhdaumatcoctheoban(const std::string& madatban);
    const DatCoc* timtheodatban(const std::string& madatban) const;
    const std::vector<DatCoc>& getdanhsachdatcoc() const;
    std::vector<DatCocChoThuInfo> getdanhsachchothutiencoc() const;
};
#endif
