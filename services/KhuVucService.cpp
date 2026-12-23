#include "KhuVucService.h"
#include "data/TextFileManager.h"
#include <algorithm>
#include <iostream>
namespace {
bool loadkhuvuc(std::vector<KhuVuc>& ds) {
    std::vector<TextFileManager::Row> rows;
    if (!TextFileManager::read("KhuVuc.txt", rows)) return false;
    ds.clear();
    for (const auto& r : rows) { if (r.size() < 2) return false; ds.emplace_back(r[0], r[1]); }
    return true;
}
}
bool KhuVucService::napdanhsachtext() const { return loadkhuvuc(danhsachkhuvuc); }
bool KhuVucService::ghidanhsachtext() const {
    std::vector<TextFileManager::Row> rows;
    for (const auto& x : danhsachkhuvuc) rows.push_back({x.getmakhuvuc(), x.gettenkhuvuc()});
    return TextFileManager::write("KhuVuc.txt", rows);
}
bool KhuVucService::themkhuvuc(const KhuVuc& x) {
    if (!x.hople() || x.getmakhuvuc().empty() || !napdanhsachtext()) return false;
    if (std::any_of(danhsachkhuvuc.begin(), danhsachkhuvuc.end(), [&](const KhuVuc& a){ return a.getmakhuvuc()==x.getmakhuvuc(); })) return false;
    danhsachkhuvuc.push_back(x); 
    return ghidanhsachtext();
}
bool KhuVucService::xoakhuvuc(const std::string& id) {
    if (!napdanhsachtext()) return false;
    std::vector<TextFileManager::Row> tables;
    if (!TextFileManager::read("Ban.txt", tables)) return false;
    for (const auto& r : tables) if (r.size()>=5 && r[4]==id) return false;
    auto n=danhsachkhuvuc.size();
    danhsachkhuvuc.erase(std::remove_if(danhsachkhuvuc.begin(),danhsachkhuvuc.end(),[&](const KhuVuc& x){return x.getmakhuvuc()==id;}),danhsachkhuvuc.end());
    return n!=danhsachkhuvuc.size() && ghidanhsachtext();
}
const KhuVuc* KhuVucService::timtheoma(const std::string& id) const {
    if(!napdanhsachtext()) return nullptr;
    auto it=std::find_if(danhsachkhuvuc.begin(),danhsachkhuvuc.end(),[&](const KhuVuc& x){return x.getmakhuvuc()==id;});
    return it==danhsachkhuvuc.end()?nullptr:&*it;
}
const std::vector<KhuVuc>& KhuVucService::getdanhsachkhuvuc() const { if(!napdanhsachtext()) danhsachkhuvuc.clear(); return danhsachkhuvuc; }
