#ifndef DAT_BAN_SERVICE_H
#define DAT_BAN_SERVICE_H
#include <string>
#include <vector>
#include "../oop/DatBan.h"
#include "../oop/Ban.h"

class DatBanService{
private:
    mutable std::vector<DatBan> danhsachdatban;
    bool napdanhsachtext() const;
    bool ghidanhsachtext() const;
public:
    bool themdatban(const DatBan& datban);
    bool huydatban(const std::string& madatban);
    bool xacnhanthucoc(const std::string& madatban);
    bool xacnhankhachden(const std::string& madatban);
    bool hoanthanhdatban(const std::string& madatban);
    bool capnhattrangthaitheothoigian();
    bool chuyenbantext(const std::string& madatban, const std::string& mabanmoi);
    const DatBan* timdatban(const std::string& madatban) const;
    const std::vector<DatBan>& getdanhsachdatban() const;
    std::string taomadatban(int dodai = 6) const;
std::vector<Ban> laydanhsachbankhongtrunglich();
void xulygoiban(int sokhach);
};
#endif
