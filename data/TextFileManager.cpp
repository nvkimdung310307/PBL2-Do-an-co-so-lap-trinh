#include "data/TextFileManager.h"
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QByteArray>
#include <QSaveFile>
#include <QTextStream>
#include <QStringList>
#include <utility>
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
#include <QStringConverter>
#endif

namespace {
    QString tuchuoikitu(const std::string& chuoi) {
        return QString::fromUtf8(chuoi.data(), static_cast<int>(chuoi.size()));
    }
    std::string sangchuoikitu(const QString& chuoi) {
        const QByteArray mangbyte = chuoi.toUtf8();
        return std::string(mangbyte.constData(), static_cast<size_t>(mangbyte.size()));
    }
    void caidatutf8(QTextStream& luong) {
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        luong.setCodec("UTF-8");
#else
        luong.setEncoding(QStringConverter::Utf8);
#endif
    }
    QString mahoakitutrong(const QString& giatri) {
        QString ketqua;
        ketqua.reserve(giatri.size());
        for (QChar kitu : giatri) {
            if (kitu == QLatin1Char('\\')) ketqua += QStringLiteral("\\\\");
            else if (kitu == QLatin1Char('|')) ketqua += QStringLiteral("\\p");
            else if (kitu == QLatin1Char('\n')) ketqua += QStringLiteral("\\n");
            else if (kitu == QLatin1Char('\r')) ketqua += QStringLiteral("\\r");
            else ketqua += kitu;
        }
        return ketqua;
    }
    QString giaimakitutrong(const QString& giatri) {
        QString ketqua;
        ketqua.reserve(giatri.size());
        for (int i = 0; i < giatri.size(); ++i) {
            const QChar kitu = giatri.at(i);
            if (kitu == QLatin1Char('\\') && i + 1 < giatri.size()) {
                const QChar tieptheo = giatri.at(i + 1);
                if (tieptheo == QLatin1Char('\\')) { ketqua += QLatin1Char('\\'); ++i; continue; }
                if (tieptheo == QLatin1Char('p')) { ketqua += QLatin1Char('|'); ++i; continue; }
                if (tieptheo == QLatin1Char('n')) { ketqua += QLatin1Char('\n'); ++i; continue; }
                if (tieptheo == QLatin1Char('r')) { ketqua += QLatin1Char('\r'); ++i; continue; }
            }
            ketqua += kitu;
        }
        return ketqua;
    }
    QStringList tachchuoi(const QString& dong) {
        QStringList mangcacphan;
        QString phantu;
        bool dangboqua = false;
        for (QChar kitu : dong) {
            if (dangboqua) {
                phantu += QLatin1Char('\\');
                phantu += kitu;
                dangboqua = false;
            } else if (kitu == QLatin1Char('\\')) {
                dangboqua = true;
            } else if (kitu == QLatin1Char('|')) {
                mangcacphan.push_back(giaimakitutrong(phantu));
                phantu.clear();
            } else {
                phantu += kitu;
            }
        }
        if (dangboqua) phantu += QLatin1Char('\\');
        mangcacphan.push_back(giaimakitutrong(phantu));
        return mangcacphan;
    }
}
std::string textfilemanager::thumucdulieu() {
#ifndef APP_DATA_DIR
#error "APP_DATA_DIR must be defined by CMake to select the single TXT data directory."
#endif
    const QString duongdangoc = QString::fromUtf8(APP_DATA_DIR);
    const QString duongdantuyetdoi = QDir::cleanPath(QFileInfo(duongdangoc).absoluteFilePath());
    QDir().mkpath(duongdantuyetdoi);
    return sangchuoikitu(duongdantuyetdoi);
}
std::string textfilemanager::duongdanfile(const std::string& tenfile) {
    const QString tenthucte = QFileInfo(tuchuoikitu(tenfile)).fileName();
    const QDir goc(tuchuoikitu(thumucdulieu()));
    return sangchuoikitu(goc.filePath(tenthucte));
}
bool textfilemanager::docfile(const std::string& tenfile, std::vector<std::vector<std::string>>& mangdulieu) {
    loicuicung.clear();
    mangdulieu.clear();
    QFile file(tuchuoikitu(duongdanfile(tenfile)));
    if (!file.exists()) return true;
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        loicuicung = QStringLiteral("Không mở được %1: %2").arg(file.fileName(), file.errorString());
        return false;
    }
    QTextStream luongvao(&file);
    caidatutf8(luongvao);
    while (!luongvao.atEnd()) {
        const QString dong = luongvao.readLine();
        if (dong.isEmpty()) continue;
        const QStringList cacphan = tachchuoi(dong);
        std::vector<std::string> hang;
        hang.reserve(static_cast<size_t>(cacphan.size()));
        for (const QString& phan : cacphan) hang.push_back(sangchuoikitu(phan));
        mangdulieu.push_back(std::move(hang));
    }
    if (luongvao.status() != QTextStream::Ok) {
        loicuicung = QStringLiteral("Lỗi đọc dữ liệu từ %1.").arg(file.fileName());
        return false;
    }
    return true;
}
bool textfilemanager::ghifile(const std::string& tenfile, const std::vector<std::vector<std::string>>& mangdulieu) {
    loicuicung.clear();
    const QString duongdan = tuchuoikitu(duongdanfile(tenfile));
    if (!QDir().mkpath(QFileInfo(duongdan).absolutePath())) {
        loicuicung = QStringLiteral("Không tạo được thư mục dữ liệu: %1").arg(QFileInfo(duongdan).absolutePath());
        return false;
    }
    QSaveFile file(duongdan);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        loicuicung = QStringLiteral("Không mở được file để ghi %1: %2").arg(duongdan, file.errorString());
        return false;
    }
    QTextStream luongra(&file);
    caidatutf8(luongra);
    for (const auto& hang : mangdulieu) {
        for (size_t i = 0; i < hang.size(); ++i) {
            if (i) luongra << QLatin1Char('|');
            luongra << mahoakitutrong(tuchuoikitu(hang[i]));
        }
        luongra << QLatin1Char('\n');
    }
    luongra.flush();
    if (luongra.status() != QTextStream::Ok) {
        loicuicung = QStringLiteral("Lỗi ghi dữ liệu vào %1.").arg(duongdan);
        file.cancelWriting();
        return false;
    }
    if (!file.commit()) {
        loicuicung = QStringLiteral("Không thể hoàn tất ghi file %1: %2").arg(duongdan, file.errorString());
        return false;
    }
    return true;
}
QString textfilemanager::layloicuicung() {
    return loicuicung;
}
class lopboctam : public textfilemanager {
public:
    std::string laythumuc() { return thumucdulieu(); }
    std::string layduongdan(const std::string& tenfile) { return duongdanfile(tenfile); }
    bool doc(const std::string& tenfile, std::vector<std::vector<std::string>>& mangdulieu) { return docfile(tenfile, mangdulieu); }
    bool ghi(const std::string& tenfile, const std::vector<std::vector<std::string>>& mangdulieu) { return ghifile(tenfile, mangdulieu); }
};
static lopboctam doituongtam;
std::string TextFileManager::dataDirectory() {
    return doituongtam.laythumuc();
}
std::string TextFileManager::filePath(const std::string& fileName) {
    return doituongtam.layduongdan(fileName);
}
bool TextFileManager::read(const std::string& fileName, std::vector<Row>& rows) {
    return doituongtam.doc(fileName, rows);
}
bool TextFileManager::write(const std::string& fileName, const std::vector<Row>& rows) {
    return doituongtam.ghi(fileName, rows);
}
QString TextFileManager::lastError() {
    return doituongtam.layloicuicung();
}
QString TextFileManager::lastErrorMessage() {
    return doituongtam.layloicuicung();
}