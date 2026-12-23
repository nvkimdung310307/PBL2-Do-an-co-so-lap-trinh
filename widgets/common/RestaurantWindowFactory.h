#pragma once
#include <QMainWindow>
#include <QString>
#include <QVector>
#include <QWidget>
#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QCheckBox>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QStackedWidget>
#include <QTableWidget>
#include <QToolButton>
#include <QAbstractItemView>
#include <QRegularExpression>
#include <QLocale>
#include <QHeaderView>
#include <QMessageBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QDate>
#include <QDateTime>
#include <QDateEdit>
#include <QTimeEdit>
#include <QComboBox>
#include <QInputDialog>
#include <QGraphicsDropShadowEffect>
#include <QColor>
#include <QTime>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QScrollArea>
#include <QSizePolicy>
#include <QTimer>
#include <QMap>
#include <QSet>
#include <memory>
#include <QVariant>
#include <QObject>
#include <functional>
#include <utility>
#include "taikhoan/TaiKhoanService.h"
#include "taikhoan/DangNhapService.h"
#include "taikhoan/PhanQuyen.h"
#include "oop/TaiKhoan.h"
#include "data/GiaoDienDataService.h"
#include "oop/DatBan.h"
#include "oop/DatCoc.h"
#include "services/DatCocService.h"
#include "oop/KhachHang.h"
#include "oop/NhanVien.h"
#include "services/BanService.h"
#include "services/KhuVucService.h"
#include "services/DatBanService.h"
#include "services/ChuyenBanService.h"
#include "services/KhachHangService.h"
#include "services/NhanVienService.h"
#include "widgets/login/DangNhapWidget.h"
#include "widgets/admin/AdminWidget.h"
#include "widgets/nhanvien/NhanVienWidget.h"
#include <vector>
#include <string>
#include <algorithm>
#include <QStringList>
#include "oop/Ban.h"
#include "widgets/common/AppStyle.h"

inline QLabel *label(const QString &text, const QString &id = QString()) { auto *l = new QLabel(text); if (!id.isEmpty()) l->setObjectName(id); return l; }
inline QFrame *panel() { auto *f = new QFrame; f->setObjectName("panel"); return f; }
inline QVBoxLayout *createPageTemplate(QWidget *page) {
    page->setObjectName("contentPage");
    page->setStyleSheet("QWidget#contentPage{background:transparent;color:#202820;}");
    auto *layout = new QVBoxLayout(page);
    layout->setContentsMargins(14, 12, 14, 12);
    layout->setSpacing(10);
    return layout;
}
inline void addPageHeader(QVBoxLayout *layout, const QString &title,
                          const QString &subtitle = QString()) {
    layout->addWidget(label(title, "pageTitle"));
    if (!subtitle.isEmpty()) layout->addWidget(label(subtitle, "muted"));
}
inline void showCornerToast(QWidget *owner, const QString &message, bool success = true) {
    if (!owner) return;
    if (auto *old = owner->findChild<QLabel*>("cornerToast")) old->deleteLater();
    auto *toast = new QLabel(message, owner);
    toast->setObjectName("cornerToast");
    toast->setWordWrap(true);
    toast->setAlignment(Qt::AlignVCenter | Qt::AlignLeft);
    toast->setMinimumWidth(260);
    toast->setMaximumWidth(380);
    toast->setStyleSheet(QString("QLabel#cornerToast{background:%1;color:white;border:0;border-radius:10px;padding:13px 18px;font-weight:600;}")
        .arg(success ? "#287A45" : "#B93838"));
    toast->adjustSize();
    toast->resize(qMax(280, toast->sizeHint().width()), qMax(54, toast->sizeHint().height()));
    toast->move(qMax(12, owner->width() - toast->width() - 24), 18);
    toast->raise();
    toast->show();
    QTimer::singleShot(3200, toast, [toast]() { toast->deleteLater(); });
}
inline void shadow(QWidget *w) { auto *s = new QGraphicsDropShadowEffect(w); s->setBlurRadius(22); s->setOffset(0, 4); s->setColor(QColor(47, 82, 54, 14)); w->setGraphicsEffect(s); }
namespace RestaurantWindowData {
using UiRows = GiaoDienDataService::Rows;
template <typename T, typename Mapper> inline UiRows mapToUiRows(const std::vector<T>& items, Mapper mapper) { UiRows rows; rows.reserve(items.size()); for (const auto& item : items) rows.push_back(mapper(item)); return rows; }
inline UiRows uiRowsFrom(const std::vector<Ban>& a) { return mapToUiRows(a, [](const Ban& x){ return GiaoDienDataService::Row{x.getmaban(),x.gettenban(),std::to_string(x.getsocho()),x.gettrangthai(),x.getmakhuvuc()}; }); }
inline UiRows uiRowsFrom(const std::vector<KhuVuc>& a) { return mapToUiRows(a, [](const KhuVuc& x){ return GiaoDienDataService::Row{x.getmakhuvuc(),x.gettenkhuvuc()}; }); }
inline UiRows uiRowsFrom(const std::vector<DatBan>& a) { return mapToUiRows(a, [](const DatBan& x){ return GiaoDienDataService::Row{x.getmadatban(),x.getmakh(),x.getmaban(),x.getmanv(),x.getngaydat(),x.getgiodat(),std::to_string(x.getsonguoi()),x.gettrangthai(),x.getghichu(),x.getngaytao(),x.getgiotao()}; }); }
inline UiRows uiRowsFrom(const std::vector<KhachHang>& a) { return mapToUiRows(a, [](const KhachHang& x){ return GiaoDienDataService::Row{x.getmakh(),x.gethoten(),x.getsodienthoai()}; }); }
inline UiRows uiRowsFrom(const std::vector<NhanVien>& a) { return mapToUiRows(a, [](const NhanVien& x){ return GiaoDienDataService::Row{x.getmanv(), x.gethoten(), x.getgioitinh(), x.getngaysinh(), x.getsodienthoai(), x.getemail(), x.getchucvu(), std::to_string(x.getluong()), x.gettrangthai()}; }); }
inline UiRows uiRowsFrom(const std::vector<TaiKhoan>& a) { return mapToUiRows(a, [](const TaiKhoan& x){ return GiaoDienDataService::Row{x.getmatk(),x.gettendangnhap(),x.getmatkhau(),x.getvaitro(),x.getmanv(),x.gettrangthai()}; }); }
}
using RestaurantWindowData::uiRowsFrom;
class RestaurantWindow : public QMainWindow {
public: explicit RestaurantWindow(const QString&, const QString&, std::function<void()>);
private:
 QString user,userRole,pendingTableId; QVector<QPushButton*> navButtons; QVector<bool> pageInitialized; QStackedWidget *pages{}; QScrollArea *pageScroll{}; std::function<void()> onLogout; std::function<void(const QString&)> openTableInPos; std::function<void()> refreshDashboard;
void ensurePageInitialized(int);
 void showPage(int);
 QWidget *makeDashboard();
 QWidget *makeBookingMonitorPage();
 QWidget *makeGenericPage(const QString &name);
 QWidget *makeEmployeePage();
 QWidget *makeBookingPage();
 QWidget *makeTablesPage();
 QWidget *makeSettlementPage();
 QWidget *makePosPage();
};
QMainWindow *createRestaurantWindowForRole(const QString&, const QString&, std::function<void()>);