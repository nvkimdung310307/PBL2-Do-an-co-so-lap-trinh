#ifndef BAN_SERVICE_H
#define BAN_SERVICE_H
#include <string>
#include <vector>
#include "../oop/Ban.h"

class BanService {
private:
    mutable std::vector<Ban> danhsachban;
    bool napdanhsachtext() const;
    bool ghidanhsachtext() const;
public:
    std::string taomaban(const std::string& makhuvuc) const;
    bool themban(const Ban& ban);
    bool xoaban(const std::string& maban);
    const Ban* timban(const std::string& maban) const;
    const std::vector<Ban>& getdanhsachban() const;
    bool capnhattrangthai(const std::string& maban,
                          const std::string& trangthai);
};
#endif