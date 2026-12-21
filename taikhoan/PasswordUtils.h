#ifndef PASSWORDUTILS_H
#define PASSWORDUTILS_H
#include <QString>

namespace PasswordUtils {
    QString mahoamk(const QString& password);
    bool ktramahoa(const QString& storedValue);
    bool ktranhapmk(const QString& password, const QString& storedValue);
}
#endif
