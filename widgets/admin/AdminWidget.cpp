#include "widgets/admin/AdminWidget.h"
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
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QDate>
#include <QDateTime>
#include <QDateEdit>
#include <QTimeEdit>
#include <QComboBox>
#include <QInputDialog>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QScrollArea>
#include <QMap>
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
#include "services/ChuyenBanService.h"
#include "services/KhachHangService.h"
#include "services/NhanVienService.h"
#include "widgets/login/DangNhapWidget.h"
#include "widgets/nhanvien/NhanVienWidget.h"
#include "widgets/common/RestaurantWindowFactory.h"

QWidget *RestaurantWindow::makeEmployeePage() {
    auto *w = new QWidget;
    auto *root = createPageTemplate(w);
    addPageHeader(root, "Nhân viên & tài khoản", "Quản lý nhân viên, tài khoản đăng nhập và phân quyền hệ thống.");
    auto *formPanel = panel();
    auto *formLayout = new QVBoxLayout(formPanel);
    formLayout->addWidget(label("＋  Tạo nhân viên mới", "pageTitle"));
    auto *form = new QGridLayout;
    auto *fullName = new QLineEdit; fullName->setPlaceholderText("Họ và tên nhân viên");
    auto *username = new QLineEdit; username->setPlaceholderText("Tên đăng nhập duy nhất");
    auto *password = new QLineEdit; password->setPlaceholderText("Mật khẩu ban đầu (ít nhất 10 ký tự)"); password->setEchoMode(QLineEdit::Password);
    auto *showInitialPassword = new QPushButton("Hiện");
    showInitialPassword->setObjectName("soft");
    showInitialPassword->setCheckable(true);
    connect(showInitialPassword, &QPushButton::toggled, password, [password, showInitialPassword](bool visible) {
        password->setEchoMode(visible ? QLineEdit::Normal : QLineEdit::Password);
        showInitialPassword->setText(visible ? "Ẩn" : "Hiện");
    });

    auto *passwordField = new QWidget;
    auto *passwordFieldLayout = new QHBoxLayout(passwordField);
    passwordFieldLayout->setContentsMargins(0, 0, 0, 0);
    passwordFieldLayout->setSpacing(6);
    passwordFieldLayout->addWidget(password, 1);
    passwordFieldLayout->addWidget(showInitialPassword);
    auto *phone = new QLineEdit; phone->setPlaceholderText("Số điện thoại");
    auto *email = new QLineEdit; email->setPlaceholderText("Email");
    auto *gender = new QComboBox; gender->addItems({"Chưa cập nhật", "Nam", "Nữ", "Khác"});
    auto *birthDate = new QDateEdit(QDate(2000, 1, 1)); birthDate->setCalendarPopup(true); birthDate->setDisplayFormat("dd/MM/yyyy"); birthDate->setSpecialValueText("Chưa cập nhật"); birthDate->setMinimumDate(QDate(1900, 1, 1));
    auto *position = new QComboBox; position->addItems({"Phục Vụ", "Thu ngân"});
    auto *salary = new QDoubleSpinBox; salary->setRange(0, 1000000000); salary->setDecimals(0); salary->setSuffix(" đ/tháng"); salary->setSingleStep(500000);
    form->addWidget(label("Họ và tên"), 0, 0);       form->addWidget(fullName, 1, 0);
    form->addWidget(label("Tên đăng nhập"), 0, 1);   form->addWidget(username, 1, 1);
    form->addWidget(label("Mật khẩu ban đầu"), 0, 2);form->addWidget(passwordField, 1, 2);
    form->addWidget(label("Số điện thoại"), 2, 0);   form->addWidget(phone, 3, 0);
    form->addWidget(label("Email"), 2, 1);           form->addWidget(email, 3, 1);
    form->addWidget(label("Giới tính"), 2, 2);       form->addWidget(gender, 3, 2);
    form->addWidget(label("Ngày sinh"), 4, 0);       form->addWidget(birthDate, 5, 0);
    form->addWidget(label("Chức vụ"), 4, 1);         form->addWidget(position, 5, 1);
    form->addWidget(label("Lương"), 4, 2);            form->addWidget(salary, 5, 2);
    formLayout->addLayout(form);
    auto *createButton = new QPushButton("Tạo nhân viên và cấp tài khoản");
    createButton->setObjectName("primary");
    formLayout->addWidget(createButton, 0, Qt::AlignLeft);
    root->addWidget(formPanel);
    auto *listPanel = panel();
    auto *listLayout = new QVBoxLayout(listPanel);
    auto *toolbar = new QHBoxLayout;
    auto *filter = new QLineEdit; filter->setPlaceholderText("Tìm nhân viên, tên đăng nhập, điện thoại...");
    auto *refresh = new QPushButton("Làm mới"); refresh->setObjectName("soft");
    auto *toggle = new QPushButton("Khóa / mở tài khoản"); toggle->setObjectName("soft");
    auto *remove = new QPushButton("Xóa tài khoản"); remove->setObjectName("primary"); remove->setStyleSheet("QPushButton#primary{background:#C96F68;}");
    auto *resetPassword = new QPushButton("Đặt lại mật khẩu"); resetPassword->setObjectName("soft");
    toolbar->addWidget(filter, 1);
    toolbar->addWidget(refresh);
    toolbar->addWidget(toggle);
    toolbar->addWidget(resetPassword);
    toolbar->addWidget(remove);
    listLayout->addLayout(toolbar);
    auto *table = new QTableWidget(0, 10);
    table->setHorizontalHeaderLabels({"Mã NV", "Họ tên", "Tên đăng nhập", "Điện thoại", "Email", "Chức vụ", "Vai trò", "Trạng thái", "Mật khẩu", "Thao tác"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->verticalHeader()->setVisible(false);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    listLayout->addWidget(table, 1);
    root->addWidget(listPanel, 1);
    auto loadEmployees = [this, table]() {
        table->setRowCount(0);
        NhanVienService employeeService;
        const auto employees = employeeService.getdanhsachnhanviencotaikhoan();
        for (const auto &record : employees) {
            const auto &employee = record.nhanvien;
            const auto &account = record.taikhoan;
            const QString role = QString::fromUtf8(account.getvaitro().c_str());
            const QString employeeId = QString::fromUtf8(employee.getmanv().c_str());
            const int r = table->rowCount();
            table->insertRow(r);
            const QString accountId = QString::fromUtf8(account.getmatk().c_str());
            const QList<QString> values = {
                employeeId,
                QString::fromUtf8(employee.gethoten().c_str()),
                QString::fromUtf8(account.gettendangnhap().c_str()),
                QString::fromUtf8(employee.getsodienthoai().c_str()),
                QString::fromUtf8(employee.getemail().c_str()),
                QString::fromUtf8(employee.getchucvu().c_str()),
                role,
                QString::fromUtf8(account.gettrangthai().c_str()),
                QStringLiteral("••••••••••")
            };
            for (int c = 0; c < values.size(); ++c) {
                auto *it = new QTableWidgetItem(values[c]);
                if (c == 0) it->setData(Qt::UserRole, accountId);
                if (c == 8) {
                    it->setToolTip("Mật khẩu được lưu bằng PBKDF2 nên không thể xem ngược mật khẩu cũ. Nhấn nút Xem để xác thực Admin và cấp mật khẩu mới nếu cần.");
                    it->setForeground(QColor("#597260"));
                }
                table->setItem(r, c, it);
            }
            auto *viewPassword = new QPushButton("👁 Xem / cấp lại");
            viewPassword->setObjectName("soft");
            viewPassword->setCursor(Qt::PointingHandCursor);
            QObject::connect(viewPassword, &QPushButton::clicked, this, [this, accountId, table, r]() {
                if (userRole != "Admin") {
                    showCornerToast(this, ("Không đủ quyền" + QStringLiteral(" — ") + "Chỉ Admin mới được xem/cấp lại mật khẩu nhân viên."), false);
                    return;
                }
                bool ok = false;
                const QString adminUsername = QInputDialog::getText(this, "Xác thực Admin", "Nhập tên đăng nhập Admin:", QLineEdit::Normal, QString(), &ok).trimmed();
                if (!ok || adminUsername.isEmpty()) return;
                const QString adminPassword = QInputDialog::getText(this, "Xác thực Admin", "Nhập mật khẩu Admin để tiếp tục:", QLineEdit::Password, QString(), &ok);
                if (!ok) return;
                TaiKhoanService accountService;
                DangNhapService loginService(accountService);
                const TaiKhoan *verified = loginService.dangnhap(adminUsername.toStdString(), adminPassword.toStdString());
                if (!verified || (verified->getvaitro() != "Admin" && verified->getvaitro() != "Quản lý")) {
                    showCornerToast(this, ("Xác thực thất bại" + QStringLiteral(" — ") + "Tên đăng nhập/mật khẩu Admin không đúng hoặc tài khoản không có quyền Admin."), false);
                    return;
                }
                showCornerToast(this, ("Không thể khôi phục mật khẩu cũ" + QStringLiteral(" — ") + "Mật khẩu cũ được lưu bằng PBKDF2 nên không thể giải mã. Bạn có thể cấp mật khẩu mới rồi xem mật khẩu mới một lần để gửi cho nhân viên."), false);
                const QString newPassword = QInputDialog::getText(this, "Cấp mật khẩu mới", "Nhập mật khẩu mới (ít nhất 10 ký tự):", QLineEdit::Password, QString(), &ok);
                if (!ok) return;
                if (newPassword.size() < 10) {
                    showCornerToast(this, ("Mật khẩu chưa hợp lệ" + QStringLiteral(" — ") + "Mật khẩu phải có ít nhất 10 ký tự."), false);
                    return;
                }
                if (!accountService.caplaimatkhau(accountId.toStdString(), newPassword.toStdString())) {
                    showCornerToast(this, ("Không cấp được mật khẩu" + QStringLiteral(" — ") + "Tài khoản không tồn tại, không hoạt động hoặc không thể cập nhật mật khẩu."), false);
                    return;
                }
                if (table->item(r, 8)) table->item(r, 8)->setText(newPassword);
                showCornerToast(this, ("Mật khẩu mới đã được cấp" + QStringLiteral(" — ") + QString("Mật khẩu mới của nhân viên là:\n\n%1\n\nHãy chuyển mật khẩu này trực tiếp cho nhân viên. Mật khẩu sẽ không thể xem lại sau khi đóng/mở lại trang.").arg(newPassword)), true);
            });
            table->setCellWidget(r, 9, viewPassword);
        }
    };
    connect(table, &QTableWidget::cellDoubleClicked, this, [this, table, loadEmployees](int row, int) {
        if (row < 0 || !table->item(row, 0)) return;
        const QString employeeId = table->item(row, 0)->text();
        const QString accountId = table->item(row, 0)->data(Qt::UserRole).toString();
        NhanVienService employeeService;
        TaiKhoanService accountService;
        const NhanVien *employee = employeeService.timtheoma(employeeId.toStdString());
        const TaiKhoan *account = accountService.timtheoma(accountId.toStdString());
        if (!employee || !account) {
            showCornerToast(this, ("Không tìm thấy hồ sơ" + QStringLiteral(" — ") + "Không đọc được đầy đủ thông tin nhân viên hoặc tài khoản trong file TXT."), false);
            return;
        }
        const QString name = QString::fromUtf8(employee->gethoten().c_str());
        const QString gender = QString::fromUtf8(employee->getgioitinh().c_str());
        const QString birth = QString::fromUtf8(employee->getngaysinh().c_str());
        const QString phoneValue = QString::fromUtf8(employee->getsodienthoai().c_str());
        const QString emailValue = QString::fromUtf8(employee->getemail().c_str());
        const QString positionValue = QString::fromUtf8(employee->getchucvu().c_str());
        const double salaryValue = employee->getluong();
        const QString employeeStatus = QString::fromUtf8(employee->gettrangthai().c_str());
        const QString accountName = QString::fromUtf8(account->gettendangnhap().c_str());
        const QString accountRole = QString::fromUtf8(account->getvaitro().c_str());
        const QString accountStatus = QString::fromUtf8(account->gettrangthai().c_str());
        QDialog dialog(this);
        dialog.setWindowTitle("Thông tin nhân viên - " + employeeId);
        dialog.setMinimumSize(560, 560);
        auto *layout = new QVBoxLayout(&dialog);
        layout->setContentsMargins(24, 22, 24, 22);
        layout->setSpacing(12);
        layout->addWidget(label("HỒ SƠ NHÂN VIÊN", "pageTitle"));
        auto *details = new QFormLayout;
        details->setLabelAlignment(Qt::AlignLeft);
        auto addDetail = [details](const QString &caption, const QString &value) {
            auto *valueLabel = new QLabel(value.isEmpty() ? "Chưa cập nhật" : value);
            valueLabel->setWordWrap(true);
            valueLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);
            details->addRow(caption + ":", valueLabel);
        };
        QString birthDisplay = birth;
        if (!birthDisplay.isEmpty()) {
            const QDate date = QDate::fromString(birthDisplay, "yyyy-MM-dd");
            if (date.isValid()) birthDisplay = date.toString("dd/MM/yyyy");
        }
        addDetail("Mã nhân viên", employeeId);
        addDetail("Họ và tên", name);
        addDetail("Giới tính", gender);
        addDetail("Ngày sinh", birthDisplay);
        addDetail("Số điện thoại", phoneValue);
        addDetail("Email", emailValue);
        addDetail("Chức vụ", positionValue);
        addDetail("Lương", QLocale(QLocale::Vietnamese).toString(salaryValue, 'f', 0) + " đ/tháng");
        addDetail("Trạng thái nhân viên", employeeStatus);
        addDetail("Mã tài khoản", accountId);
        addDetail("Tên đăng nhập", accountName);
        addDetail("Vai trò hệ thống", accountRole);
        addDetail("Trạng thái tài khoản", accountStatus);
        addDetail("Mật khẩu", "Đã được mã hóa; không thể xem mật khẩu gốc");
        layout->addLayout(details);
        auto *buttons = new QHBoxLayout;
        auto *editButton = new QPushButton("Chỉnh sửa thông tin"); editButton->setObjectName("primary");
        auto *closeButton = new QPushButton("Đóng"); closeButton->setObjectName("soft");
        buttons->addStretch();
        buttons->addWidget(editButton);
        buttons->addWidget(closeButton);
        layout->addLayout(buttons);
        connect(closeButton, &QPushButton::clicked, &dialog, &QDialog::accept);
        connect(editButton, &QPushButton::clicked, &dialog, [this, &dialog, employeeId, name, gender, birth, phoneValue, emailValue, positionValue, salaryValue, employeeStatus, loadEmployees]() {
            if (userRole != "Admin") {
                showCornerToast(&dialog, ("Không đủ quyền" + QStringLiteral(" — ") + "Chỉ Admin mới được chỉnh sửa hồ sơ nhân viên."), false);
                return;
            }
            QDialog editDialog(&dialog);
            editDialog.setWindowTitle("Chỉnh sửa nhân viên - " + employeeId);
            editDialog.setMinimumWidth(460);
            QFormLayout form(&editDialog);
            auto *editName = new QLineEdit(name);
            auto *editGender = new QComboBox; editGender->addItems({"Chưa cập nhật", "Nam", "Nữ", "Khác"});
            int genderIndex = editGender->findText(gender.isEmpty() ? "Chưa cập nhật" : gender);
            if (genderIndex >= 0) editGender->setCurrentIndex(genderIndex);
            auto *editBirth = new QDateEdit;
            editBirth->setCalendarPopup(true);
            editBirth->setDisplayFormat("dd/MM/yyyy");
            editBirth->setMinimumDate(QDate(1900, 1, 1));
            editBirth->setSpecialValueText("Chưa cập nhật");
            const QDate parsedBirth = QDate::fromString(birth, "yyyy-MM-dd");
            editBirth->setDate(parsedBirth.isValid() ? parsedBirth : editBirth->minimumDate());
            auto *editPhone = new QLineEdit(phoneValue);
            auto *editEmail = new QLineEdit(emailValue);
            auto *editPosition = new QComboBox;
            editPosition->addItems({"Phục Vụ", "Thu ngân"});
            if (!positionValue.isEmpty() && editPosition->findText(positionValue) < 0)
                editPosition->addItem(positionValue);
            editPosition->setCurrentText(positionValue.isEmpty() ? "Phục Vụ" : positionValue);
            auto *editSalary = new QDoubleSpinBox;
            editSalary->setRange(0, 1000000000);
            editSalary->setDecimals(0);
            editSalary->setSuffix(" đ/tháng");
            editSalary->setValue(salaryValue);
            auto *editStatus = new QComboBox;
            editStatus->addItems({"Đang làm", "Tạm nghỉ", "Đã nghỉ việc"});
            int statusIndex = editStatus->findText(employeeStatus);
            if (statusIndex < 0 && !employeeStatus.isEmpty()) editStatus->addItem(employeeStatus);
            editStatus->setCurrentText(employeeStatus.isEmpty() ? "Đang làm" : employeeStatus);
            form.addRow("Mã nhân viên:", new QLabel(employeeId + " (không thể sửa)"));
            form.addRow("Họ và tên:", editName);
            form.addRow("Giới tính:", editGender);
            form.addRow("Ngày sinh:", editBirth);
            form.addRow("Số điện thoại:", editPhone);
            form.addRow("Email:", editEmail);
            form.addRow("Chức vụ:", editPosition);
            form.addRow("Lương:", editSalary);
            form.addRow("Trạng thái nhân viên:", editStatus);
            auto *editButtons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel);
            form.addRow(editButtons);
            connect(editButtons, &QDialogButtonBox::rejected, &editDialog, &QDialog::reject);
            connect(editButtons, &QDialogButtonBox::accepted, &editDialog, [&]() {
                const QString newName = editName->text().trimmed();
                const QString newPhone = editPhone->text().trimmed();
                const QString newEmail = editEmail->text().trimmed();
                if (newName.isEmpty()) {
                    showCornerToast(&editDialog, ("Thiếu thông tin" + QStringLiteral(" — ") + "Họ tên không được để trống."), false);
                    return;
                }
                if (!newPhone.isEmpty() && !QRegularExpression("^[0-9+(). -]{8,15}$").match(newPhone).hasMatch()) {
                    showCornerToast(&editDialog, ("Số điện thoại không hợp lệ" + QStringLiteral(" — ") + "Kiểm tra lại số điện thoại (8–15 ký tự số). "), false);
                    return;
                }
                if (!newEmail.isEmpty() && !QRegularExpression("^[^\\s@]+@[^\\s@]+\\.[^\\s@]+$").match(newEmail).hasMatch()) {
                    showCornerToast(&editDialog, ("Email không hợp lệ" + QStringLiteral(" — ") + "Vui lòng nhập email đúng định dạng."), false);
                    return;
                }
                const QString newGender = editGender->currentText() == "Chưa cập nhật" ? QString() : editGender->currentText();
                const QString newBirth = editBirth->date() == editBirth->minimumDate() ? QString() : editBirth->date().toString("yyyy-MM-dd");
                NhanVien updated(
                    employeeId.toStdString(),
                    newName.toStdString(),
                    newGender.toStdString(),
                    newBirth.toStdString(),
                    newPhone.toStdString(),
                    newEmail.toStdString(),
                    editPosition->currentText().trimmed().toStdString(),
                    editSalary->value(),
                    editStatus->currentText().toStdString()
                );
                NhanVienService service;
                if (!service.suanhanvien(employeeId.toStdString(), updated)) {
                    showCornerToast(&editDialog, ("Không lưu được" + QStringLiteral(" — ") + "Không thể cập nhật hồ sơ. Có thể số điện thoại đã được sử dụng hoặc dữ liệu không hợp lệ."), false);
                    return;
                }
                editDialog.accept();
                dialog.accept();
                loadEmployees();
                showCornerToast(this, ("Đã cập nhật" + QStringLiteral(" — ") + "Thông tin nhân viên đã được lưu vào NhanVien.txt."), true);
            });
            editDialog.exec();
        });
        dialog.exec();
    });
    connect(refresh, &QPushButton::clicked, this, loadEmployees);
    connect(resetPassword, &QPushButton::clicked, this, [this, selectedAccountId = std::function<QString()>([table]() {
        int r = table->currentRow();
        if (r < 0 || !table->item(r, 0)) return QString();
        return table->item(r, 0)->data(Qt::UserRole).toString();
    }), loadEmployees]() {
        if (userRole != "Admin") {
            showCornerToast(this, ("Không đủ quyền" + QStringLiteral(" — ") + "Chỉ Admin được đặt lại mật khẩu nhân viên."), false);
            return;
        }
        const QString id = selectedAccountId();
        if (id.isEmpty()) {
            showCornerToast(this, ("Chọn nhân viên" + QStringLiteral(" — ") + "Hãy chọn một dòng nhân viên trước."), false);
            return;
        }
        bool ok = false;
        const QString pw = QInputDialog::getText(this, "Đặt lại mật khẩu", "Nhập mật khẩu mới (ít nhất 10 ký tự):", QLineEdit::Password, QString(), &ok);
        if (!ok) return;
        if (pw.size() < 10) {
            showCornerToast(this, ("Mật khẩu chưa hợp lệ" + QStringLiteral(" — ") + "Mật khẩu phải có ít nhất 10 ký tự."), false);
            return;
        }
        TaiKhoanService accountService;
        if (!accountService.caplaimatkhau(id.toStdString(), pw.toStdString())) {
            showCornerToast(this, ("Không đặt lại được mật khẩu" + QStringLiteral(" — ") + "Tài khoản không tồn tại, không hoạt động hoặc không thể cập nhật mật khẩu."), false);
            return;
        }
        loadEmployees();
        showCornerToast(this, ("Thành công" + QStringLiteral(" — ") + "Đã đặt lại mật khẩu trong TaiKhoan.txt. Mật khẩu mới không được hiển thị trong danh sách."), true);
    });
    connect(filter, &QLineEdit::textChanged, this, [table](const QString &text) {
        for (int r = 0; r < table->rowCount(); ++r) {
            bool match = false;
            for (int c = 0; c < table->columnCount(); ++c) {
                if (table->item(r, c) && table->item(r, c)->text().contains(text, Qt::CaseInsensitive)) {
                    match = true;
                    break;
                }
            }
            table->setRowHidden(r, !match);
        }
    });
    connect(createButton, &QPushButton::clicked, this, [=]() {
        const QString name = fullName->text().trimmed();
        const QString login = username->text().trimmed();
        const QString pw = password->text();
        if (name.isEmpty() || login.isEmpty() || pw.size() < 10) {
            showCornerToast(this, ("Thiếu thông tin" + QStringLiteral(" — ") + "Nhập họ tên, tên đăng nhập và mật khẩu từ 10 ký tự trở lên."), false);
            return;
        }
        if (login.contains(QRegularExpression("\\s"))) {
            showCornerToast(this, ("Tên đăng nhập không hợp lệ" + QStringLiteral(" — ") + "Tên đăng nhập không được chứa khoảng trắng."), false);
            return;
        }
        NhanVienService employeeService;
        const TaoNhanVienTaiKhoanRequest request{
            name.toStdString(),
            login.toStdString(),
            pw.toStdString(),
            gender->currentText() == "Chưa cập nhật" ? "" : gender->currentText().toStdString(),
            birthDate->date() == QDate(2000, 1, 1) ? "" : birthDate->date().toString("yyyy-MM-dd").toStdString(),
            phone->text().trimmed().toStdString(),
            email->text().trimmed().toStdString(),
            position->currentText().toStdString(),
            salary->value()
        };
        const auto result = employeeService.taoNhanVienVaTaiKhoan(request);
        if (result.status == TaoNhanVienTaiKhoanStatus::TenDangNhapDaTonTai) {
            showCornerToast(this, ("Tên đăng nhập đã tồn tại" + QStringLiteral(" — ") + "Hãy chọn tên đăng nhập khác."), false);
            return;
        }
        if (result.status == TaoNhanVienTaiKhoanStatus::KhongTaoDuocMa) {
            showCornerToast(this, ("Không tạo được mã" + QStringLiteral(" — ") + "Không thể cấp mã nhân viên hoặc tài khoản."), false);
            return;
        }
        if (result.status == TaoNhanVienTaiKhoanStatus::LoiNhanVien) {
            showCornerToast(this, ("Không lưu được nhân viên" + QStringLiteral(" — ") + "Thông tin nhân viên không hợp lệ hoặc mã/số điện thoại đã tồn tại."), false);
            return;
        }
        if (result.status == TaoNhanVienTaiKhoanStatus::LoiTaiKhoan) {
            showCornerToast(this, ("Không lưu được tài khoản" + QStringLiteral(" — ") + "Không thể tạo tài khoản. Hồ sơ nhân viên vừa tạo đã được hoàn tác."), false);
            return;
        }
        const QString maNV = QString::fromStdString(result.manhanvien);
        fullName->clear();
        username->clear();
        password->clear();
        phone->clear();
        email->clear();
        salary->setValue(0);
        loadEmployees();
        showCornerToast(this, ("Đã tạo tài khoản" + QStringLiteral(" — ") + QString("Đã lưu nhân viên và tài khoản vào file TXT.\nMã nhân viên: %1\nTên đăng nhập: %2\nVai trò: Nhân viên").arg(maNV, login)), true);
    });
    auto selectedAccountId = [table]() -> QString {
        int r = table->currentRow();
        if (r < 0 || !table->item(r, 0)) return QString();
        return table->item(r, 0)->data(Qt::UserRole).toString();
    };
    connect(toggle, &QPushButton::clicked, this, [this, selectedAccountId, loadEmployees]() {
        const QString id = selectedAccountId();
        if (id.isEmpty()) {
            showCornerToast(this, ("Chọn nhân viên" + QStringLiteral(" — ") + "Hãy chọn một dòng nhân viên trước."), false);
            return;
        }
        TaiKhoanService accountService;
        const TaiKhoan *account = accountService.timtheoma(id.toStdString());
        if (!account) {
            showCornerToast(this, ("Không cập nhật được" + QStringLiteral(" — ") + "Không tìm thấy tài khoản."), false);
            return;
        }
        const QString nextStatus = (account->gettrangthai() == "Hoạt động" || account->gettrangthai() == "HoatDong") ? QStringLiteral("Bị khóa") : QStringLiteral("Hoạt động");
        if (!accountService.capnhattrangthai(id.toStdString(), nextStatus.toStdString())) {
            showCornerToast(this, ("Không cập nhật được" + QStringLiteral(" — ") + "Không thể thay đổi trạng thái tài khoản."), false);
            return;
        }
        loadEmployees();
    });
    connect(remove, &QPushButton::clicked, this, [this, selectedAccountId, loadEmployees]() {
        const QString id = selectedAccountId();
        if (id.isEmpty()) {
            showCornerToast(this, ("Chọn nhân viên" + QStringLiteral(" — ") + "Hãy chọn tài khoản cần xóa."), false);
            return;
        }
        if (QMessageBox::question(this, "Xóa tài khoản", "Xóa tài khoản đăng nhập này? Thông tin nhân viên được giữ lại để bảo toàn lịch sử hóa đơn/đặt bàn.", QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes) return;
        TaiKhoanService accountService;
        if (!accountService.xoataikhoan(id.toStdString())) {
            showCornerToast(this, ("Không xóa được tài khoản" + QStringLiteral(" — ") + "Tài khoản không tồn tại hoặc không thể xóa (ví dụ tài khoản Admin cuối cùng)."), false);
            return;
        }
        loadEmployees();
        showCornerToast(this, ("Đã xóa" + QStringLiteral(" — ") + "Đã xóa tài khoản đăng nhập. Hồ sơ nhân viên được giữ lại cho dữ liệu lịch sử."), true);
    });
    if (userRole == "Admin") loadEmployees();
    return w;
}
QMainWindow *createAdminWidget(const QString &username, std::function<void()> logoutCallback) {
    return createRestaurantWindowForRole(username, QStringLiteral("Admin"), std::move(logoutCallback));
}