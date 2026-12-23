#include "widgets/common/RestaurantWindowFactory.h"

QWidget * RestaurantWindow::makePosPage() {
    auto *w = new QWidget;
    w->setObjectName("tableStatusPage");
    auto *root = new QVBoxLayout(w);
    root->setContentsMargins(2, 2, 2, 2);
    root->setSpacing(12);
    root->addWidget(label("THÔNG TIN TRẠNG THÁI BÀN", "pageTitle"));
    root->addWidget(label("Chọn bàn trên sơ đồ để xem thông tin. Trang này chỉ hiển thị trạng thái và hỗ trợ chuyển bàn.", "muted"));
    auto *infoPanel = panel();
    auto *infoLayout = new QVBoxLayout(infoPanel);
    infoLayout->setContentsMargins(18, 18, 18, 18);
    infoLayout->setSpacing(10);
    auto *tableTitle = label("Chưa chọn bàn", "sectionTitle");
    auto *tableInfo = label("Hãy quay lại sơ đồ bàn và nhấn vào bàn cần xem.", "muted");
    tableInfo->setWordWrap(true);
    tableInfo->setMinimumHeight(100);
    tableInfo->setStyleSheet(
        "QLabel{background:#F7FBF7;border:1px solid #DCEADD;border-radius:10px;"
        "padding:14px 16px;color:#263B2D;font-size:13px;}"
    );
    infoLayout->addWidget(tableTitle);
    infoLayout->addWidget(tableInfo);
    auto *transferButton = new QPushButton("↔  Chuyển bàn");
    transferButton->setObjectName("soft");
    const bool orderStaffView = (userRole == QStringLiteral("NhanVien") || userRole == QStringLiteral("PhucVu"));
    transferButton->setVisible(orderStaffView);
    infoLayout->addWidget(transferButton, 0, Qt::AlignLeft);
    root->addWidget(infoPanel);
    root->addStretch(1);
    auto refreshSelectedTable = [this, tableTitle, tableInfo]() {
        if (pendingTableId.isEmpty()) {
            tableTitle->setText("Chưa chọn bàn");
            tableInfo->setText("Hãy quay lại sơ đồ bàn và nhấn vào bàn cần xem.");
            return;
        }
        BanService tableService;
        const Ban *table = tableService.timban(GiaoDienDataService::utf8(pendingTableId));
        if (!table) {
            tableTitle->setText("Không tìm thấy bàn");
            tableInfo->setText("Mã bàn: " + pendingTableId);
            return;
        }
        const QString name = QString::fromUtf8(table->gettenban().c_str());
        const QString area = GiaoDienDataService::areaname(QString::fromUtf8(table->getmakhuvuc().c_str()));
        const QString status = QString::fromUtf8(table->gettrangthai().c_str());
        const QString color = (status == "Trống" || status == "Trong") ? "#2E7D32" :
                              (status == "Đã đặt" || status == "Da dat") ? "#B7791F" :
                              (status == "Đang sử dụng") ? "#B42318" : "#667085";
        tableTitle->setText(name + " · " + pendingTableId);
        tableInfo->setText(QString(
            "<b>Khu vực:</b> %1<br><b>Sức chứa:</b> %2 chỗ<br>"
            "<b>Trạng thái:</b> <span style='color:%3;font-weight:700'>%4</span>")
            .arg(area)
            .arg(table->getsocho())
            .arg(color, status));
    };
    openTableInPos = [this, refreshSelectedTable](const QString &tableId) {
        pendingTableId = tableId;
        refreshSelectedTable();
        showPage(5);
    };
    connect(transferButton, &QPushButton::clicked, w, [this, refreshSelectedTable, w]() {
        if (pendingTableId.isEmpty()) {
            showCornerToast(w, ("Chưa chọn bàn" + QStringLiteral(" — ") + "Hãy chọn một bàn trên sơ đồ trước khi chuyển."), false);
            return;
        }
        QString bookingId;
        int partySize = 0;
        const QString today = GiaoDienDataService::datetoday();
        DatBanService bookingService;
        for (const auto &booking : bookingService.getdanhsachdatban()) {
            if (QString::fromUtf8(booking.getmaban().c_str()) == pendingTableId &&
                QString::fromUtf8(booking.getngaydat().c_str()) == today &&
                (booking.gettrangthai() == "Đã nhận bàn" || booking.gettrangthai() == "Đã đặt")) {
                bookingId = QString::fromUtf8(booking.getmadatban().c_str());
                partySize = booking.getsonguoi();
                break;
            }
        }
        if (bookingId.isEmpty()) {
            showCornerToast(w, ("Không có lượt đặt phù hợp" + QStringLiteral(" — ") + "Bàn này không có lượt đặt bàn hôm nay để chuyển."), false);
            return;
        }
        BanService tableService;
        const auto tables = tableService.getdanhsachban();
        QStringList choices, ids;
        for (const auto &table : tables) {
            const QString id = QString::fromUtf8(table.getmaban().c_str());
            const QString status = QString::fromUtf8(table.gettrangthai().c_str());
            if (id == pendingTableId || (status != "Trống" && status != "Trong") || table.getsocho() < partySize) continue;
            ids << id;
            choices << QString("%1 · %2 · %3 chỗ").arg(id, QString::fromUtf8(table.gettenban().c_str())).arg(table.getsocho());
        }
        if (choices.isEmpty()) {
            showCornerToast(w, ("Không có bàn phù hợp" + QStringLiteral(" — ") + "Không có bàn trống đủ sức chứa để chuyển lượt đặt này."), false);
            return;
        }
        bool ok = false;
        const QString selected = QInputDialog::getItem(w, "Chuyển bàn", "Chọn bàn đích:", choices, 0, false, &ok);
        if (!ok) return;
        const int index = choices.indexOf(selected);
        if (index < 0) return;
        if (QMessageBox::question(w, "Xác nhận chuyển bàn",
            QString("Chuyển lượt đặt %1 từ bàn %2 sang bàn %3?").arg(bookingId, pendingTableId, ids[index]),
            QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes)
            return;
        BanService banService;
        DatBanService datBan;
        ChuyenBanService transferService(banService, datBan);
        if (!transferService.ChuyenBan(GiaoDienDataService::utf8(bookingId), GiaoDienDataService::utf8(ids[index]))) {
            showCornerToast(w, ("Chuyển bàn thất bại" + QStringLiteral(" — ") + "Không thể chuyển bàn. Hãy kiểm tra trạng thái bàn và lượt đặt."), false);
            return;
        }
        pendingTableId = ids[index];
        refreshSelectedTable();
        showCornerToast(w, ("Thành công" + QStringLiteral(" — ") + "Đã chuyển lượt đặt sang bàn mới."), true);
    });
    refreshSelectedTable();
    return w;
}