#include "widgets/nhanvien/NhanVienWidget.h"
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
#include <QRegularExpressionValidator>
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
#include <QStandardItemModel>
#include <QInputDialog>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QScrollArea>
#include <QSizePolicy>
#include <QTimer>
#include <QMap>
#include <QSet>
#include <memory>
#include <vector>
#include <string>
#include <algorithm>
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
#include "services/chuyenbanService.h"
#include "services/KhachHangService.h"
#include "services/NhanVienService.h"
#include "services/BoDieuPhoiBan.h"
#include "services/ChienLuocChonBan.h"
#include "widgets/login/DangNhapWidget.h"
#include "widgets/admin/AdminWidget.h"
#include "widgets/common/RestaurantWindowFactory.h"

QWidget * RestaurantWindow::makeBookingPage() {
    auto *w = new QWidget;
    auto *v = createPageTemplate(w);
    addPageHeader(v, "Quản lý đặt bàn", "Tạo lượt đặt bàn, chờ admin xác nhận thu cọc");
    auto *f = panel();
    auto *l = new QVBoxLayout(f);
    auto *form = new QGridLayout;
    auto *name = new QLineEdit; name->setPlaceholderText("Tên khách hàng");
    auto *phone = new QLineEdit; phone->setPlaceholderText("Số điện thoại");
    auto *depositInput = new QLineEdit; depositInput->setPlaceholderText("Để trống = mức cọc mặc định 50.000 đ");
    depositInput->setValidator(new QRegularExpressionValidator(QRegularExpression("[0-9]{0,12}"), depositInput));
    const QDateTime defaultArrival = QDateTime::currentDateTime().addSecs(60 * 60);
    auto *date = new QDateEdit(defaultArrival.date()); date->setCalendarPopup(true); date->setMinimumDate(QDate::currentDate());
    auto *time = new QTimeEdit(defaultArrival.time()); time->setDisplayFormat("HH:mm");
    time->setToolTip("Giờ khách dự kiến đến nhà hàng.");
    auto *count = new QSpinBox; count->setRange(1, 30); count->setValue(2);
    auto *tableBox = new QComboBox;
    auto *note = new QLineEdit; note->setPlaceholderText("Ghi chú (không bắt buộc)");
    form->addWidget(label("Khách hàng"), 0, 0);               form->addWidget(name, 1, 0);
    form->addWidget(label("Điện thoại"), 0, 1);               form->addWidget(phone, 1, 1);
    form->addWidget(label("Ngày khách đến"), 2, 0);           form->addWidget(date, 3, 0);
    form->addWidget(label("Giờ khách đến"), 2, 1);            form->addWidget(time, 3, 1);
    form->addWidget(label("Số người"), 4, 0);                 form->addWidget(count, 5, 0);
    form->addWidget(label("Tiền cọc (đ)"), 4, 1);             form->addWidget(depositInput, 5, 1);
    auto *strategyBox = new QComboBox;
    strategyBox->addItem("Chiến lược mặc định (Tìm bàn trống)", 1);
    strategyBox->addItem("Ưu tiên bàn vừa khít số người", 2);
    strategyBox->addItem("Ưu tiên không gian rộng rãi", 3);
    // Đặt lựa chọn chiến lược và bàn phù hợp trên cùng một hàng để biểu mẫu gọn hơn.
    auto *tableChoiceRow = new QHBoxLayout;
    auto *strategyColumn = new QVBoxLayout;
    strategyColumn->addWidget(label("Chiến lược chọn bàn"));
    strategyColumn->addWidget(strategyBox);
    auto *tableColumn = new QVBoxLayout;
    tableColumn->addWidget(label("Bàn phù hợp"));
    tableColumn->addWidget(tableBox);
    tableChoiceRow->addLayout(strategyColumn, 1);
    tableChoiceRow->addLayout(tableColumn, 1);
    form->addLayout(tableChoiceRow, 6, 0, 1, 2);
    form->addWidget(label("Ghi chú"), 7, 0);
    form->addWidget(note, 8, 0, 1, 2);
    l->addLayout(form);
    auto *buttons = new QHBoxLayout;
    auto *refresh = new QPushButton("↻  Tải bàn phù hợp"); refresh->setObjectName("soft");
    auto *save = new QPushButton("＋  Tạo đặt bàn"); save->setObjectName("primary");
    buttons->addWidget(refresh);
    buttons->addWidget(save);
    buttons->addStretch();
    l->addLayout(buttons);
    auto updateAvailableTables = [=]() {
        tableBox->clear();
        int requestedSeats = count->value();
        int strategyType = strategyBox->currentData().toInt();
        BanService banService; 
        std::vector<Ban> danhsachbantrong = banService.getdanhsachban(); 
        BoDieuPhoiBan boDieuPhoi;
        if (strategyType == 1) {
            boDieuPhoi.thietlapchienluoc(new ChienLuocMacDinh()); 
        } else if (strategyType == 2) {
            boDieuPhoi.thietlapchienluoc(new ChienLuocTietKiemCho());
        } else if (strategyType == 3) {
            boDieuPhoi.thietlapchienluoc(new ChienLuocKhongGianRong());
        }
        auto tables = boDieuPhoi.laydanhsachbangoi(danhsachbantrong, requestedSeats); 
        for (const auto &table : tables) {
            tableBox->addItem(QString::fromUtf8(table.gettenban().c_str()) + " (" + QString::number(table.getsocho()) + " chỗ)", 
                              QString::fromUtf8(table.getmaban().c_str()));
        }
        if (tableBox->count() == 0) {
            tableBox->addItem("Không có bàn phù hợp", "");
        }
    };
    auto *hint = label("Chọn ngày, giờ khách đến và số người. Nếu khách đến trong vòng 60 phút tới, bàn đang sử dụng sẽ không xuất hiện; với lịch xa hơn, bàn có thể được đề xuất nếu không trùng lịch.", "muted");
    l->addWidget(hint);
    auto loadTables = [this, tableBox, strategyBox, date, time, count, hint]() {
        tableBox->clear();
        const auto tables = uiRowsFrom(BanService().getdanhsachban());
        const auto bookings = uiRowsFrom(DatBanService().getdanhsachdatban());
        std::vector<Ban> dsBanTrongThucTe; // Chỉ đưa các bàn có thể phục vụ đúng thời điểm khách đến vào chiến lược.
        const QDateTime now = QDateTime::currentDateTime();
        const QDateTime requestedArrival(date->date(), time->time());
        // Nếu khách dự kiến đến trong vòng 60 phút tới, không nhận bàn hiện vẫn đang có khách sử dụng.
        // Với lịch ở xa hơn, bàn đang dùng vẫn có thể được đề xuất nếu không vướng lịch đặt khác.
        const bool arrivalIsNearNow = requestedArrival.date() == now.date()
            && requestedArrival >= now
            && requestedArrival <= now.addSecs(60 * 60);
        for (const auto &table : tables) {
            if (table.size() < 5) continue;
            const QString id = GiaoDienDataService::value(table, 0);
            const QString name = GiaoDienDataService::value(table, 1);
            const int seats = GiaoDienDataService::value(table, 2).toInt();
            const QString status = GiaoDienDataService::value(table, 3);
            const QString areaId = GiaoDienDataService::value(table, 4);
            const bool isCurrentlyInUse = status == QStringLiteral("Đang sử dụng")
                || status == QStringLiteral("Dang su dung");
            if (seats < count->value()
                || status == QStringLiteral("Bảo trì") || status == QStringLiteral("Bao tri")
                || (arrivalIsNearNow && isCurrentlyInUse)) continue;
            bool occupied = false;
            for (const auto &booking : bookings) {
                if (booking.size() < 8 || GiaoDienDataService::value(booking, 2) != id || GiaoDienDataService::value(booking, 4) != date->date().toString("yyyy-MM-dd") || !GiaoDienDataService::activebooking(GiaoDienDataService::value(booking, 7))) continue;
                const QString bookingStatus = GiaoDienDataService::value(booking, 7);
                if (bookingStatus == QStringLiteral("Đã nhận bàn") || bookingStatus == QStringLiteral("Da nhan ban") ||
                    bookingStatus == QStringLiteral("Đang sử dụng") || bookingStatus == QStringLiteral("Dang su dung")) continue;
                const QTime bookedTime = QTime::fromString(GiaoDienDataService::value(booking, 5).left(5), "HH:mm");
                if (bookedTime.isValid() && qAbs(bookedTime.msecsTo(time->time())) < 120 * 60 * 1000) { occupied = true; break; }
            }
            if (occupied) continue;
            dsBanTrongThucTe.push_back(Ban(id.toStdString(), name.toStdString(), seats, status.toStdString(), areaId.toStdString()));
        }
        int strategyType = strategyBox->currentData().toInt();
        BoDieuPhoiBan boDieuPhoi;
        if (strategyType == 1) boDieuPhoi.thietlapchienluoc(new ChienLuocMacDinh());
        else if (strategyType == 2) boDieuPhoi.thietlapchienluoc(new ChienLuocTietKiemCho());
        else if (strategyType == 3) boDieuPhoi.thietlapchienluoc(new ChienLuocKhongGianRong());
        auto suggestedTables = boDieuPhoi.laydanhsachbangoi(dsBanTrongThucTe, count->value());
        QSet<QString> pendingDepositTables;
        for (const auto &booking : bookings) {
            if (booking.size() < 8) continue;
            const QString bTable = GiaoDienDataService::value(booking, 2);
            const QString bDate = GiaoDienDataService::value(booking, 4);
            const QString bTime = GiaoDienDataService::value(booking, 5).left(5);
            const QString bStatus = GiaoDienDataService::value(booking, 7);
            if (bDate == date->date().toString("yyyy-MM-dd") && bStatus == QStringLiteral("Chờ cọc") &&
                qAbs(QTime::fromString(bTime, "HH:mm").msecsTo(time->time())) < 120 * 60 * 1000)
                pendingDepositTables.insert(bTable);
        }
        QSet<QString> addedIds;
        for (const auto &ban : suggestedTables) {
            const QString id = QString::fromUtf8(ban.getmaban().c_str());
            const QString display = QString::fromUtf8(ban.gettenban().c_str()) + " - " + QString::number(ban.getsocho()) + " chỗ";
            if (!pendingDepositTables.contains(id) && !addedIds.contains(id)) tableBox->addItem(display, id);
            addedIds.insert(id);
        }
        // Show deposit-waiting tables as disabled choices with a visible note.
        for (const auto &table : tables) {
            if (table.size() < 5) continue;
            const QString id = GiaoDienDataService::value(table, 0);
            if (!pendingDepositTables.contains(id) || addedIds.contains(id) || GiaoDienDataService::value(table, 2).toInt() < count->value()) continue;
            const QString display = GiaoDienDataService::value(table, 1) + " - " + GiaoDienDataService::value(table, 2) + " chỗ · Chờ cọc";
            tableBox->addItem(display, id);
            auto model = qobject_cast<QStandardItemModel*>(tableBox->model());
            if (model && model->item(tableBox->count()-1)) model->item(tableBox->count()-1)->setEnabled(false);
        }
        hint->setText(tableBox->count() == 0 ? "Không có bàn phù hợp với ngày, giờ và số người đã chọn." : QString("Có %1 bàn hiển thị.").arg(tableBox->count()));
    };
    connect(refresh, &QPushButton::clicked, w, loadTables);
    connect(strategyBox, QOverload<int>::of(&QComboBox::currentIndexChanged), w, [loadTables](int) { loadTables(); });    
    connect(date, &QDateEdit::dateChanged, w, [loadTables](const QDate &) { loadTables(); });
    connect(time, &QTimeEdit::timeChanged, w, [loadTables](const QTime &) { loadTables(); });
    connect(count, QOverload<int>::of(&QSpinBox::valueChanged), w, [loadTables](int) { loadTables(); });
    auto reservationReloader = std::make_shared<std::function<void()>>();
    connect(save, &QPushButton::clicked, w, [this, name, phone, depositInput, date, time, count, tableBox, note, loadTables, hint, reservationReloader]() {
        const QString ten = name->text().trimmed();
        const QString sdt = phone->text().trimmed();
        const QString maban = tableBox->currentData().toString();
        const QString depositText = depositInput->text().trimmed();
        bool depositOk = true;
        const long long depositAmount = depositText.isEmpty() ? DatCocService().mucCocMacDinh() : depositText.toLongLong(&depositOk);
        if (!depositOk || depositAmount <= 0) { showCornerToast(this, "Tiền cọc phải là số nguyên dương hoặc để trống để dùng mức mặc định.", false); return; }
        if (ten.isEmpty() || sdt.isEmpty() || maban.isEmpty()) {
            showCornerToast(this, ("Thiếu thông tin" + QStringLiteral(" — ") + "Nhập tên, số điện thoại và chọn bàn phù hợp."), false);
            return;
        }
        if (sdt.size() < 9 || sdt.size() > 15) {
            showCornerToast(this, ("Số điện thoại không hợp lệ" + QStringLiteral(" — ") + "Số điện thoại phải có từ 9 đến 15 ký tự."), false);
            return;
        }
        KhachHangService customerService;
        QString makh;
        const KhachHang *existingCustomer = customerService.timtheosodienthoai(sdt.toStdString());
        if (existingCustomer) {
            const std::string customerId = existingCustomer->getmakh();
            makh = QString::fromUtf8(customerId.c_str());
            const KhachHang updated(customerId, ten.toStdString(), sdt.toStdString());
            if (!customerService.suakhachhang(customerId, updated)) {
                showCornerToast(this, ("Lỗi lưu khách hàng" + QStringLiteral(" — ") + "Không thể cập nhật thông tin khách hàng."), false);
                return;
            }
        } else {
            makh = QString::fromStdString(customerService.taomakhachhang());
            if (!customerService.themkhachhang(KhachHang(makh.toStdString(), ten.toStdString(), sdt.toStdString()))) {
                showCornerToast(this, ("Lỗi lưu khách hàng" + QStringLiteral(" — ") + "Không thể tạo hồ sơ khách hàng mới."), false);
                return;
            }
        }
        const QDateTime arrival(date->date(), time->time());
        if (arrival <= QDateTime::currentDateTime()) {
            showCornerToast(this, ("Thời gian không hợp lệ" + QStringLiteral(" — ") + "Giờ khách đến phải nằm trong tương lai. Thời điểm tạo đặt bàn được hệ thống ghi nhận riêng."), false);
            return;
        }
        const QString selectedTableId = tableBox->currentData().toString();
        loadTables();
        const int refreshedTableIndex = tableBox->findData(selectedTableId);
        if (selectedTableId.isEmpty() || refreshedTableIndex < 0) {
            showCornerToast(this, ("Bàn không còn trống" + QStringLiteral(" — ") + "Bàn bạn chọn không còn phù hợp hoặc lịch đặt đã bị trùng. Hãy chọn lại bàn."), false);
            return;
        }
        tableBox->setCurrentIndex(refreshedTableIndex);
        DatBanService bookingService;
        const QString maDB = QString::fromStdString(bookingService.taomadatban());
        const QString maNV = GiaoDienDataService::employeeid(user);
        const QDateTime createdNow = QDateTime::currentDateTime();
        const QString ngay = date->date().toString("yyyy-MM-dd");
        const QString gio = time->time().toString("HH:mm");
        const QString ngayTao = createdNow.date().toString("yyyy-MM-dd");
        const QString gioTao = createdNow.time().toString("HH:mm");
        DatBan booking(
            GiaoDienDataService::utf8(maDB), GiaoDienDataService::utf8(makh),
            GiaoDienDataService::utf8(maban), GiaoDienDataService::utf8(maNV),
            GiaoDienDataService::utf8(ngay), GiaoDienDataService::utf8(gio),
            count->value(), "Chờ cọc", GiaoDienDataService::utf8(note->text().trimmed()),
            GiaoDienDataService::utf8(ngayTao), GiaoDienDataService::utf8(gioTao)
        );
        if (!bookingService.themdatban(booking)) {
            showCornerToast(this, ("Không tạo được đặt bàn" + QStringLiteral(" — ") + "Không thể tạo lượt đặt. Kiểm tra mã khách, nhân viên, bàn và trạng thái bàn hiện tại."), false);
            return;
        }
        if (!GiaoDienDataService::chotmuccocchodatban(
                GiaoDienDataService::utf8(maDB), GiaoDienDataService::utf8(maban), depositAmount)) {
            showCornerToast(this, "Đặt bàn đã tạo nhưng chưa lưu được mức cọc. Hãy kiểm tra dữ liệu.", false);
            return;
        }
        showCornerToast(this, "Đã tạo đặt bàn " + maDB +
            ". Mức cọc " + QLocale(QLocale::Vietnamese).toString(depositAmount) + " đ, chờ admin xác nhận thu trong 30 phút.", true);
        name->clear();
        phone->clear();
        depositInput->clear();
        note->clear();
        loadTables();
        if (*reservationReloader) (*reservationReloader)();
    });
    v->addWidget(f);
    auto *reservationPanel = panel();
    auto *reservationLayout = new QVBoxLayout(reservationPanel);
    auto *reservationHeader = new QHBoxLayout;
    reservationHeader->addWidget(label("Lịch đặt bàn / Xác nhận khách đến", "pageTitle"));
    reservationHeader->addStretch();
    auto *refreshReservations = new QPushButton("↻ Làm mới lịch"); refreshReservations->setObjectName("soft");
    auto *confirmArrival = new QPushButton("✓ Xác nhận khách đến / Nhận bàn"); confirmArrival->setObjectName("primary");
    auto *cancelReservation = new QPushButton("✕ Hủy bàn"); cancelReservation->setObjectName("primary");cancelReservation->setStyleSheet("QPushButton#primary{background:#C96F68;}");
    reservationHeader->addWidget(refreshReservations);
    reservationHeader->addWidget(confirmArrival);
    reservationHeader->addWidget(cancelReservation);
    reservationLayout->addLayout(reservationHeader);
    reservationLayout->addWidget(label("Khách được trễ tối đa 10 phút sau giờ hẹn; quá thời gian này hệ thống tự chuyển 'Không đến'.", "muted"));
    auto *reservationTable = new QTableWidget(0, 8);
    reservationTable->setHorizontalHeaderLabels({"Mã lượt", "Khách hàng", "Bàn", "Thời điểm nhận", "Ngày khách đến", "Giờ khách đến", "Số người", "Trạng thái"});
    reservationTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    reservationTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    reservationTable->setSelectionMode(QAbstractItemView::SingleSelection);
    reservationTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    reservationTable->verticalHeader()->setVisible(false);
    // Bảng lịch chiếm nhiều chiều cao hơn, có thể cuộn khi số lượt đặt lớn.
    reservationTable->setMinimumHeight(390);
    reservationTable->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    reservationTable->verticalHeader()->setDefaultSectionSize(36);
    reservationTable->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    reservationLayout->addWidget(reservationTable, 1);
    auto *reservationEmptyLabel = label("Chưa có lịch đặt bàn trong file dữ liệu. Hãy tạo đặt bàn ở biểu mẫu phía trên.", "muted");
    reservationEmptyLabel->setAlignment(Qt::AlignCenter);
    reservationEmptyLabel->setWordWrap(true);
    reservationEmptyLabel->setMinimumHeight(42);
    reservationLayout->addWidget(reservationEmptyLabel);
    v->addWidget(reservationPanel, 1);
    auto loadReservations = [this, reservationTable, reservationEmptyLabel]() {
        DatBanService().capnhattrangthaitheothoigian();
        reservationTable->setRowCount(0);
        reservationEmptyLabel->setVisible(false);
        auto bookings = uiRowsFrom(DatBanService().getdanhsachdatban());
        // Ưu tiên nhóm trạng thái theo quy trình phục vụ; trong cùng nhóm,
        // sắp xếp giờ khách đến từ sớm đến muộn.
        const auto statusPriority = [](const QString &status) {
            if (status == QStringLiteral("Đã đặt") || status == QStringLiteral("Da dat")) return 0;
            if (status == QStringLiteral("Chờ đến") || status == QStringLiteral("Cho den")) return 1;
            if (status == QStringLiteral("Chờ cọc") || status == QStringLiteral("Cho coc")) return 2;
            if (status == QStringLiteral("Đã nhận bàn") || status == QStringLiteral("Da nhan ban") ||
                status == QStringLiteral("Đang sử dụng") || status == QStringLiteral("Dang su dung")) return 3;
            if (status == QStringLiteral("Hoàn thành") || status == QStringLiteral("Hoan thanh")) return 4;
            if (status == QStringLiteral("Đã hủy") || status == QStringLiteral("Da huy")) return 5;
            if (status == QStringLiteral("Không đến") || status == QStringLiteral("Khong den")) return 6;
            return 7;
        };
        std::stable_sort(bookings.begin(), bookings.end(), [&statusPriority](const auto &a, const auto &b) {
            if (a.size() < 8 || b.size() < 8) return a.size() >= 8;
            const int pa = statusPriority(QString::fromUtf8(a[7].c_str()));
            const int pb = statusPriority(QString::fromUtf8(b[7].c_str()));
            if (pa != pb) return pa < pb;
            const QString da = QString::fromUtf8((a[4] + " " + a[5]).c_str());
            const QString db = QString::fromUtf8((b[4] + " " + b[5]).c_str());
            return da < db;
        });
        int loadedRows = 0;
        for (const auto &booking : bookings) {
            if (booking.size() < 8) continue;
            ++loadedRows;
            const int row = reservationTable->rowCount();
            reservationTable->insertRow(row);
            const QString customer = GiaoDienDataService::customername(GiaoDienDataService::value(booking, 1));
            const QString table = GiaoDienDataService::tablename(GiaoDienDataService::value(booking, 2));
            const QString createdDate = GiaoDienDataService::value(booking, 9);
            const QString createdTime = GiaoDienDataService::value(booking, 10);
            const QString createdAtText = createdDate.isEmpty() ? "Dữ liệu cũ" : QDate::fromString(createdDate, "yyyy-MM-dd").toString("dd/MM/yyyy") + " " + createdTime;
            const QString arrivalDate = QDate::fromString(GiaoDienDataService::value(booking, 4), "yyyy-MM-dd").toString("dd/MM/yyyy");
            const QStringList cells = {
                GiaoDienDataService::value(booking, 0), customer, table, createdAtText,
                arrivalDate, GiaoDienDataService::value(booking, 5), GiaoDienDataService::value(booking, 6),
                GiaoDienDataService::value(booking, 7)
            };
            for (int col = 0; col < 8; ++col) {
                auto *item = new QTableWidgetItem(cells[col]);
                if (col == 0) item->setData(Qt::UserRole, cells[0]);
                reservationTable->setItem(row, col, item);
            }
            const QString status = cells[7];
            const QColor bg =
                status == QStringLiteral("Đã nhận bàn") ? QColor("#F3C8C7") :
                status == QStringLiteral("Đã đặt") ? QColor("#F8E3AF") :
                (status == QStringLiteral("Chờ cọc") || status == QStringLiteral("Cho coc")) ? QColor("#FCE7C3") :
                (status == QStringLiteral("Chờ đến") || status == QStringLiteral("Cho den")) ? QColor("#DCEBFA") :
                (status == QStringLiteral("Đã hủy") || status == QStringLiteral("Không đến")) ? QColor("#E5E6E2") :
                QColor("#E8F2E6");

            for (int col = 0; col < 8; ++col) {
                if (reservationTable->item(row, col)) {
                    reservationTable->item(row, col)->setBackground(bg);
                    reservationTable->item(row, col)->setForeground(QColor("#202820"));
                }
            }
        }
        if (loadedRows == 0) {
            reservationEmptyLabel->setText("Chưa có lịch đặt bàn nào trong DatBan.txt. Tạo đặt bàn ở biểu mẫu phía trên, sau đó bấm Làm mới lịch.");
            reservationEmptyLabel->setVisible(true);
        }
    };
    *reservationReloader = loadReservations;
    auto *reservationStatusTimer = new QTimer(w);
    reservationStatusTimer->setInterval(30000);
    connect(reservationStatusTimer, &QTimer::timeout, w, loadReservations);
    reservationStatusTimer->start();
    connect(refreshReservations, &QPushButton::clicked, w, loadReservations);
    connect(cancelReservation, &QPushButton::clicked, w, [this, reservationTable, loadReservations]() {
        const int row = reservationTable->currentRow();
        if (row < 0 || !reservationTable->item(row, 0)) {
            showCornerToast(this, ("Chưa chọn lịch" + QStringLiteral(" — ") + "Hãy chọn lượt đặt bàn cần hủy."), false);
            return;
        }
        const QString bookingId = reservationTable->item(row, 0)->text().trimmed();
        const QString status = reservationTable->item(row, 7) ? reservationTable->item(row, 7)->text().trimmed() : QString();
        if (bookingId.isEmpty() || status.isEmpty()) {
            showCornerToast(this, ("Lịch không hợp lệ" + QStringLiteral(" — ") + "Không đọc được thông tin lượt đặt bàn."), false);
            return;
        }
        if (status == QStringLiteral("Đã hủy") || status == QStringLiteral("Da huy") ||
            status == QStringLiteral("Không đến") || status == QStringLiteral("Khong den") ||
            status == QStringLiteral("Đã nhận bàn") || status == QStringLiteral("Hoàn thành")) {
            showCornerToast(this, ("Không thể hủy" + QStringLiteral(" — ") + "Lượt đặt này đã kết thúc hoặc khách đã nhận bàn."), false);
            return;
        }
        if (QMessageBox::question(this, "Xác nhận hủy bàn",
                "Bạn có chắc chắn muốn hủy lượt đặt " + bookingId + "?\n"
                "Nếu lượt đặt đã thu cọc, toàn bộ tiền cọc sẽ được ghi nhận là mất cọc.\n"
                "Bàn sẽ được giải phóng sau khi hủy.",
                QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes) return;
        if (!DatBanService().huydatban(GiaoDienDataService::utf8(bookingId))) {
            showCornerToast(this, ("Hủy bàn thất bại" + QStringLiteral(" — ") + "Không thể hủy lượt đặt. Vui lòng kiểm tra quyền DAT_BAN và dữ liệu đặt bàn/tiền cọc."), false);
            return;
        }
        loadReservations();
        if (refreshDashboard) refreshDashboard();
        showCornerToast(this, ("Đã hủy bàn" + QStringLiteral(" — ") + "Lượt đặt " + bookingId + " đã chuyển sang trạng thái 'Đã hủy'. Bàn đã được giải phóng."), true);
    });
    connect(confirmArrival, &QPushButton::clicked, w, [this, reservationTable, loadReservations]() {
        const int row = reservationTable->currentRow();
        if (row < 0 || !reservationTable->item(row, 0)) {
            showCornerToast(this, ("Chưa chọn lịch" + QStringLiteral(" — ") + "Hãy chọn lịch đặt bàn cần xác nhận khách đến."), false);
            return;
        }
        const QString bookingId = reservationTable->item(row, 0)->text().trimmed();
        const QString status = reservationTable->item(row, 7) ? reservationTable->item(row, 7)->text().trimmed() : QString();
        if (bookingId.isEmpty() || status.isEmpty()) {
            showCornerToast(this, ("Chưa có lịch hợp lệ" + QStringLiteral(" — ") + "Hãy làm mới lịch hoặc tạo một lượt đặt bàn trước."), false);
            return;
        }
        if (status != QStringLiteral("Đã đặt")) {
            showCornerToast(this, ("Không thể xác nhận" + QStringLiteral(" — ") + "Chỉ lịch đang ở trạng thái 'Đã đặt' mới có thể xác nhận khách đến. Khách đến trễ quá 10 phút sẽ được ghi nhận 'Không đến' và bàn được giải phóng nếu không có lượt phục vụ đang mở. Trạng thái hiện tại: " + status), false);
            return;
        }
        if (QMessageBox::question(this, "Xác nhận khách đến",
                "Xác nhận khách của lượt " + bookingId + " đã đến và nhận bàn?\nBàn sẽ chuyển sang trạng thái 'Đang sử dụng'.",
                QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes) return;
        DatBanService bookingService;
        if (!bookingService.xacnhankhachden(GiaoDienDataService::utf8(bookingId))) {
            showCornerToast(this, ("Không xác nhận được khách" + QStringLiteral(" — ") + "Không thể chuyển lượt đặt sang 'Đã nhận bàn' và đồng bộ trạng thái bàn. Kiểm tra Ban.txt và DatBan.txt."), false);
            return;
        }
        loadReservations();
        if (refreshDashboard) refreshDashboard();
        showCornerToast(this, ("Đã nhận bàn" + QStringLiteral(" — ") + "Đã cập nhật lượt đặt thành 'Đã nhận bàn' và bàn thành 'Đang sử dụng'.\nSơ đồ bàn trên Trang chủ đã được làm mới."), true);
    });
    loadTables();
    loadReservations();
    return w;
}
QWidget * RestaurantWindow::makeTablesPage() {
    auto *w = new QWidget;
    auto *v = createPageTemplate(w);
    addPageHeader(v, "Quản lý bàn ăn", "Dữ liệu bàn được đọc và lưu trực tiếp bằng file TXT");
    auto *f = panel();
    auto *l = new QVBoxLayout(f);
    auto *mapPanel = panel();
    auto *mapLayout = new QVBoxLayout(mapPanel);
    auto *mapHeader = new QHBoxLayout;
    mapHeader->addWidget(label("▦  Sơ đồ bàn", "sectionTitle"));
    mapHeader->addStretch();
    auto *legend = new QLabel("🟢 Trống    🟡 Đã đặt    🔴 Đang sử dụng    ⚪ Bảo trì");
    legend->setStyleSheet("color:#526052;background:transparent;");
    mapHeader->addWidget(legend);
    mapLayout->addLayout(mapHeader);
    auto *mapScroll = new QScrollArea;
    mapScroll->setObjectName("tableMapScroll");
    mapScroll->setWidgetResizable(true);
    mapScroll->setFrameShape(QFrame::NoFrame);
    mapScroll->setMinimumHeight(180);
    mapScroll->setStyleSheet("QScrollArea#tableMapScroll{background:#F8FBF7;border:0;} QScrollArea#tableMapScroll QWidget#qt_scrollarea_viewport{background:#F8FBF7;} QScrollBar:vertical{width:12px;background:#EAF2E8;margin:2px;border-radius:6px;} QScrollBar::handle:vertical{background:#A8C8AA;min-height:28px;border-radius:6px;} QScrollBar::add-line:vertical,QScrollBar::sub-line:vertical{height:0;}");
    auto *mapContent = new QWidget;
    mapContent->setObjectName("tableMapContent");
    mapContent->setAutoFillBackground(true);
    mapContent->setStyleSheet("QWidget#tableMapContent{background:#F8FBF7;color:#243328;border:0;}");
    auto *mapGroups = new QVBoxLayout(mapContent);
    mapGroups->setContentsMargins(2, 2, 2, 2);
    mapGroups->setSpacing(10);
    mapScroll->setWidget(mapContent);
    mapLayout->addWidget(mapScroll);
    l->addWidget(mapPanel);
    auto *filters = new QHBoxLayout;
    auto *search = new QLineEdit; search->setPlaceholderText("Tìm mã bàn hoặc tên bàn...");
    auto *area = new QComboBox; area->addItem("Tất cả khu vực", "");
    auto *refresh = new QPushButton("↻ Làm mới"); refresh->setObjectName("soft");
    auto *add = new QPushButton("＋ Thêm bàn"); add->setObjectName("primary");
    if (userRole != "Admin") add->setVisible(false);
    filters->addWidget(search, 1);
    filters->addWidget(area);
    filters->addWidget(refresh);
    filters->addWidget(add);
    l->addLayout(filters);
    auto *t = new QTableWidget(0, 5);
    t->setHorizontalHeaderLabels({"Mã bàn", "Tên bàn", "Khu vực", "Số chỗ", "Trạng thái"});
    t->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    t->setSelectionBehavior(QAbstractItemView::SelectRows);
    t->setSelectionMode(QAbstractItemView::ExtendedSelection);
    t->setEditTriggers(QAbstractItemView::NoEditTriggers);
    t->verticalHeader()->setVisible(false);
    l->addWidget(t, 1);
    auto loadAreas = [this, area]() {
        const QString old = area->currentData().toString();
        area->clear();
        area->addItem("Tất cả khu vực", "");
        auto areas = uiRowsFrom(KhuVucService().getdanhsachkhuvuc());
        std::sort(areas.begin(), areas.end(), [](const auto &a, const auto &b) {
            return a.size() > 1 && b.size() > 1 && QString::fromUtf8(a[1].c_str()).localeAwareCompare(QString::fromUtf8(b[1].c_str())) < 0;
        });
        for (const auto &r : areas) if (r.size() >= 2) area->addItem(GiaoDienDataService::value(r, 1), GiaoDienDataService::value(r, 0));
        const int i = area->findData(old);
        if (i >= 0) area->setCurrentIndex(i);
    };
    auto load = [this, t, area, mapGroups, mapContent, search]() {
        t->setRowCount(0);
        while (mapGroups->count()) {
            QLayoutItem *it = mapGroups->takeAt(0);
            if (it->widget()) it->widget()->deleteLater();
            delete it;
        }
        auto tables = uiRowsFrom(BanService().getdanhsachban());
        auto bookings = uiRowsFrom(DatBanService().getdanhsachdatban());
        QMap<QString, QList<QStringList>> grouped;
        for (const auto &table : tables) {
            if (table.size() < 5) continue;
            const QString id = GiaoDienDataService::value(table, 0);
            const QString name = GiaoDienDataService::value(table, 1);
            const QString areaId = GiaoDienDataService::value(table, 4);
            if (!area->currentData().toString().isEmpty() && areaId != area->currentData().toString()) continue;
            QString status = GiaoDienDataService::value(table, 3);
            for (const auto &booking : bookings) {
                if (booking.size() >= 8 && GiaoDienDataService::value(booking, 2) == id && GiaoDienDataService::value(booking, 4) == GiaoDienDataService::datetoday()) {
                    const QString bookingStatus = GiaoDienDataService::value(booking, 7);
                    if (bookingStatus == QStringLiteral("Đã nhận bàn") || bookingStatus == QStringLiteral("Da nhan ban")) {
                        status = QStringLiteral("Đang sử dụng");
                        break;
                    }
                }
            }
            const QString areaName = GiaoDienDataService::areaname(areaId);
            QStringList row = {id, name, areaName, GiaoDienDataService::value(table, 2), status,};
            grouped[areaName].append(row);
            const int r = t->rowCount();
            t->insertRow(r);
            QColor tint = (r % 2 == 0) ? QColor("#FFFFFF") : QColor("#EDF6ED");
            if (status == "Đã đặt") tint = QColor("#FFF0C2");
            else if (status == "Đang sử dụng") tint = QColor("#F8DADA");
            else if (status == "Bảo trì") tint = QColor("#E3E5E8");
            for (int c = 0; c < 5; ++c) {
                auto *cell = new QTableWidgetItem(row[c]);
                cell->setBackground(tint);
                t->setItem(r, c, cell);
            }
        }
        for (auto it = grouped.cbegin(); it != grouped.cend(); ++it) {
            auto *group = new QWidget;
            group->setStyleSheet("QWidget{background:#F8FBF7;color:#243328;border:1px solid #DCEADD;border-radius:10px;}");
            auto *gv = new QVBoxLayout(group);
            gv->setContentsMargins(8, 6, 8, 8);
            auto *title = new QToolButton;
            title->setToolButtonStyle(Qt::ToolButtonTextOnly);
            title->setText("▾  " + it.key() + "  ·  " + QString::number(it.value().size()) + " bàn");
            title->setCheckable(true);
            title->setChecked(true);
            title->setStyleSheet("QToolButton{font-weight:700;color:#365B40;background:transparent;border:0;text-align:left;padding:2px;}");
            gv->addWidget(title);
            auto *gridWidget = new QWidget;
            gridWidget->setStyleSheet("background:transparent;border:0;");
            auto *grid = new QGridLayout(gridWidget);
            grid->setSpacing(8);
            int idx = 0;
            for (const auto &r : it.value()) {
                QString st = r[4], bg = "#DCEFE0", edge = "#9BC7A5";
                if (st == "Đã đặt") { bg = "#FFF0C2"; edge = "#E3C76D"; }
                else if (st == "Đang sử dụng") { bg = "#F8DADA"; edge = "#DCA2A2"; }
                else if (st == "Bảo trì") { bg = "#E3E5E8"; edge = "#B9BEC4"; }
                auto *tile = new QPushButton(r[0] + " · " + r[1] + "\n" + st + "  |  " + r[3] + " chỗ" + (r.size() > 5 && !r[5].isEmpty() ? "\n" + r[5] : QString()));
                tile->setMinimumSize(125, 62);
                tile->setCursor(Qt::PointingHandCursor);
                tile->setToolTip("Nhấn để xem thông tin bàn." + (r.size() > 5 && !r[5].isEmpty() ? "\n" + r[5] : QString()));
                tile->setStyleSheet(QString("QPushButton{background:%1;border:1px solid %2;border-radius:8px;color:#243328;font-weight:600;padding:7px;text-align:center;} QPushButton:hover{border:2px solid #4B9B78;}").arg(bg, edge));
                const QString tableId = r[0], tableName = r[1], tableStatus = r[4], seatCount = r[3], areaLabel = it.key(), reservationNote = (r.size() > 5 ? r[5] : QString());
                QObject::connect(tile, &QPushButton::clicked, this, [this, tableId, tableName, tableStatus, seatCount, areaLabel, reservationNote]() {
                    QString info = QString("Mã bàn: %1\nTên bàn: %2\nKhu vực: %3\nSức chứa: %4 chỗ\nTrạng thái: %5").arg(tableId, tableName, areaLabel, seatCount, tableStatus);
                    if (!reservationNote.isEmpty()) info += QString("\n\n%1").arg(reservationNote);
                    if (userRole == QStringLiteral("PhucVu") && (tableStatus == QStringLiteral("Đang sử dụng") || tableStatus == QStringLiteral("Dang su dung"))) {
                        QMessageBox tableInfo(this);
                        tableInfo.setWindowTitle("Thông tin bàn");
                        tableInfo.setText(info);
                        auto *transferButton = tableInfo.addButton("↔ Chuyển bàn", QMessageBox::AcceptRole);
                        tableInfo.addButton("Đóng", QMessageBox::RejectRole);
                        tableInfo.exec();
                        if (tableInfo.clickedButton() != transferButton) return;
                        BanService banService;
                        DatBanService bookingService;
                        QStringList bookingIds, bookingLabels;
                        for (const auto &booking : bookingService.getdanhsachdatban()) {
                            if (booking.getmaban() != tableId.toStdString() || (booking.gettrangthai() != "Đã nhận bàn" && booking.gettrangthai() != "Da nhan ban")) continue;
                            const QString id = QString::fromUtf8(booking.getmadatban().c_str());
                            const QString customer = GiaoDienDataService::customername(QString::fromUtf8(booking.getmakh().c_str()));
                            bookingIds << id;
                            bookingLabels << id + " · " + customer + " · " + QString::fromUtf8(booking.getgiodat().c_str());
                        }
                        if (bookingIds.isEmpty()) {
                            showCornerToast(this, ("Thông tin bàn" + QStringLiteral(" — ") + info + "\n\nKhông tìm thấy lượt sử dụng đang hoạt động để chuyển bàn."), false);
                            return;
                        }
                        QStringList targetLabels, targetIds;
                        for (const auto &target : banService.getdanhsachban()) {
                            const QString targetId = QString::fromUtf8(target.getmaban().c_str());
                            const QString targetStatus = QString::fromUtf8(target.gettrangthai().c_str());
                            if (targetId == tableId || (targetStatus != QStringLiteral("Trống") && targetStatus != QStringLiteral("Trong"))) continue;
                            targetIds << targetId;
                            targetLabels << QString::fromUtf8(target.gettenban().c_str()) + " · " + targetId + " · " + QString::number(target.getsocho()) + " chỗ";
                        }
                        if (targetIds.isEmpty()) {
                            showCornerToast(this, ("Chuyển bàn" + QStringLiteral(" — ") + "Hiện không có bàn trống để chuyển khách."), false);
                            return;
                        }
                        int bookingIndex = 0;
                        bool chooseTarget = false;
                        const QString selectedTarget = QInputDialog::getItem(this, "Chuyển sang bàn", "Chọn bàn trống muốn chuyển khách tới:", targetLabels, 0, false, &chooseTarget);
                        if (!chooseTarget) return;
                        const int targetIndex = targetLabels.indexOf(selectedTarget);
                        if (targetIndex < 0) return;
                        if (QMessageBox::question(this, "Xác nhận chuyển bàn", "Chuyển lượt " + bookingIds[bookingIndex] + " từ " + tableName + " sang " + selectedTarget + "?", QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes) return;
                        ChuyenBanService transferService{banService, bookingService};
                        if (!transferService.ChuyenBan(GiaoDienDataService::utf8(bookingIds[bookingIndex]), GiaoDienDataService::utf8(targetIds[targetIndex]))) {
                            showCornerToast(this, ("Không thể chuyển bàn" + QStringLiteral(" — ") + "Không thể chuyển bàn. Kiểm tra trạng thái bàn đích và lượt đặt."), false);
                            return;
                        }
                        showCornerToast(this, ("Đã chuyển bàn" + QStringLiteral(" — ") + "Đã chuyển khách sang " + selectedTarget + "."), true);
                        return;
                    }
                    showCornerToast(this, ("Thông tin bàn" + QStringLiteral(" — ") + info), true);
                });
                grid->addWidget(tile, idx / 6, idx % 6);
                ++idx;
            }
            gv->addWidget(gridWidget);
            QObject::connect(title, &QToolButton::toggled, group, [title, gridWidget](bool on) {
                gridWidget->setVisible(on);
                title->setText(QString(on ? "▾  " : "▸  ") + title->text().mid(3));
            });
            mapGroups->addWidget(group);
        }
        if (grouped.isEmpty()) mapGroups->addWidget(label("Chưa có bàn trong khu vực này.", "muted"));
        mapGroups->addStretch();
        search->setText(search->text());
    };
    connect(refresh, &QPushButton::clicked, w, [loadAreas, load]() { loadAreas(); load(); });
    connect(area, QOverload<int>::of(&QComboBox::currentIndexChanged), w, [load](int) { load(); });
    connect(search, &QLineEdit::textChanged, w, [t](const QString &s) {
        for (int r = 0; r < t->rowCount(); ++r) {
            bool ok = false;
            for (int c = 0; c < 2; ++c)
                if (t->item(r, c) && t->item(r, c)->text().contains(s, Qt::CaseInsensitive)) ok = true;
            t->setRowHidden(r, !ok);
        }
    });
    auto *tableRefreshTimer = new QTimer(w);
    tableRefreshTimer->setInterval(30000);
    QObject::connect(tableRefreshTimer, &QTimer::timeout, w, load);
    tableRefreshTimer->start();
    connect(add, &QPushButton::clicked, w, [this, loadAreas, load]() {
        QDialog d(this);
        d.setWindowTitle("Thêm bàn ăn");
        QFormLayout form(&d);
        QLineEdit ma, ten;
        ma.setReadOnly(true);
        ma.setPlaceholderText("Tự động theo khu vực");
        QSpinBox cho; cho.setRange(1, 30); cho.setValue(4);
        QComboBox kv;
        KhuVucService areaService;
        for (const auto &area : areaService.getdanhsachkhuvuc())
            kv.addItem(QString::fromUtf8(area.gettenkhuvuc().c_str()), QString::fromUtf8(area.getmakhuvuc().c_str()));
        if (kv.count() == 0) {
            showCornerToast(this, ("Thiếu khu vực" + QStringLiteral(" — ") + "Hãy tạo khu vực trong mục Thiết kế sơ đồ bàn trước."), false);
            return;
        }
        QComboBox st;
        st.addItems({"Trống", "Bảo trì"});
        auto updateTableCode = [&]() {
            BanService svc;
            ma.setText(QString::fromStdString(svc.taomaban(kv.currentData().toString().toStdString())));
        };
        QObject::connect(&kv, QOverload<int>::of(&QComboBox::currentIndexChanged), &d, [&](int) { updateTableCode(); });
        updateTableCode();
        form.addRow("Mã bàn (tự động)", &ma);
        form.addRow("Tên bàn", &ten);
        form.addRow("Số chỗ", &cho);
        form.addRow("Khu vực", &kv);
        form.addRow("Trạng thái", &st);
        QPushButton save("Lưu"), cancel("Hủy");
        QHBoxLayout buttons;
        buttons.addWidget(&save);
        buttons.addWidget(&cancel);
        form.addRow(&buttons);
        QObject::connect(&cancel, &QPushButton::clicked, &d, &QDialog::reject);
        QObject::connect(&save, &QPushButton::clicked, &d, &QDialog::accept);
        if (d.exec() != QDialog::Accepted) return;
        const QString id = ma.text().trimmed(), nm = ten.text().trimmed();
        if (id.isEmpty() || nm.isEmpty()) {
            showCornerToast(this, ("Thiếu thông tin" + QStringLiteral(" — ") + "Nhập mã và tên bàn."), false);
            return;
        }
        BanService tableService;
        Ban newTable(id.toStdString(), nm.toStdString(), cho.value(), st.currentText().toStdString(), kv.currentData().toString().toStdString());
        if (!tableService.themban(newTable)) {
            showCornerToast(this, ("Không thêm được bàn" + QStringLiteral(" — ") + "Mã bàn đã tồn tại hoặc thông tin bàn/khu vực không hợp lệ."), false);
            return;
        }
        loadAreas();
        load();
        showCornerToast(this, ("Thành công" + QStringLiteral(" — ") + "Đã thêm bàn."), true);
    });
    v->addWidget(f, 1);
    loadAreas();
    load();
    return w;
}
QMainWindow *createNhanVienWidget(const QString &username, std::function<void()> logoutCallback) {
    return createRestaurantWindowForRole(username, QStringLiteral("PhucVu"), std::move(logoutCallback));
}
