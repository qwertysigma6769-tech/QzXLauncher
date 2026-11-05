#pragma once
#include <QObject>
#include <QString>

#include "minecraft/auth/AuthStep.h"
#include "net/NetJob.h"
#include "net/Upload.h"

/**
 * Authenticates (or refreshes the token of) an Ely.by account using the Yggdrasil-compatible
 * API at https://authserver.ely.by
 */
class ElybyStep : public AuthStep {
    Q_OBJECT

   public:
    explicit ElybyStep(AccountData* data, bool refresh, QString username = QString(), QString password = QString());
    virtual ~ElybyStep() noexcept = default;

    void perform() override;

    QString describe() override;

   private slots:
    void onRequestDone(QByteArray* response);

   private:
    bool m_refresh;
    QString m_username;
    QString m_password;
    QString m_clientToken;

    Net::Upload::Ptr m_request;
    NetJob::Ptr m_task;
};
