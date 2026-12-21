#pragma once
#include <iostream>
#include <string>
#include "../services/BanService.h"
#include "../services/DatBanService.h"
using namespace std;

class ChuyenBanService {
private:
    BanService& banservice;
    DatBanService& datbanservice;
public:
    ChuyenBanService(BanService& banservice, DatBanService& datbanservice );
    bool ChuyenBan(const string& madatban, const string& mabanmoi);
};
