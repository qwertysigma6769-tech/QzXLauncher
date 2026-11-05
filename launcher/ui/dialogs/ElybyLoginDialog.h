#pragma once

#include <QDialog>
#include <QLineEdit>

#include "minecraft/auth/MinecraftAccount.h"

/**
 * Asks for Ely.by credentials and logs in. Returns the new account or nullptr if cancelled/failed.
 */
class ElybyLoginDialog : public QDialog {
    Q_OBJECT

   public:
    static MinecraftAccountPtr newAccount(QWidget* parent, const QString& message = QString());

   private:
    explicit ElybyLoginDialog(QWidget* parent, const QString& message);

    QLineEdit* m_username = nullptr;
    QLineEdit* m_password = nullptr;
};
