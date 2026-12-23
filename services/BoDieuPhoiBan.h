#pragma once
#include <vector>
#include "ChienLuocChonBan.h"

class BoDieuPhoiBan {
private:
    ChienLuocChonBan* chienluochientai; 
public:
    BoDieuPhoiBan(); 
    void thietlapchienluoc(ChienLuocChonBan* chienluoc);
    std::vector<Ban> laydanhsachbangoi(const std::vector<Ban>& danhsachbantrong, int sokhach);
};