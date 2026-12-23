#pragma once
#include <vector>
#include "../oop/Ban.h" 

class ChienLuocChonBan {
public:
    virtual ~ChienLuocChonBan() = default;
    virtual std::vector<Ban> tinhtoangoi(const std::vector<Ban>& danhsachbantrong, int sokhach) = 0;
};
class ChienLuocMacDinh : public ChienLuocChonBan {
public:
    std::vector<Ban> tinhtoangoi(const std::vector<Ban>& danhsachbantrong, int sokhach) override;
};
class ChienLuocTietKiemCho : public ChienLuocChonBan {
public:
    std::vector<Ban> tinhtoangoi(const std::vector<Ban>& danhsachbantrong, int sokhach) override;
};
class ChienLuocKhongGianRong : public ChienLuocChonBan {
public:
    std::vector<Ban> tinhtoangoi(const std::vector<Ban>& danhsachbantrong, int sokhach) override;
};