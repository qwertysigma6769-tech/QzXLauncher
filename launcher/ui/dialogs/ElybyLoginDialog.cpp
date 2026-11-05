#include "ElybyLoginDialog.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

#include "ui/dialogs/ProgressDialog.h"

ElybyLoginDialog::ElybyLoginDialog(QWidget* parent, const QString& message) : QDialog(parent)
{
    setWindowTitle(tr("Ely.by login"));
    setMinimumWidth(380);

    auto* layout = new QVBoxLayout(this);

    auto* info = new QLabel(message.isEmpty() ? tr("Log in with your Ely.by account.") : message, this);
    info->setWordWrap(true);
    layout->addWidget(info);

    auto* form = new QFormLayout();
    m_username = new QLineEdit(this);
    m_username->setPlaceholderText(tr("Nickname or e-mail"));
    m_password = new QLineEdit(this);
    m_password->setEchoMode(QLineEdit::Password);
    m_password->setPlaceholderText(tr("Password"));
    form->addRow(tr("Login:"), m_username);
    form->addRow(tr("Password:"), m_password);
    layout->addLayout(form);

    auto* hint = new QLabel(tr("If two-factor authentication is enabled, enter the password as \"password:code\"."), this);
    hint->setWordWrap(true);
    layout->addWidget(hint);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    layout->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

MinecraftAccountPtr ElybyLoginDialog::newAccount(QWidget* parent, const QString& message)
{
    ElybyLoginDialog dlg(parent, message);
    if (dlg.exec() != QDialog::Accepted) {
        return nullptr;
    }

    const QString username = dlg.m_username->text().trimmed();
    const QString password = dlg.m_password->text();
    if (username.isEmpty() || password.isEmpty()) {
        return nullptr;
    }

    auto account = MinecraftAccount::createBlankElyby();
    auto task = account->loginElyby(username, password);

    ProgressDialog progress(parent);
    progress.setSkipButton(true, tr("Abort"));
    if (progress.execWithTask(task.get()) == QDialog::Accepted) {
        return account;
    }

    if (!task->failReason().isEmpty()) {
        QMessageBox::warning(parent, tr("Ely.by login failed"), task->failReason());
    }
    return nullptr;
}
