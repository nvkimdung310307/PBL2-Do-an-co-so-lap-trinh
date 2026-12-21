#include "PasswordUtils.h"
#include <QStringList>
#include <QCryptographicHash>
#include <QRandomGenerator>
#include <QByteArray>

namespace {
const int solanlap = 150000;
const int dodai_key = 32;
const char* tiento = "pbkdf2-sha256";
QByteArray hmacSha256(const QByteArray& key, const QByteArray& message){
    const int kthuocblock = 64;
    QByteArray k = key;
    if (k.size() > kthuocblock)
        k = QCryptographicHash::hash(k, QCryptographicHash::Sha256);
    if (k.size() < kthuocblock)
        k.append(QByteArray(kthuocblock - k.size(), '\0'));
    QByteArray khoitrong(kthuocblock, '\0');
    QByteArray khoingoai(kthuocblock, '\0');
    for (int i = 0; i < kthuocblock; ++i) {
        khoitrong[i] = static_cast<char>(k.at(i) ^ 0x36);
        khoingoai[i] = static_cast<char>(k.at(i) ^ 0x5c);
    }
    const QByteArray hashtrong = QCryptographicHash::hash(khoitrong + message, QCryptographicHash::Sha256);
    return QCryptographicHash::hash(khoingoai + hashtrong, QCryptographicHash::Sha256);
}
QByteArray pbkdf2(const QByteArray& password, const QByteArray& salt, int solanlap){
    QByteArray block = salt;
    block.append(QByteArray::fromHex("00000001"));
    QByteArray u = hmacSha256(password, block);
    QByteArray ketqua = u;
    for (int i = 1; i < solanlap; ++i) {
        u = hmacSha256(password, u);
        for (int j = 0; j < ketqua.size(); ++j)
            ketqua[j] = static_cast<char>(ketqua.at(j) ^ u.at(j));
    }
    return ketqua.left(dodai_key);
}
bool ktradodaichuoi(const QByteArray& a, const QByteArray& b){
    if (a.size() != b.size()) return false;
    unsigned char chenhlech = 0;
    for (int i = 0; i < a.size(); ++i)
        chenhlech =chenhlech | static_cast<unsigned char>(a.at(i) ^ b.at(i));
    return chenhlech == 0;
}
}
namespace PasswordUtils {
QString mahoamk(const QString& password){
    QByteArray salt(16, '\0');
    for (int i = 0; i < salt.size(); i += 4) {
        const quint32 gtrngaunhien = QRandomGenerator::system()->generate();
        for (int j = 0; j < 4 && i + j < salt.size(); ++j)
            salt[i + j] = static_cast<char>((gtrngaunhien >> (j * 8)) & 0xff);
    }
    const QByteArray danxuat = pbkdf2(password.toUtf8(), salt, solanlap);
    return QString("%1$%2$%3$%4")
        .arg(QString::fromLatin1(tiento))
        .arg(solanlap)
        .arg(QString::fromLatin1(salt.toBase64()))
        .arg(QString::fromLatin1(danxuat.toBase64()));
}
bool ktramahoa(const QString& luugtr){
    return luugtr.startsWith(QString::fromLatin1(tiento) + "$", Qt::CaseSensitive);
}
bool ktranhapmk(const QString& password, const QString& luugtr){
    if (!ktramahoa(luugtr)) return password == luugtr; 
    const QStringList thanhphan = luugtr.split('$');
    if (thanhphan.size() != 4 || thanhphan[0] != QString::fromLatin1(tiento)) return false;
    bool hople = false;
    const int solanlap = thanhphan[1].toInt(&hople);
    if (!hople || solanlap < 10000 || solanlap > 1000000) return false;
    const QByteArray salt = QByteArray::fromBase64(thanhphan[2].toLatin1());
    const QByteArray kqdukien = QByteArray::fromBase64(thanhphan[3].toLatin1());
    if (salt.size() < 8 || kqdukien.size() != dodai_key) return false;
    const QByteArray kquathucte = pbkdf2(password.toUtf8(), salt, solanlap);
    return ktradodaichuoi(kquathucte, kqdukien);
}
}
