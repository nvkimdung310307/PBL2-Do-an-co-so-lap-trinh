#include "widgets/common/RestaurantWindowFactory.h"
#include <QMainWindow>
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
#include <QFileInfo>
#include <QPixmap>
#include <QDir>
#include <QFile>
#include <QFileDialog>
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
#include <QScrollBar>
#include <QSizePolicy>
#include <exception>
#include <QTimer>
#include <QMap>
#include <QSet>
#include <memory>
#include <QVariant>
#include <QObject>
#include <functional>
#include <utility>
#include <vector>
#include <string>
#include <algorithm>
#include <QStringList>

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
#include "services/BaoCaoService.h"

RestaurantWindow::RestaurantWindow(const QString &username, const QString &role, std::function<void()> logoutCallback): user(username), userRole(role), onLogout(std::move(logoutCallback)) {
    setWindowTitle("Quản lý nhà hàng | Admin & Nhân viên");
    resize(1440, 900);
    setMinimumSize(1120, 720);
    setStyleSheet(appStyleSheet());
    auto *root = new QWidget; root->setObjectName("root");
    setCentralWidget(root);
    auto *outer = new QHBoxLayout(root);
    outer->setContentsMargins(18, 18, 18, 18);
    outer->setSpacing(18);
    auto *side = new QFrame; side->setObjectName("sidebar"); side->setFixedWidth(218);
    shadow(side);
    auto *sl = new QVBoxLayout(side);
    sl->setContentsMargins(14, 20, 14, 16);
    sl->setSpacing(7);
    struct MenuEntry { int page; const char *title; };
    const MenuEntry adminMenu[] = { {0, "🏠   Trang chủ"}, {3, "📋  Doanh thu"},{4, "💳  Thanh toán"}, {2, "🧑‍🍳  Nhân viên"},};
    const MenuEntry orderMenu[] = {{0, "🏡   Trang chủ"}, {1, "📅   Đặt bàn"}, };
    navButtons.fill(nullptr, 6);
    auto addMenuEntry = [this, sl](int page, const QString &title) {
        auto *b = new QPushButton(title);
        b->setObjectName("nav");
        b->setProperty("active", page == 0);
        b->setCursor(Qt::PointingHandCursor);
        sl->addWidget(b);
        navButtons[page] = b;
        connect(b, &QPushButton::clicked, this, [this, page] { showPage(page); });
    };
    if (userRole == "Admin") {
        for (const auto &entry : adminMenu) addMenuEntry(entry.page, QString::fromUtf8(entry.title));
    } else {
        for (const auto &entry : orderMenu) addMenuEntry(entry.page, QString::fromUtf8(entry.title));
    }
    sl->addStretch();
    outer->addWidget(side);
    auto *right = new QWidget;
    auto *rv = new QVBoxLayout(right);
    rv->setContentsMargins(0, 0, 0, 0);
    rv->setSpacing(16);
    auto *top = new QHBoxLayout;
    auto *profile = new QLabel("●   " + user + "   -   " + (role == "Admin" ? QString("Quản trị viên") : QString("Phục Vụ")));
    profile->setStyleSheet("background:#EAF2E8;border-radius:12px;padding:12px;color:#000000;font-weight:600;");
    top->addWidget(profile);
    auto *logoutButton = new QPushButton("Đăng xuất");
    logoutButton->setObjectName("soft");
    logoutButton->setCursor(Qt::PointingHandCursor);
    top->addWidget(logoutButton);
    connect(logoutButton, &QPushButton::clicked, this, [this] {
        if (QMessageBox::question(this, "Đăng xuất", "Bạn có chắc chắn muốn đăng xuất khỏi tài khoản này?", QMessageBox::Yes | QMessageBox::No, QMessageBox::No) == QMessageBox::Yes) {
            hide();
            if (onLogout) onLogout();
        }
    });
    rv->addLayout(top);
    auto *bookingStatusTimer = new QTimer(this);
    bookingStatusTimer->setInterval(30000);
    connect(bookingStatusTimer, &QTimer::timeout, this, [this]() {
        DatBanService().capnhattrangthaitheothoigian();
        if (pages && pages->currentIndex() == 0 && refreshDashboard) refreshDashboard();
    });
    bookingStatusTimer->start();
    pages = new QStackedWidget;
    pages->setObjectName("functionPages");
    pages->setStyleSheet("QStackedWidget#functionPages{background:#F5F0E4;border:0;} QStackedWidget#functionPages > QWidget{background:#F5F0E4;color:#000000;}");
    pageInitialized.fill(false, 6);
    pages->addWidget(makeDashboard());
    pageInitialized[0] = true;
    for (int pageIndex = 1; pageIndex < 6; ++pageIndex) {
        pages->addWidget(new QWidget);
    }
    refreshDashboard = [this]() {
        if (!pages || pages->count() == 0) return;
        const int currentIndex = pages->currentIndex();
        QWidget *currentPage = pages->currentWidget();
        QWidget *oldDashboard = pages->widget(0);
        QWidget *newDashboard = makeDashboard();
        QWidget *oldWidget = pages->widget(0);
if (oldWidget) {
    pages->removeWidget(oldWidget);
    oldWidget->deleteLater();
}
pages->insertWidget(0, newDashboard);
pages->setCurrentIndex(0);
        pageInitialized[0] = true;
        if (currentPage && currentPage != oldDashboard)
            pages->setCurrentWidget(currentPage);
        else
            pages->setCurrentWidget(newDashboard);
          };
    pageScroll = new QScrollArea;
    pageScroll->setObjectName("pageScroll");
    pageScroll->setWidgetResizable(true);
    pageScroll->setFrameShape(QFrame::NoFrame);
    pageScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    pageScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    pageScroll->setStyleSheet(
        "QScrollArea#pageScroll{background:#F5F0E4;border:0;}"
        "QScrollArea#pageScroll QWidget#qt_scrollarea_viewport{background:#F5F0E4;}"
        "QScrollBar:vertical{width:12px;background:#EAF2E8;margin:2px;border-radius:6px;}"
        "QScrollBar::handle:vertical{background:#A8C8AA;min-height:28px;border-radius:6px;}"
        "QScrollBar::handle:vertical:hover{background:#7EAD89;}"
        "QScrollBar::add-line:vertical,QScrollBar::sub-line:vertical{height:0;}"
    );
    pages->setMinimumSize(0, 0);
    pages->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    pageScroll->setWidget(pages);
    if (pages->currentIndex() == 0) {
        pageScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        pageScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    }
    rv->addWidget(pageScroll, 1);
    outer->addWidget(right, 1);
}
QWidget *RestaurantWindow::makeSettlementPage() {
    auto *w = new QWidget;
    auto *v = createPageTemplate(w);
    auto *heading = new QHBoxLayout;
    heading->addWidget(label("Quyết toán hóa đơn & tiền cọc", "pageTitle"));
    heading->addStretch();
    // Quan ly nhanh anh QR ngan hang ngay tren trang quyet toan.
    auto *addBankQR = new QPushButton("＋ QR"); addBankQR->setObjectName("soft");
    auto *removeBankQR = new QPushButton("－ QR"); removeBankQR->setObjectName("soft"); removeBankQR->setStyleSheet("QPushButton#soft{background:#C96F68;}");
    addBankQR->setToolTip("Thêm hoặc thay ảnh QR ngân hàng");
    removeBankQR->setToolTip("Xóa ảnh QR ngân hàng đã cấu hình");
    addBankQR->setFixedSize(68, 34); removeBankQR->setFixedSize(68, 34);
    auto *qrThumb = new QLabel;
    qrThumb->setFixedSize(68, 68);
    qrThumb->setAlignment(Qt::AlignCenter);
    qrThumb->setToolTip("Ảnh QR ngân hàng hiện tại");
    qrThumb->setStyleSheet("background:#FFFFFF;border:1px solid #DCEADD;border-radius:6px;padding:2px;");
    auto refreshQRThumb = [qrThumb, qrConfigPath = QString::fromUtf8(APP_DATA_DIR) + "/BankQRPath.txt"]() {
        QFile cfg(qrConfigPath); QString saved;
        if (cfg.open(QIODevice::ReadOnly | QIODevice::Text)) saved = QString::fromUtf8(cfg.readAll()).trimmed();
        QPixmap pix(saved);
        if (saved.isNull() || pix.isNull()) { qrThumb->setPixmap(QPixmap()); qrThumb->setText("QR"); }
        else { qrThumb->setText(QString()); qrThumb->setPixmap(pix.scaled(qrThumb->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation)); }
    };
    refreshQRThumb();
    auto *refresh = new QPushButton("↻ Làm mới lịch"); refresh->setObjectName("soft");
    auto *confirm = new QPushButton("✓ Quyết toán và hoàn tất"); confirm->setObjectName("primary");
    heading->addWidget(qrThumb);
    heading->addWidget(addBankQR);
    heading->addWidget(removeBankQR);
    heading->addWidget(refresh);
    heading->addWidget(confirm);
    v->addLayout(heading);

    const QString qrBase = QString::fromUtf8(APP_DATA_DIR);
    const QString qrConfigPath = qrBase + "/BankQRPath.txt";
    auto verifyAdminPassword = [this]() -> bool {
        bool ok = false;
        const QString entered = QInputDialog::getText(this, "Xác thực Admin", "Nhập lại mật khẩu Admin:", QLineEdit::Password, QString(), &ok);
        if (!ok || entered.isEmpty()) return false;
        TaiKhoanService accountService;
        DangNhapService loginService(accountService);
        const TaiKhoan *account = loginService.dangnhap(user.toStdString(), entered.toStdString());
        if (!account || QString::fromUtf8(account->getvaitro().c_str()).compare("Admin", Qt::CaseInsensitive) != 0) {
            showCornerToast(this, "Mật khẩu không đúng hoặc tài khoản không phải Admin.", false);
            return false;
        }
        return true;
    };
    QObject::connect(addBankQR, &QPushButton::clicked, w, [this, verifyAdminPassword, qrBase, qrConfigPath, refreshQRThumb]() {
        const QString source = QFileDialog::getOpenFileName(this, "Chọn ảnh QR ngân hàng", QString(), "Ảnh (*.png *.jpg *.jpeg *.bmp)");
        if (source.isEmpty() || !verifyAdminPassword()) return;
        QDir().mkpath(qrBase);
        const QString target = qrBase + "/BankQR." + QFileInfo(source).suffix().toLower();
        const QString temporary = target + ".tmp";
        QFile::remove(temporary);
        if (!QFile::copy(source, temporary)) { showCornerToast(this, "Không lưu được ảnh QR.", false); return; }
        QFile oldConfig(qrConfigPath); QString oldImage;
        if (oldConfig.open(QIODevice::ReadOnly | QIODevice::Text)) oldImage = QString::fromUtf8(oldConfig.readAll()).trimmed();
        QFile::remove(target);
        if (!QFile::rename(temporary, target)) { QFile::remove(temporary); showCornerToast(this, "Không thể lưu ảnh QR.", false); return; }
        QFile cfg(qrConfigPath);
        if (!cfg.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) { showCornerToast(this, "Không lưu được cấu hình QR.", false); return; }
        cfg.write(target.toUtf8()); cfg.close();
        if (!oldImage.isEmpty() && oldImage != target) QFile::remove(oldImage);
        showCornerToast(this, "Đã cập nhật QR ngân hàng.", true);
        refreshQRThumb();
    });
    QObject::connect(removeBankQR, &QPushButton::clicked, w, [this, verifyAdminPassword, qrConfigPath, refreshQRThumb]() {
        QFile cfg(qrConfigPath); QString saved;
        if (cfg.open(QIODevice::ReadOnly | QIODevice::Text)) saved = QString::fromUtf8(cfg.readAll()).trimmed();
        if (saved.isEmpty()) { showCornerToast(this, "Chưa có QR ngân hàng để xóa.", false); return; }
        if (QMessageBox::question(this, "Xóa QR ngân hàng", "Bạn muốn xóa ảnh QR đã cấu hình?", QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes) return;
        if (!verifyAdminPassword()) return;
        QFile::remove(saved); QFile::remove(qrConfigPath);
        showCornerToast(this, "Đã xóa QR ngân hàng.", true);
        refreshQRThumb();
    });

    auto *depositPanel = panel();
    auto *depositLayout = new QVBoxLayout(depositPanel);
    auto *depositTitle = new QHBoxLayout;
    depositTitle->addWidget(label("Xác nhận thu tiền cọc", "sectionTitle"));
    depositTitle->addStretch();
    auto *depositRefresh = new QPushButton("↻ Làm mới"); depositRefresh->setObjectName("soft");
    auto *depositConfirm = new QPushButton("✓ Xác nhận đã thu cọc"); depositConfirm->setObjectName("primary");
    depositTitle->addWidget(depositRefresh);
    depositTitle->addWidget(depositConfirm);
    depositLayout->addLayout(depositTitle);
    auto *depositTable = new QTableWidget(0, 7);
    depositTable->setHorizontalHeaderLabels({"Mã lượt", "Khách hàng", "Bàn", "Ngày đến", "Giờ đến", "Số tiền cọc", "Thời điểm tạo"});
    depositTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    depositTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    depositTable->setSelectionMode(QAbstractItemView::SingleSelection);
    depositTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    depositTable->verticalHeader()->setVisible(false);
    depositLayout->addWidget(depositTable);
    auto loadDeposits = [depositTable]() {
        DatBanService().capnhattrangthaitheothoigian();
        depositTable->setRowCount(0);
        const auto pending = DatCocService().getdanhsachchothutiencoc();
        for (const auto &item : pending) {
            const int row = depositTable->rowCount();
            depositTable->insertRow(row);
            const QString id = QString::fromStdString(item.madatban);
            const QStringList values = {id, GiaoDienDataService::customername(QString::fromStdString(item.makhachhang)),
                GiaoDienDataService::tablename(QString::fromStdString(item.maban)),
                QString::fromStdString(item.ngaydat), QString::fromStdString(item.giodat),
                QLocale(QLocale::Vietnamese).toString(item.sotien) + " đ", QStringLiteral("Chờ admin xác nhận")};
            for (int c = 0; c < values.size(); ++c) {
                auto *cell = new QTableWidgetItem(values[c]);
                if (c == 0) cell->setData(Qt::UserRole, id);
                depositTable->setItem(row, c, cell);
            }
        }
    };
    QObject::connect(depositRefresh, &QPushButton::clicked, w, loadDeposits);
    QObject::connect(depositConfirm, &QPushButton::clicked, w, [w, depositTable, loadDeposits]() {
        const int row = depositTable->currentRow();
        if (row < 0 || !depositTable->item(row, 0)) {
            showCornerToast(w, "Hãy chọn lượt đặt bàn cần xác nhận thu cọc.", false);
            return;
        }
        const QString id = depositTable->item(row, 0)->data(Qt::UserRole).toString();
        if (QMessageBox::question(w, "Xác nhận thu cọc",
                "Xác nhận admin đã thực nhận tiền cọc của lượt " + id + "?",
                QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes) return;
        if (!DatCocService().xacnhanthucoc(id.toStdString())) {
            showCornerToast(w, "Không thể xác nhận thu cọc. Kiểm tra quyền, mức cọc và trạng thái đặt bàn.", false);
            return;
        }
        showCornerToast(w, "Đã xác nhận thu cọc. Lượt đặt chuyển sang Chờ khách đến.", true);
        loadDeposits();
    });
    loadDeposits();
    v->addWidget(depositPanel);
    auto *search = new QLineEdit;
    search->setPlaceholderText("Tìm mã lượt, khách hàng hoặc bàn...");
    v->addWidget(search);
    auto *table = new QTableWidget(0, 9);
    table->setHorizontalHeaderLabels({"Mã lượt", "Khách hàng", "Bàn", "Thời điểm nhận", "Ngày khách đến", "Giờ khách đến", "Số người", "Tiền cọc", "Trạng thái"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->verticalHeader()->setVisible(false);
    table->setAlternatingRowColors(true);
    v->addWidget(table, 1);
    auto load = [this, table]() {
        table->setRowCount(0);
        GiaoDienDataService::Rows settlements;
        GiaoDienDataService::laylichsuquyettoan(settlements);
        QSet<QString> settledIds;
        for (const auto &r : settlements) if (!r.empty()) settledIds.insert(QString::fromUtf8(r[0].c_str()));
        DatCocService depositService;
        DatBanService bookingService;
        const auto activeBookings = bookingService.getdanhsachdatban();
        for (const auto &b : activeBookings) {
            const QString status = QString::fromUtf8(b.gettrangthai().c_str());
            if (status != QStringLiteral("Đã nhận bàn") && status != QStringLiteral("Da nhan ban") &&
                status != QStringLiteral("Đang sử dụng") && status != QStringLiteral("Dang su dung")) continue;
            const QString bookingId = QString::fromUtf8(b.getmadatban().c_str());
            if (settledIds.contains(bookingId)) continue;
            const QString customerId = QString::fromUtf8(b.getmakh().c_str());
            const QString tableId = QString::fromUtf8(b.getmaban().c_str());
            const QString createdAt = QString::fromUtf8(b.getngaytao().c_str()) + (b.getgiotao().empty() ? QString() : " " + QString::fromUtf8(b.getgiotao().c_str()));     
            qlonglong depositAmount = 0;
            const DatCoc *deposit = depositService.timtheodatban(b.getmadatban());
            if (deposit && (deposit->gettrangthai() == DatCoc::dadatcoc || deposit->gettrangthai() == "Đã đặt cọc"))
                depositAmount = deposit->getsotien();
            const QStringList cells = {
                bookingId,
                GiaoDienDataService::customername(customerId),
                GiaoDienDataService::tablename(tableId),
                createdAt.isEmpty() ? QStringLiteral("Dữ liệu cũ") : createdAt,
                QString::fromUtf8(b.getngaydat().c_str()),
                QString::fromUtf8(b.getgiodat().c_str()),
                QString::number(b.getsonguoi()),
                QLocale(QLocale::Vietnamese).toString(depositAmount) + " đ",
                QStringLiteral("Chờ quyết toán")
            };
            const int row = table->rowCount();
            table->insertRow(row);
            for (int c = 0; c < cells.size(); ++c) {
                auto *item = new QTableWidgetItem(cells[c]);
                if (c == 0) item->setData(Qt::UserRole, bookingId);
                if (c == 7) item->setData(Qt::UserRole, QVariant::fromValue<qlonglong>(depositAmount));
                table->setItem(row, c, item);
            }
            if (!pendingTableId.isEmpty() && tableId == pendingTableId)
                table->selectRow(row);
        }
    };
    QObject::connect(refresh, &QPushButton::clicked, w, load);
    QObject::connect(search, &QLineEdit::textChanged, w, [table](const QString &term) {
        for (int r = 0; r < table->rowCount(); ++r) {
            bool match = term.trimmed().isEmpty();
            for (int c = 0; c < table->columnCount(); ++c)
                if (table->item(r, c) && table->item(r, c)->text().contains(term, Qt::CaseInsensitive)) match = true;
            table->setRowHidden(r, !match);
        }
    });
QObject::connect(confirm, &QPushButton::clicked, w, [w, table, load]() {
        const int row = table->currentRow();
        if (row < 0 || !table->item(row, 0)) {
            showCornerToast(w, ("Chưa chọn lượt" + QStringLiteral(" — ") + "Hãy chọn một lượt đang chờ quyết toán."), false);
            return;
        }
        const QString bookingId = table->item(row, 0)->data(Qt::UserRole).toString();
        const qlonglong depositAmount = table->item(row, 7)->data(Qt::UserRole).toLongLong();
        bool ok = false;
        const qlonglong billAmount = QInputDialog::getInt(w, "Nhập tổng hóa đơn", "Tổng bill của lượt " + bookingId + " (đồng):", 0, 0, 1000000000, 1000, &ok);
        if (!ok) return;
        QStringList paymentMethods = {"Tiền mặt", "Thẻ ngân hàng", "Chuyển khoản (Mã QR)", "Khác"};
        bool methodOk = false;
        QString selectedMethod = QInputDialog::getItem(w, "Phương thức thanh toán", 
                                                       "Chọn phương thức thanh toán cho khoản thu thêm:", 
                                                       paymentMethods, 0, false, &methodOk);
        if (!methodOk) return; 
        const qlonglong amountToUse = std::min(depositAmount, billAmount);
        const qlonglong amountToPay = std::max<qlonglong>(0, billAmount - depositAmount);
        const qlonglong refundAmount = std::max<qlonglong>(0, depositAmount - billAmount);
        qlonglong cashGiven = amountToPay;
        qlonglong changeAmount = 0;
        QString refundAccountNumber;
        if (selectedMethod == QStringLiteral("Tiền mặt") && amountToPay > 0) {
            bool cashOk = false;
            const QString givenText = QInputDialog::getText(w, "Tiền khách đưa",
                QString("Khách cần thanh toán thêm %1 đ.\nNhập số tiền khách đưa (để trống nếu đưa đúng số tiền):")
                    .arg(QLocale(QLocale::Vietnamese).toString(amountToPay)), QLineEdit::Normal, QString(), &cashOk);
            if (!cashOk) return;
            if (givenText.trimmed().isEmpty()) cashGiven = amountToPay;
            else {
                QString digits = givenText; digits.remove(QRegularExpression("[^0-9]"));
                bool valid = false; cashGiven = digits.toLongLong(&valid);
                if (!valid || cashGiven < amountToPay) {
                    showCornerToast(w, "Số tiền khách đưa không hợp lệ hoặc chưa đủ thanh toán.", false); return;
                }
            }
            changeAmount = cashGiven - amountToPay;
            if (changeAmount > 0 && QMessageBox::question(w, "Tiền thối lại",
                QString("Khách cần được thối lại %1 đ. Xác nhận đã trả tiền thối?").arg(QLocale(QLocale::Vietnamese).toString(changeAmount)),
                QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes) return;
        } else if (selectedMethod == QStringLiteral("Chuyển khoản (Mã QR)")) {
            // QR chỉ dùng để thu thêm tiền; tiền cọc dư được hoàn qua STK khách hàng.
            if (amountToPay > 0) {
                QDialog qrDialog(w); qrDialog.setWindowTitle("QR thu tiền khách");
                auto *layout = new QVBoxLayout(&qrDialog);
                auto *amountLabel = new QLabel(QString("<h2>%1 đ</h2>").arg(QLocale(QLocale::Vietnamese).toString(amountToPay)));
                amountLabel->setAlignment(Qt::AlignCenter);
                QLabel *qrImage = new QLabel;
                qrImage->setAlignment(Qt::AlignCenter);
                qrImage->setMinimumSize(280, 280);
                qrImage->setScaledContents(false);
                const QString qrPath = QString::fromUtf8(APP_DATA_DIR) + "/BankQRPath.txt";
                QFile qrConfig(qrPath); QString imagePath;
                if (qrConfig.open(QIODevice::ReadOnly | QIODevice::Text)) imagePath = QString::fromUtf8(qrConfig.readAll()).trimmed();
                QPixmap bankQr(imagePath);
                if (!bankQr.isNull()) qrImage->setPixmap(bankQr.scaled(280, 280, Qt::KeepAspectRatio, Qt::SmoothTransformation));
                else qrImage->setText("Admin chưa thêm mã QR ngân hàng.");
                auto *notice = new QLabel("Quét mã QR ngân hàng đã cấu hình để thanh toán phần bill còn thiếu.");
                notice->setWordWrap(true); notice->setAlignment(Qt::AlignCenter);
                layout->addWidget(amountLabel); layout->addWidget(qrImage); layout->addWidget(notice);
                auto *close = new QPushButton("Đã xử lý / Đóng"); layout->addWidget(close);
                QObject::connect(close, &QPushButton::clicked, &qrDialog, &QDialog::accept);
                qrDialog.exec();
            } else if (refundAmount > 0) {
                bool accountOk = false;
                refundAccountNumber = QInputDialog::getText(w, "Thông tin hoàn cọc",
                    QString("Hoàn %1 đ cho khách. Nhập số tài khoản nhận tiền:").arg(QLocale(QLocale::Vietnamese).toString(refundAmount)),
                    QLineEdit::Normal, QString(), &accountOk).trimmed();
                if (!accountOk) return;
                QString digits = refundAccountNumber;
                digits.remove(QRegularExpression("[^0-9]"));
                if (digits.isEmpty()) {
                    showCornerToast(w, "Số tài khoản không hợp lệ.", false); return;
                }
                refundAccountNumber = digits;
            }
        }
        const QString summary =
            "Tổng hóa đơn: " + QLocale(QLocale::Vietnamese).toString(billAmount) + " đ\n" +
            "Tiền cọc được trừ: " + QLocale(QLocale::Vietnamese).toString(amountToUse) + " đ\n" +
            "Khách cần nộp thêm: " + QLocale(QLocale::Vietnamese).toString(amountToPay) + " đ\n" +
            "Tiền hoàn lại: " + QLocale(QLocale::Vietnamese).toString(refundAmount) + " đ\n" +
            "Phương thức TT: " + selectedMethod + "\n" +
            (selectedMethod == QStringLiteral("Tiền mặt") && amountToPay > 0 ? "Tiền khách đưa: " + QLocale(QLocale::Vietnamese).toString(cashGiven) + " đ\nThối lại: " + QLocale(QLocale::Vietnamese).toString(changeAmount) + " đ\n" : QString()) +
            (selectedMethod == QStringLiteral("Chuyển khoản (Mã QR)") && refundAmount > 0 ? "STK hoàn tiền: " + refundAccountNumber + "\n" : QString()) +
            "\nXác nhận đã thu đủ tiền và hoàn tất quyết toán?";
        if (QMessageBox::question(w, "Xác nhận quyết toán", summary, QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes) return;
        GiaoDienDataService::Rows rows;
        if (!GiaoDienDataService::laylichsuquyettoan(rows)) {
            showCornerToast(w, ("Lỗi dữ liệu" + QStringLiteral(" — ") + "Không đọc được lịch sử quyết toán."), false);
            return;
        }
        for (const auto &r : rows) {
            if (!r.empty() && r[0] == bookingId.toStdString()) {
                showCornerToast(w, ("Đã quyết toán" + QStringLiteral(" — ") + "Lượt này đã có bản ghi quyết toán, không thể trừ cọc lần nữa."), false);
                load();
                return;
            }
        }
        const QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
        rows.push_back({bookingId.toStdString(), std::to_string(billAmount), std::to_string(amountToUse), std::to_string(amountToPay), std::to_string(refundAmount), timestamp.toStdString()});
        if (!GiaoDienDataService::luulichsuquyettoan(rows)) {
            showCornerToast(w, ("Không lưu được" + QStringLiteral(" — ") + "Không thể lưu lịch sử quyết toán. Chưa hoàn tất lượt đặt."), false);
            return;
        }
        if (!DatBanService().hoanthanhdatban(bookingId.toStdString())) {
            showCornerToast(w, ("Cần kiểm tra" + QStringLiteral(" — ") + "Đã lưu quyết toán nhưng không thể cập nhật lượt đặt thành hoàn thành. Không thực hiện quyết toán lại; cần kiểm tra dữ liệu."), false);
            load();
            return;
        }
        showCornerToast(w, ("Quyết toán thành công" + QStringLiteral(" — ") + summary), true);
        load();
    });
    auto *timer = new QTimer(w);
    timer->setInterval(15000);
    QObject::connect(timer, &QTimer::timeout, w, load);
    timer->start();
    load();
    return w;
}
void RestaurantWindow::ensurePageInitialized(int index) {
    if (index <= 0 || index >= 5 || pageInitialized.value(index, false)) return;
    QWidget *page = nullptr;
    switch (index) {
    case 1: page = makeBookingPage(); break;
    case 2: page = makeEmployeePage(); break;
    case 3: page = makeBookingMonitorPage(); break;
    case 4: page = makeSettlementPage(); break;
    default: page = new QWidget; break;
    }
    QWidget *placeholder = pages->widget(index);
    pages->removeWidget(placeholder);
    pages->insertWidget(index, page);
    if (placeholder) placeholder->deleteLater();
    pageInitialized[index] = true;
}
void RestaurantWindow::showPage(int index) {
    const bool adminPageAllowed = userRole.trimmed().compare(QStringLiteral("Admin"), Qt::CaseInsensitive) == 0 &&
        (index == 0 || index == 2 || index == 3 || index == 4);

    if (!adminPageAllowed && !PhanQuyen::coquyentruycaptrang(userRole, index)) {
        QString message = "Vai trò hiện tại không được phép truy cập chức năng này.";
        if (userRole == QStringLiteral("Admin"))
            message = "Admin không được truy cập chức năng phục vụ hoặc thanh toán tại đây.";
        else if (userRole.trimmed().compare(QStringLiteral("PhucVu"), Qt::CaseInsensitive) == 0)
            message = "Phục vụ chỉ được truy cập Trang chủ và Đặt bàn.";
        showCornerToast(this, ("Không đủ quyền truy cập" + QStringLiteral(" — ") + message), false);
        return;
    }
    ensurePageInitialized(index);
    if (index >= 0 && index < pages->count()) pages->setCurrentIndex(index);
       if (pageScroll) {
        pages->setMinimumWidth(0);
        pages->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
        if (pages->currentWidget()) {
            pages->currentWidget()->setMinimumWidth(0);
            pages->currentWidget()->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
        }
        pageScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        pageScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        if (pageScroll->verticalScrollBar()) {
            pageScroll->verticalScrollBar()->setValue(0);
        }
    }
}
QWidget * RestaurantWindow::makeDashboard() {
    auto *w = new QWidget;
    w->setObjectName("dashboardPage");
    w->setMinimumWidth(0);
    w->setStyleSheet("QWidget#dashboardPage{background:#F5F0E4;color:#202820;}");
    auto *root = new QVBoxLayout(w);
    root->setContentsMargins(4, 2, 4, 2);
    root->setSpacing(12);
    root->setAlignment(Qt::AlignTop);
    auto *heading = new QHBoxLayout;
    auto *headingText = new QVBoxLayout;
    headingText->addWidget(label("Chào mừng trở lại, " + user + "!", "pageTitle"));
    headingText->addWidget(label("Cùng quản lý nhà hàng hiệu quả hơn hôm nay", "muted"));
    heading->addLayout(headingText);
    heading->addStretch();
    auto *date = label("📅   " + QDate::currentDate().toString("dd/MM/yyyy"));
    date->setStyleSheet("background:white;border:1px solid #E5ECE2;border-radius:10px;padding:8px 10px;");
    date->setMaximumHeight(44); date->setMinimumWidth(145); date->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    heading->addWidget(date);
    root->addLayout(heading);
    auto *mapPanel = panel();
    auto *mapLayout = new QVBoxLayout(mapPanel);
    auto *mapHeader = new QHBoxLayout;
    mapHeader->addWidget(label("SƠ ĐỒ VÀ TRẠNG THÁI BÀN", "sectionTitle"));
    mapHeader->addStretch();
    mapHeader->addWidget(label("🟢 Trống   🟡 Đã đặt   🔴 Đang sử dụng   ⚪ Bảo trì", "muted"));
    if (userRole == QStringLiteral("Admin")) {
        auto *addArea = new QPushButton("＋ Thêm khu vực"); addArea->setObjectName("primary");
        auto *addTables = new QPushButton("＋ Thêm bàn"); addTables->setObjectName("primary");
        auto *deleteTable = new QPushButton("－ Xóa bàn");deleteTable->setObjectName("soft");deleteTable->setStyleSheet("QPushButton#soft{background:#C96F68;}");
        mapHeader->addWidget(addArea); mapHeader->addWidget(addTables); mapHeader->addWidget(deleteTable);
        auto *deleteArea = new QPushButton("－ Xóa khu vực"); deleteArea->setObjectName("soft");deleteArea->setStyleSheet("QPushButton#soft{background:#C96F68;}");
        mapHeader->addWidget(deleteArea);
        QObject::connect(deleteArea, &QPushButton::clicked, w, [this]() {
            KhuVucService service; QStringList choices, ids;
            for (const auto &a : service.getdanhsachkhuvuc()) { ids << QString::fromUtf8(a.getmakhuvuc().c_str()); choices << QString::fromUtf8(a.gettenkhuvuc().c_str()) + " · " + ids.last(); }
            if (choices.isEmpty()) { showCornerToast(this, "Hiện chưa có khu vực để xóa.", false); return; }
            bool ok = false; QString selected = QInputDialog::getItem(this, "Xóa khu vực", "Chọn khu vực:", choices, 0, false, &ok);
            if (!ok) return; int ix = choices.indexOf(selected); if (ix < 0) return;
            if (QMessageBox::question(this, "Xác nhận xóa khu vực", "Chỉ xóa được khu vực chưa có bàn. Xóa " + selected + "?", QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes) return;
            if (!service.xoakhuvuc(ids[ix].toStdString())) { showCornerToast(this, "Không thể xóa khu vực: khu vực đang có bàn hoặc dữ liệu không hợp lệ.", false); return; }
            showCornerToast(this, "Đã xóa khu vực.", true); if (refreshDashboard) refreshDashboard();
        });
        QObject::connect(addArea, &QPushButton::clicked, w, [this]() {
            bool ok = false; const QString name = QInputDialog::getText(this, "Thêm khu vực", "Tên khu vực:", QLineEdit::Normal, QString(), &ok).trimmed();
            if (!ok || name.isEmpty()) return;
            KhuVucService service; int maxId = 0;
            for (const auto &a : service.getdanhsachkhuvuc()) { const QString id = QString::fromUtf8(a.getmakhuvuc().c_str()); QRegularExpression re("(\\d+)$"); auto m = re.match(id); if (m.hasMatch()) maxId = qMax(maxId, m.captured(1).toInt()); }
            const QString id = QString("KV%1").arg(maxId + 1, 2, 10, QChar('0'));
            if (!service.themkhuvuc(KhuVuc(GiaoDienDataService::utf8(id), GiaoDienDataService::utf8(name)))) { showCornerToast(this, "Không thêm được khu vực.", false); return; }
            showCornerToast(this, "Đã thêm khu vực " + name + ".", true); if (refreshDashboard) refreshDashboard();
        });
        QObject::connect(addTables, &QPushButton::clicked, w, [this]() {
            KhuVucService areas; QStringList labels, ids;
            for (const auto &a : areas.getdanhsachkhuvuc()) { ids << QString::fromUtf8(a.getmakhuvuc().c_str()); labels << QString::fromUtf8(a.gettenkhuvuc().c_str()); }
            if (labels.isEmpty()) { showCornerToast(this, "Hãy thêm khu vực trước.", false); return; }
            bool ok = false; const QString areaName = QInputDialog::getItem(this, "Thêm bàn", "Chọn khu vực:", labels, 0, false, &ok); if (!ok) return;
            const int areaIndex = labels.indexOf(areaName); if (areaIndex < 0) return;
            const int amount = QInputDialog::getInt(this, "Thêm bàn", "Số lượng bàn cần thêm:", 1, 1, 100, 1, &ok); if (!ok) return;
            BanService service; int added = 0;
            for (int i = 0; i < amount; ++i) { const std::string id = service.taomaban(GiaoDienDataService::utf8(ids[areaIndex])); const QString tableId = QString::fromUtf8(id.c_str()); const QString tableName = QString("Bàn %1").arg(tableId.right(3)); if (service.themban(Ban(id, GiaoDienDataService::utf8(tableName), 4, "Trống", GiaoDienDataService::utf8(ids[areaIndex])))) ++added; else break; }
            showCornerToast(this, added == amount ? QString("Đã thêm %1 bàn.").arg(added) : QString("Chỉ thêm được %1/%2 bàn.").arg(added).arg(amount), added == amount); if (refreshDashboard) refreshDashboard();
        });
        QObject::connect(deleteTable, &QPushButton::clicked, w, [this]() {
            BanService service;
            const auto tables = service.getdanhsachban();
            QStringList choices, ids;
            for (const auto &table : tables) {
                const QString id = QString::fromUtf8(table.getmaban().c_str());
                const QString status = QString::fromUtf8(table.gettrangthai().c_str());
                choices << QString("%1 · %2 · %3").arg(id,
                    QString::fromUtf8(table.gettenban().c_str()), status);
                ids << id;
            }
            if (choices.isEmpty()) { showCornerToast(this, "Hiện chưa có bàn để xóa.", false); return; }
            bool ok = false;
            const QString selected = QInputDialog::getItem(this, "Xóa bàn", "Chọn bàn cần xóa:", choices, 0, false, &ok);
            if (!ok) return;
            const int index = choices.indexOf(selected);
            if (index < 0) return;
            if (QMessageBox::question(this, "Xác nhận xóa bàn",
                    "Bạn chắc chắn muốn xóa " + selected + "?\nChỉ xóa được bàn đang trống và không có lượt đặt còn hiệu lực.",
                    QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes) return;
            if (!service.xoaban(ids[index].toStdString())) {
                showCornerToast(this, "Không thể xóa. Bàn phải đang trống và không có lượt đặt đang hoạt động.", false);
                return;
            }
            showCornerToast(this, "Đã xóa bàn " + ids[index] + ".", true);
            if (refreshDashboard) refreshDashboard();
        });
    }
    mapLayout->addLayout(mapHeader);
    QMap<QString, QGridLayout*> areaGrids;
    const auto dashboardTables = BanService().getdanhsachban();
    const auto dashboardBookings = DatBanService().getdanhsachdatban();
    QMap<QString, int> areaCounts;
    for (const auto &t : dashboardTables) ++areaCounts[GiaoDienDataService::areaname(QString::fromUtf8(t.getmakhuvuc().c_str()))];
    int todayBookingCount = 0;
    const QDate today = QDate::currentDate();
    for (const auto &booking : dashboardBookings) {
        const QDate bookingDate = QDate::fromString(QString::fromUtf8(booking.getngaydat().c_str()), "yyyy-MM-dd");
        const QString bookingStatus = QString::fromUtf8(booking.gettrangthai().c_str());
        if (bookingDate == today && GiaoDienDataService::activebooking(bookingStatus))
            ++todayBookingCount;
    }
    auto *todayBookingCard = new QLabel(QString("📅  Tổng lượt đặt bàn hôm nay: %1").arg(todayBookingCount));
    todayBookingCard->setStyleSheet("QLabel{background:#FFFFFF;border:1px solid #DCEADD;border-radius:10px;padding:10px 14px;color:#294735;font-size:14px;font-weight:700;}");
    mapLayout->addWidget(todayBookingCard);
    QMap<QString, int> areaTableIndexes;
    QMap<QString, QString> displayStatuses;
    for (const auto &tableItem : dashboardTables) {
        const QString id = QString::fromUtf8(tableItem.getmaban().c_str());
        const QString name = QString::fromUtf8(tableItem.gettenban().c_str());
        const QString status = QString::fromUtf8(tableItem.gettrangthai().c_str());
        const QString area = GiaoDienDataService::areaname(QString::fromUtf8(tableItem.getmakhuvuc().c_str()));
        
        QString shownStatus = status;
        QString customerInfo;
        QDateTime nearestArrival;
        const QDate today = QDate::currentDate();
        for (const auto &booking : dashboardBookings) {
            if (QString::fromUtf8(booking.getmaban().c_str()) != id) continue;
            const QString bookingStatus = QString::fromUtf8(booking.gettrangthai().c_str());
            const QDate bookingDate = QDate::fromString(QString::fromUtf8(booking.getngaydat().c_str()), "yyyy-MM-dd");
            const QTime bookingTime = QTime::fromString(QString::fromUtf8(booking.getgiodat().c_str()), "HH:mm");
            const QDateTime arrival(bookingDate, bookingTime);
            if (bookingStatus == QStringLiteral("Đã nhận bàn") || bookingStatus == QStringLiteral("Da nhan ban")) {
                if (bookingDate == today) {
                    shownStatus = QStringLiteral("Đang sử dụng");
                    customerInfo = GiaoDienDataService::customername(QString::fromUtf8(booking.getmakh().c_str()));
                    break;
                }
            } else if (GiaoDienDataService::activebooking(bookingStatus) && bookingDate == today &&
                       (!nearestArrival.isValid() || arrival < nearestArrival)) {
                nearestArrival = arrival;
                shownStatus = QStringLiteral("Đã đặt");
                const QString guest = GiaoDienDataService::customername(QString::fromUtf8(booking.getmakh().c_str()));
                const QString arrivalText = bookingDate == today
                    ? QString("Khách đến lúc %1").arg(bookingTime.toString("HH:mm"))
                    : QString("Khách đến %1 lúc %2").arg(bookingDate.toString("dd/MM"), bookingTime.toString("HH:mm"));
                customerInfo = guest + " · " + arrivalText;
            }
        }
        displayStatuses.insert(id, shownStatus);
        QString bg = "#DCEFE0", edge = "#9BC7A5";
        if (shownStatus == "Đã đặt" || shownStatus == "Da dat") { bg = "#FFF0C2"; edge = "#E3C76D"; }
        else if (shownStatus == "Đang sử dụng" || shownStatus == "Dang su dung") { bg = "#F8DADA"; edge = "#DCA2A2"; }
        else if (shownStatus == "Bảo trì" || shownStatus == "Bao tri") { bg = "#E3E5E8"; edge = "#B9BEC4"; }
        if (!areaGrids.contains(area)) {
            auto *areaBox = new QFrame; 
            areaBox->setStyleSheet("QFrame{background:#F8FBF7;border:1px solid #DCEADD;border-radius:10px;}");
            auto *areaLayout = new QVBoxLayout(areaBox); 
            areaLayout->setContentsMargins(8, 6, 8, 8);
            areaLayout->addWidget(label("▦   " + area + "  ·  " + QString::number(areaCounts.value(area)) + " bàn", "sectionTitle"));
            auto *grid = new QGridLayout; grid->setSpacing(7); 
            areaLayout->addLayout(grid);
            mapLayout->addWidget(areaBox); 
            areaGrids.insert(area, grid);
        }
        const int areaIndex = areaTableIndexes.value(area, 0);
        const int gridCol = areaIndex % 4;
        const int gridRow = areaIndex / 4;
        areaTableIndexes[area] = areaIndex + 1;
        auto *tile = new QPushButton(id + " · " + name + "\n" + shownStatus + "  |  " + QString::number(tableItem.getsocho()) + " chỗ" + (!customerInfo.isEmpty() ? QString("\n") + customerInfo : QString()));
        tile->setMinimumHeight(64); 
        tile->setStyleSheet(QString("QPushButton{background:%1;border:1px solid %2;border-radius:8px;color:#243328;font-weight:600;padding:7px;} QPushButton:hover{border:2px solid #4B9B78;}").arg(bg, edge));
        QString bookingNote;
        for (const auto &b : dashboardBookings) {
            if (QString::fromUtf8(b.getmaban().c_str()) == id && QString::fromUtf8(b.getngaydat().c_str()) == QDate::currentDate().toString("yyyy-MM-dd") && GiaoDienDataService::activebooking(QString::fromUtf8(b.gettrangthai().c_str()))) { bookingNote = QString::fromUtf8(b.getghichu().c_str()); break; }
        }
        QObject::connect(tile, &QPushButton::clicked, this, [this, id, name, area, shownStatus, customerInfo, bookingNote, tile]() {
            try {
            QString detail = QString("Bàn: %1 (%2)\nKhu vực: %3\nTrạng thái: %4").arg(name, id, area, shownStatus);
            if (!customerInfo.isEmpty()) detail += "\nKhách đặt: " + customerInfo;
            if (!bookingNote.trimmed().isEmpty()) detail += "\nGhi chú đặt bàn: " + bookingNote;
            bool ok = false;
            if (userRole == "Admin") {
                if (shownStatus == "Đang sử dụng" || shownStatus == "Dang su dung") {
                    pendingTableId = id;
                    showPage(4);
                    return;
                }
                if (shownStatus == "Trống" || shownStatus == "Trong" ||
                    shownStatus == "Bảo trì" || shownStatus == "Bao tri") {
                    const QString next = QInputDialog::getItem(this, "Cập nhật trạng thái bàn",
                        detail + "\n\nChọn trạng thái:", {"Trống", "Bảo trì"},
                        shownStatus == "Bảo trì" || shownStatus == "Bao tri" ? 1 : 0, false, &ok);
                    if (!ok) return;
                    BanService service;
                    if (!service.capnhattrangthai(id.toStdString(), next.toStdString())) {
                        showCornerToast(this, "Không cập nhật được trạng thái bàn.", false);
                        return;
                    }
                    showCornerToast(this, "Đã cập nhật trạng thái bàn.", true);
                    if (refreshDashboard) refreshDashboard();
                    return;
                }
                showCornerToast(this, "Bàn đã có lịch đặt nên không thể đổi trạng thái tại đây.", false);
            } else if (shownStatus == "Đang sử dụng" || shownStatus == "Dang su dung") {
                QString bookingId; int partySize = 0;
                DatBanService bookingService;
                const auto activeBookings = bookingService.getdanhsachdatban();
                for (const auto &booking : activeBookings) {
                    const QString st = QString::fromUtf8(booking.gettrangthai().c_str());
                    if (QString::fromUtf8(booking.getmaban().c_str()) == id && (st == "Đã nhận bàn" || st == "Da nhan ban" || st == "Đang sử dụng" || st == "Dang su dung")) { bookingId = QString::fromUtf8(booking.getmadatban().c_str()); partySize = booking.getsonguoi(); break; }
                }
                if (bookingId.isEmpty()) { showCornerToast(this, "Không tìm thấy lượt phục vụ đang mở của bàn.", false); return; }
                QStringList choices, ids;
                BanService tableService;
                const auto availableTables = tableService.getdanhsachban();
                for (const auto &candidate : availableTables) { const QString targetId = QString::fromUtf8(candidate.getmaban().c_str()); const QString st = QString::fromUtf8(candidate.gettrangthai().c_str()); if (targetId == id || candidate.getsocho() < partySize || (st != "Trống" && st != "Trong")) continue; ids << targetId; choices << QString("%1 · %2 · %3 chỗ").arg(targetId, QString::fromUtf8(candidate.gettenban().c_str())).arg(candidate.getsocho()); }
                if (choices.isEmpty()) { showCornerToast(this, "Không có bàn trống phù hợp để chuyển.", false); return; }
                const QString selected = QInputDialog::getItem(this, "Chuyển bàn", "Chọn bàn đích:", choices, 0, false, &ok); if (!ok) return; const int ix = choices.indexOf(selected); if (ix < 0) return;
                if (QMessageBox::question(this, "Xác nhận chuyển bàn", "Chuyển khách từ " + name + " sang " + selected + "?", QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes) return;
                BanService bs; DatBanService ds; ChuyenBanService transfer(bs, ds);
                if (!transfer.ChuyenBan(bookingId.toStdString(), ids[ix].toStdString())) { showCornerToast(this, "Chuyển bàn thất bại. Kiểm tra quyền chuyển bàn và trạng thái bàn đích.", false); return; }
                showCornerToast(this, "Đã chuyển khách sang " + selected + ".", true); if (refreshDashboard) refreshDashboard();
            } else { showCornerToast(this, detail, true); }
            } catch (const std::exception &e) {
                showCornerToast(this, QString("Không thể thao tác bàn: %1").arg(QString::fromUtf8(e.what())), false);
            } catch (...) {
                showCornerToast(this, "Đã xảy ra lỗi khi thao tác bàn. Dữ liệu chưa được thay đổi nếu chưa có thông báo thành công.", false);
            }
        });
        areaGrids[area]->addWidget(tile, gridRow, gridCol);
    }
    int tableIndex = dashboardTables.size();
    if (tableIndex == 0) mapLayout->addWidget(label("Chưa có dữ liệu bàn.", "muted"));
    mapPanel->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Maximum);
    root->addWidget(mapPanel, 0);
    root->addStretch(1);
    return w;
}
QWidget * RestaurantWindow::makeBookingMonitorPage() {
    auto *w = new QWidget;
    auto *v = createPageTemplate(w);
    addPageHeader(v, "Theo dõi lượt đặt bàn", "Theo dõi đặt bàn và doanh thu theo khoảng thời gian.");
    auto *statsGrid = new QGridLayout;
    statsGrid->setSpacing(10);
    auto makeStatCard = [w](const QString &caption, QLabel **valueOut) {
        auto *card = new QFrame(w);
        card->setStyleSheet("QFrame{background:#fffdf7;border:1px solid #dce8dc;border-radius:10px;}");
        auto *layout = new QVBoxLayout(card);
        layout->setContentsMargins(12, 9, 12, 9);
        auto *title = new QLabel(caption, card);
        title->setStyleSheet("color:#687568;font-size:12px;border:0;");
        auto *value = new QLabel("0", card);
        value->setStyleSheet("color:#294735;font-size:19px;font-weight:700;border:0;");
        layout->addWidget(title);
        layout->addWidget(value);
        *valueOut = value;
        return card;
    };
    QLabel *revenueValue = nullptr, *bookingCount = nullptr, *collectedValue = nullptr;
    statsGrid->addWidget(makeStatCard("Doanh thu", &revenueValue), 0, 0);
    statsGrid->addWidget(makeStatCard("Tổng lượt đặt", &bookingCount), 0, 1);
    statsGrid->addWidget(makeStatCard("Tổng tiền cọc đã thu", &collectedValue), 0, 2);
    v->addLayout(statsGrid);
    auto *tools = new QHBoxLayout;
    auto *period = new QComboBox;
    period->addItems({"Hôm nay", "7 ngày gần nhất", "Tháng này", "Năm nay"});
    auto *search = new QLineEdit;
    search->setPlaceholderText("Tìm tên khách, số điện thoại, mã bàn hoặc mã đặt...");
    auto *refresh = new QPushButton("↻ Làm mới"); refresh->setObjectName("soft");
    tools->addWidget(new QLabel("Lọc theo:"));
    tools->addWidget(period);
    tools->addWidget(search, 1);
    tools->addWidget(refresh);
    v->addLayout(tools);
    auto *table = new QTableWidget(0, 8);
    table->setHorizontalHeaderLabels({"Mã đặt", "Khách hàng", "Điện thoại", "Bàn", "Ngày đến", "Giờ đến", "Số người", "Trạng thái"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->verticalHeader()->setVisible(false);
    v->addWidget(table, 1);
    auto load = [table, period, search, revenueValue, bookingCount, collectedValue]() {
        const QDate today = QDate::currentDate();
        QDate from = today, to = today;
        if (period->currentIndex() == 1) from = today.addDays(-6);
        else if (period->currentIndex() == 2) from = QDate(today.year(), today.month(), 1);
        else if (period->currentIndex() == 3) from = QDate(today.year(), 1, 1);
        const BaoCaoTongQuan report = BaoCaoService().thongke(from, to, search->text());
        table->setRowCount(0);
        for (const auto& item : report.danhsach) {
            const QStringList cells = {item.madatban, item.tenkhach, item.dienthoai,
                item.ban, item.ngay, item.gio, item.songuoi, item.trangthai};
            const int row = table->rowCount();
            table->insertRow(row);
            for (int c = 0; c < cells.size(); ++c)
                table->setItem(row, c, new QTableWidgetItem(cells[c]));
        }
        const auto money = [](long long amount) {
            return QLocale(QLocale::Vietnamese).toString(amount) + " đ";
        };
        revenueValue->setText(money(report.doanhThu));
        bookingCount->setText(QString::number(report.tongluotdat) + " lượt");
        collectedValue->setText(money(report.tiencocdathu));
    };
    QObject::connect(refresh, &QPushButton::clicked, w, load);
    QObject::connect(period, QOverload<int>::of(&QComboBox::currentIndexChanged), w, [load](int) { load(); });
    QObject::connect(search, &QLineEdit::textChanged, w, [load](const QString &) { load(); });
    auto *timer = new QTimer(w);
    timer->setInterval(30000);
    QObject::connect(timer, &QTimer::timeout, w, load);
    timer->start();
    load();
    return w;
}
QWidget *RestaurantWindow::makeGenericPage(const QString &name) {
    auto *w = new QWidget;
    auto *v = createPageTemplate(w);
    addPageHeader(v, name, "Chức năng " + name);
    return w;
}
QMainWindow *createRestaurantWindowForRole(const QString &username, const QString &role, std::function<void()> logoutCallback) {
    return new RestaurantWindow(username, role, std::move(logoutCallback));
}